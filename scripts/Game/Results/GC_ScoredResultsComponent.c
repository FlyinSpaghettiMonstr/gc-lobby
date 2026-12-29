[ComponentEditorProps(category: "GC Lobby/Mission", description: "Optional results screen: points for both sides, verdict and losses. Needs two Sides with Objectives, and an End Mission With Results Action that ends the mission.")]
class GC_ScoredResultsComponentClass : SCR_BaseGameModeComponentClass
{
}

//! Opt-in: nothing changes unless a mission adds this to its GC_LobbyGameMode.
//! The server counts during Match and works out the result once. The numbers are replicated, so late joiners
//! and spectators have them too. Each machine shows them before the debrief and in the debrief's After Action Report tab.
class GC_ScoredResultsComponent : SCR_BaseGameModeComponent
{
	[Attribute("", UIWidgets.Object, "REQUIRED. Exactly two sides: left and right column. Each needs its own Objectives.")]
	protected ref array<ref GC_ScoredSide> m_aSides;

	[Attribute("15", UIWidgets.EditBox, "Seconds the results stay on screen before the debrief opens. Players can open them again in the debrief.", params: "5 120")]
	protected int m_iShowSeconds;

	[Attribute("0", UIWidgets.EditBox, "Optional time limit in minutes, counted from the start of the match. The screen shows the time taken against it. 0: only the time taken. It gives no points, use a Time Objective for that. It does not end the mission, use an event with a Timer Condition for that.", params: "0 1440")]
	protected int m_iTimeLimit;

	[Attribute("", UIWidgets.EditBox, "Mission name on the screen. Empty: the name from the mission header.")]
	protected string m_sMissionName;

	[Attribute("75", UIWidgets.EditBox, "A lead of this many points or fewer is a draw.", params: "0 1000", category: "Verdict")]
	protected int m_iDrawLead;

	[Attribute("250", UIWidgets.EditBox, "From this lead on it is a tactical victory, below it a minor one.", params: "0 1000", category: "Verdict")]
	protected int m_iTacticalLead;

	[Attribute("450", UIWidgets.EditBox, "From this lead on it is a major victory.", params: "0 1000", category: "Verdict")]
	protected int m_iMajorLead;

	[Attribute("700", UIWidgets.EditBox, "From this lead on it is a total victory.", params: "0 1000", category: "Verdict")]
	protected int m_iTotalLead;

	//! Seconds, then the tallies of both sides. Empty while there is no result.
	[RplProp(onRplName: "OnResultsReplicated")]
	protected ref array<int> m_aValues = {};

	[RplProp(onRplName: "OnResultsReplicated")]
	protected string m_sReason;

	protected ref array<ref GC_ScoredForce> m_aForces;
	protected ref GC_ScoredEntities m_Entities;
	protected ref ScriptInvokerVoid m_OnResultsChanged = new ScriptInvokerVoid();
	protected ref GC_ScoredResultsView m_Screen;
	protected float m_fStarted;
	protected int m_iScreenOpened;
	protected bool m_bScreenDone;
	protected int m_iEndingGeneration;

	static const int SIDES = 2;
	static const int MAX_OBJECTIVES = 6;
	protected static const int USUAL_TOTAL = 1000;
	protected static const int MAX_REASON = 200;
	protected static const int COUNT_MS = 2000;
	protected static const int SCREEN_MS = 250;

	//------------------------------------------------------------------------------------------------
	static GC_ScoredResultsComponent GetInstance()
	{
		GC_LobbyGameMode mode = GC_LobbyGameMode.GetGameMode();
		if (!mode)
			return null;

		return GC_ScoredResultsComponent.Cast(mode.FindComponent(GC_ScoredResultsComponent));
	}

	//------------------------------------------------------------------------------------------------
	ScriptInvokerVoid GetOnResultsChanged()
	{
		return m_OnResultsChanged;
	}

	//------------------------------------------------------------------------------------------------
	override void OnGameModeStart()
	{
		super.OnGameModeStart();
		if (!Replication.IsServer() || GetInstance() != this || !CheckSettings())
			return;

		m_aForces = {};
		m_Entities = new GC_ScoredEntities();
		foreach (GC_ScoredSide side : m_aSides)
		{
			m_aForces.Insert(new GC_ScoredForce(side));
			m_Entities.Watch(side.m_aVehicles);
			foreach (GC_ScoredObjective objective : side.m_aObjectives)
			{
				m_Entities.Watch(objective.GetWatchedEntities());
			}
		}

		m_fStarted = GetGame().GetWorld().GetWorldTime();
		CountForces();
		GetGame().GetCallqueue().CallLater(CountForces, COUNT_MS, true);
	}

	//------------------------------------------------------------------------------------------------
	override void OnGameModeEnd(SCR_GameModeEndData data)
	{
		GetGame().GetCallqueue().Remove(CountForces);
		// The countdown that runs out counts as one change. More means that an admin chose another ending.
		GC_LobbyManager manager = GC_LobbyManager.GetManager();
		if (Replication.IsServer() && HasResults() && manager && manager.GetEndingGeneration() > m_iEndingGeneration + 1)
			ClearResults();

		CloseScreen();
		super.OnGameModeEnd(data);
	}

	//------------------------------------------------------------------------------------------------
	override void OnDelete(IEntity owner)
	{
		if (GetGame().GetCallqueue())
			GetGame().GetCallqueue().Remove(CountForces);

		CloseScreen();
		super.OnDelete(owner);
	}

	//------------------------------------------------------------------------------------------------
	//! Says in the log what the mission maker still has to fill in.
	protected bool CheckSettings()
	{
		if (m_iTimeLimit < 0)
			return Reject("the Time Limit is below 0.");

		if (!m_aSides || m_aSides.Count() != SIDES)
			return Reject("Sides needs exactly two entries, one for each faction.");

		GC_LobbyManager manager = GC_LobbyManager.GetManager();
		if (!manager)
			return Reject("the lobby manager is missing.");

		array<string> factions = {};
		foreach (GC_ScoredSide side : m_aSides)
		{
			if (side.m_sFaction.IsEmpty() || !GetGame().GetFactionManager().GetFactionByKey(side.m_sFaction))
				return Reject(string.Format("the side's Faction '%1' is not a faction of this mission.", side.m_sFaction));

			if (factions.Contains(side.m_sFaction))
				return Reject(string.Format("both sides use the faction '%1'.", side.m_sFaction));

			factions.Insert(side.m_sFaction);
			if (!side.m_aObjectives || side.m_aObjectives.IsEmpty())
				return Reject(string.Format("side '%1' has no Objectives. Say what it gets points for.", side.m_sFaction));

			if (side.m_aObjectives.Count() > MAX_OBJECTIVES)
				return Reject(string.Format("side '%1' has more than %2 Objectives.", side.m_sFaction, MAX_OBJECTIVES));

			foreach (int i, GC_ScoredObjective objective : side.m_aObjectives)
			{
				string problem = objective.GetProblem(manager, side);
				if (!problem.IsEmpty())
					return Reject(string.Format("objective %1 of side '%2' cannot be used: %3.", i + 1, side.m_sFaction, problem));
			}
		}

		foreach (GC_ScoredSide total : m_aSides)
		{
			if (total.GetMaximumPoints() != USUAL_TOTAL)
				PrintFormat("GC | Results | The objectives of side '%1' add up to %2 points instead of %3.", total.m_sFaction, total.GetMaximumPoints(), USUAL_TOTAL, level: LogLevel.WARNING);
		}

		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected bool Reject(string problem)
	{
		Print("GC | Results | No results screen in this mission: " + problem, LogLevel.ERROR);
		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected void CountForces()
	{
		GC_LobbyManager manager = GC_LobbyManager.GetManager();
		if (!manager || !m_aForces)
			return;

		// The numbers stay as they were when the mission ended, unless an admin called that ending off.
		if (HasResults())
		{
			if (manager.GetEndingGeneration() == m_iEndingGeneration)
				return;

			ClearResults();
		}

		foreach (GC_Slot slot : manager.GetSlots())
		{
			if (!slot || !slot.HasClaim())
				continue;

			foreach (GC_ScoredForce side : m_aForces)
			{
				side.AddPlayer(slot);
			}
		}

		array<AIAgent> agents = {};
		if (GetGame().GetAIWorld())
			GetGame().GetAIWorld().GetAIAgents(agents);

		PlayerManager players = GetGame().GetPlayerManager();
		foreach (AIAgent agent : agents)
		{
			if (!agent)
				continue;

			IEntity body = agent.GetControlledEntity();
			SCR_AIGroup group = SCR_AIGroup.Cast(agent.GetParentGroup());
			if (!body || !group || group.IsPlayable() || manager.GetSlotByEntity(body) || players.GetPlayerIdFromControlledEntity(body) > 0)
				continue;

			foreach (GC_ScoredForce force : m_aForces)
			{
				force.AddSoldier(body, group);
			}
		}

		foreach (GC_ScoredForce counted : m_aForces)
		{
			counted.Update();
		}

		m_Entities.Update();
		int seconds = GetSeconds();
		foreach (int i, GC_ScoredSide timed : m_aSides)
		{
			foreach (GC_ScoredObjective objective : timed.m_aObjectives)
			{
				GC_TimeObjective timer = GC_TimeObjective.Cast(objective);
				if (timer)
					timer.Track(manager, timed, m_Entities, m_aForces[i], m_aForces[1 - i], seconds);
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	//! Server: since the start of the match, rounded up.
	protected int GetSeconds()
	{
		return Math.Ceil((GetGame().GetWorld().GetWorldTime() - m_fStarted) / 1000);
	}

	//------------------------------------------------------------------------------------------------
	//! Server: works out the result and starts the lobby's countdown to the debrief with it.
	//! \return False if another ending is already running.
	bool EndMission(GC_LobbyManager manager, string reason)
	{
		if (!Replication.IsServer() || !manager)
			return false;

		if (!m_aForces)
		{
			// A mission with wrong settings still has to end.
			Print("GC | Results | The mission ends without results, because the settings are incomplete.", LogLevel.ERROR);
			return manager.EnterPostGame(GC_MissionResult.Build(0, null), reason);
		}

		CountForces();
		if (HasResults())
			return false;

		GC_ScoredTally left = new GC_ScoredTally();
		GC_ScoredTally right = new GC_ScoredTally();
		left.Measure(manager, m_aSides[0], m_Entities, m_aForces[0], m_aForces[1]);
		right.Measure(manager, m_aSides[1], m_Entities, m_aForces[1], m_aForces[0]);
		int lead = left.GetPoints() - right.GetPoints();
		int result = 1;
		array<string> winners = {};
		if (IsDraw(lead))
			result = 3;

		if (IsDraw(lead) || lead > 0)
			winners.Insert(m_aSides[0].m_sFaction);

		if (IsDraw(lead) || lead < 0)
			winners.Insert(m_aSides[1].m_sFaction);

		reason = GC_DebriefText.Short(reason, MAX_REASON);
		string points = string.Format("%1 %2 points, %3 %4 points.", m_aSides[0].GetDisplayName(), left.GetPoints(), m_aSides[1].GetDisplayName(), right.GetPoints());
		string message = points;
		if (!reason.IsEmpty())
			message = reason + " " + points;

		if (!manager.EnterPostGame(GC_MissionResult.Build(result, winners), message, false, GetVerdict(lead), m_iShowSeconds))
			return false;

		m_iEndingGeneration = manager.GetEndingGeneration();
		array<int> values = {};
		values.Insert(GetSeconds());
		left.Write(values);
		right.Write(values);
		m_aValues = values;
		m_sReason = reason;
		PrintFormat("GC | Results | %1 %2", GetVerdict(lead), message);
		Replication.BumpMe();
		OnResultsReplicated();
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void ClearResults()
	{
		m_aValues = {};
		m_sReason = string.Empty;
		Replication.BumpMe();
		OnResultsReplicated();
	}

	//------------------------------------------------------------------------------------------------
	bool HasResults()
	{
		if (!m_aSides || m_aSides.Count() != SIDES || !m_aValues || m_aValues.IsEmpty())
			return false;

		return m_aValues.Count() == 1 + GC_ScoredTally.GetSize(m_aSides[0]) + GC_ScoredTally.GetSize(m_aSides[1]);
	}

	//------------------------------------------------------------------------------------------------
	GC_ScoredSide GetSide(int index)
	{
		return m_aSides[index];
	}

	//------------------------------------------------------------------------------------------------
	//! Only while there are results.
	GC_ScoredTally GetTally(int index)
	{
		int start = 1;
		if (index == 1)
			start += GC_ScoredTally.GetSize(m_aSides[0]);

		GC_ScoredTally tally = new GC_ScoredTally();
		tally.Read(m_aValues, start, m_aSides[index].m_aObjectives.Count());
		return tally;
	}

	//------------------------------------------------------------------------------------------------
	//! \return Started minutes, counted the same way as in a time objective
	int GetMinutes()
	{
		return Math.Ceil(m_aValues[0] / 60.0);
	}

	//------------------------------------------------------------------------------------------------
	//! \return Minutes, zero if the mission has no time limit
	int GetTimeLimit()
	{
		return m_iTimeLimit;
	}

	//------------------------------------------------------------------------------------------------
	bool IsOverTime()
	{
		return m_iTimeLimit > 0 && m_aValues[0] > m_iTimeLimit * 60;
	}

	//------------------------------------------------------------------------------------------------
	string GetReason()
	{
		return m_sReason;
	}

	//------------------------------------------------------------------------------------------------
	string GetMissionName()
	{
		if (!m_sMissionName.IsEmpty())
			return m_sMissionName;

		SCR_MissionHeader header = SCR_MissionHeader.Cast(GetGame().GetMissionHeader());
		if (header)
			return WidgetManager.Translate(header.m_sName);

		return string.Empty;
	}

	//------------------------------------------------------------------------------------------------
	bool IsDraw(int lead)
	{
		return Math.AbsInt(lead) <= m_iDrawLead;
	}

	//------------------------------------------------------------------------------------------------
	//! \param[in] lead Points of the first side minus points of the second
	string GetVerdict(int lead)
	{
		if (IsDraw(lead))
			return "DRAW";

		string side = m_aSides[1].GetVictoryName();
		if (lead > 0)
			side = m_aSides[0].GetVictoryName();

		int size = Math.AbsInt(lead);
		string grade = "MINOR";
		if (size >= m_iTotalLead)
			grade = "TOTAL";
		else if (size >= m_iMajorLead)
			grade = "MAJOR";
		else if (size >= m_iTacticalLead)
			grade = "TACTICAL";

		side.ToUpper();
		return string.Format("%1 %2 VICTORY", side, grade);
	}

	//------------------------------------------------------------------------------------------------
	//! Runs on every machine, for late joiners as soon as they get the numbers.
	protected void OnResultsReplicated()
	{
		m_OnResultsChanged.Invoke();
		if (RplSession.Mode() == RplMode.Dedicated)
			return;

		CloseScreen();
		m_bScreenDone = false;
		if (HasResults())
			GetGame().GetCallqueue().CallLater(UpdateScreen, SCREEN_MS, true);
	}

	//------------------------------------------------------------------------------------------------
	//! Waits for the lobby's countdown, which can arrive after the numbers, and follows it.
	protected void UpdateScreen()
	{
		GC_LobbyManager manager = GC_LobbyManager.GetManager();
		if (!manager || m_bScreenDone || manager.GetLobbyPhase() == SCR_EGameModeState.POSTGAME)
		{
			CloseScreen();
			return;
		}

		float remaining = manager.GetEndingRemaining();
		if (!m_Screen)
		{
			if (remaining <= 0)
				return;

			m_Screen = new GC_ScoredResultsView();
			if (!m_Screen.Open(this, GetGame().GetWorkspace(), true))
			{
				CloseScreen();
				return;
			}

			m_iScreenOpened = System.GetTickCount();
		}

		// An admin can extend the countdown. The game must not stay covered then.
		if (System.GetTickCount(m_iScreenOpened) > (m_iShowSeconds + 1) * 1000)
		{
			m_bScreenDone = true;
			CloseScreen();
			return;
		}

		// The pause menu stays usable.
		m_Screen.SetVisible(!PauseMenuUI.Cast(GetGame().GetMenuManager().GetTopMenu()));
		m_Screen.SetRemaining(Math.Ceil(remaining));
	}

	//------------------------------------------------------------------------------------------------
	protected void CloseScreen()
	{
		if (GetGame().GetCallqueue())
			GetGame().GetCallqueue().Remove(UpdateScreen);

		if (m_Screen)
			m_Screen.Close();

		m_Screen = null;
	}
}
