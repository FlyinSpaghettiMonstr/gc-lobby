//! Draws the results, full screen before the debrief or inside the debrief's After Action Report tab.
class GC_ScoredResultsView
{
	protected Widget m_wRoot;

	protected static const ResourceName LAYOUT = "{6A7C51D2E8B04001}UI/layouts/Results/Lobby_ScoredResults.layout";
	protected static const ResourceName ICONS = "{3262679C50EF4F01}UI/Textures/Icons/icons_wrapperUI.imageset";
	protected static const int ROW_HEIGHT = 40;
	protected static const int LOWER_TOP = 630;
	//! The hidden heading leaves 104 units. Most of them stay, for notices that the lobby shows above.
	protected static const int DEBRIEF_SHIFT = -8;

	//------------------------------------------------------------------------------------------------
	bool Open(GC_ScoredResultsComponent results, Widget parent, bool fullScreen)
	{
		if (!results.HasResults())
			return false;

		m_wRoot = GetGame().GetWorkspace().CreateWidgets(LAYOUT, parent);
		if (!m_wRoot)
			return false;

		Fill(results);
		if (fullScreen)
			return true;

		// The debrief has its own background, heading and menu column.
		SetShown("ResultsBlur", false);
		SetShown("ResultsShade", false);
		SetShown("Title", false);
		SetShown("Mission", false);
		SetShown("FooterLine", false);
		SetShown("Footer", false);
		Widget content = m_wRoot.FindAnyWidget("ResultsContent");
		FrameSlot.SetAnchorMin(content, 0.22, 0.08);
		FrameSlot.SetAnchorMax(content, 0.97, 1);
		FrameSlot.SetOffsets(content, 0, DEBRIEF_SHIFT, 0, 0);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	void Close()
	{
		if (m_wRoot)
			m_wRoot.RemoveFromHierarchy();

		m_wRoot = null;
	}

	//------------------------------------------------------------------------------------------------
	void SetVisible(bool visible)
	{
		if (m_wRoot)
			m_wRoot.SetVisible(visible);
	}

	//------------------------------------------------------------------------------------------------
	void SetRemaining(int seconds)
	{
		string text = string.Format("The debrief opens in %1 seconds", seconds);
		if (seconds == 1)
			text = "The debrief opens in 1 second";

		if (m_wRoot)
			SetText("Footer", text);
	}

	//------------------------------------------------------------------------------------------------
	protected void Fill(GC_ScoredResultsComponent results)
	{
		GC_ScoredTally left = results.GetTally(0);
		GC_ScoredTally right = results.GetTally(1);
		int lead = left.GetPoints() - right.GetPoints();
		SetText("Mission", results.GetMissionName());
		string duration = string.Format("The mission took %1 minutes.", results.GetMinutes());
		if (results.GetMinutes() == 1)
			duration = "The mission took 1 minute.";

		if (results.GetTimeLimit() > 0)
			duration = string.Format("The mission took %1 of %2 minutes.", results.GetMinutes(), results.GetTimeLimit());

		if (results.IsOverTime())
		{
			duration = string.Format("The mission took %1 minutes, over the limit of %2 minutes.", results.GetMinutes(), results.GetTimeLimit());
			// The timer that ends the mission fires just after the limit.
			if (results.GetMinutes() <= results.GetTimeLimit() + 1)
				duration = string.Format("The time limit of %1 minutes ran out.", results.GetTimeLimit());
		}

		if (!results.GetReason().IsEmpty())
			duration = results.GetReason() + " " + duration;

		SetText("Reason", duration);
		SetText("Verdict", results.GetVerdict(lead));
		string margin = string.Format("%1 points ahead", Math.AbsInt(lead));
		if (lead == 0)
			margin = "Equal points";
		else if (results.IsDraw(lead))
			margin = string.Format("Only %1 points apart", Math.AbsInt(lead));

		SetText("Margin", margin);
		FillSide("L", results.GetSide(0), left);
		FillSide("R", results.GetSide(1), right);

		// Everything below the objectives moves up to the longer list.
		int rows = Math.Max(left.m_aPoints.Count(), right.m_aPoints.Count());
		int unused = (GC_ScoredResultsComponent.MAX_OBJECTIVES - rows) * ROW_HEIGHT;
		FrameSlot.SetOffsets(m_wRoot.FindAnyWidget("ResultsLower"), 0, LOWER_TOP - unused, 0, unused);
	}

	//------------------------------------------------------------------------------------------------
	protected void FillSide(string prefix, GC_ScoredSide side, GC_ScoredTally tally)
	{
		string name = side.GetDisplayName();
		name.ToUpper();
		SetText(prefix + "_Side", name);
		SetFlag(prefix + "_Flag", side.m_sFaction);
		for (int i; i < GC_ScoredResultsComponent.MAX_OBJECTIVES; i++)
		{
			string row = string.Format("%1_Row%2", prefix, i);
			bool used = i < side.m_aObjectives.Count();
			SetShown(row, used);
			if (used)
				FillObjective(row, side.m_aObjectives[i], tally.m_aParts[i], tally.m_aWholes[i], tally.m_aPoints[i]);
		}

		SetText(prefix + "_Total", string.Format("%1 / %2", tally.GetPoints(), side.GetMaximumPoints()));
		string personnel = side.GetPersonnelName();
		personnel.ToUpper();
		SetText(prefix + "_ListTitle", personnel);
		SetText(prefix + "_List0", tally.m_iMen.ToString());
		SetText(prefix + "_List1", (tally.m_iMen - tally.m_iKilled - tally.m_iWounded).ToString());
		SetText(prefix + "_List2", tally.m_iWounded.ToString());
		SetText(prefix + "_List3", tally.m_iKilled.ToString());

		bool vehicles = side.m_aVehicles && !side.m_aVehicles.IsEmpty();
		SetShown(prefix + "_ListLabel4", vehicles);
		SetShown(prefix + "_List4", vehicles);
		if (vehicles)
			SetText(prefix + "_List4", string.Format("%1 of %2", tally.m_iVehiclesLost, side.m_aVehicles.Count()));

		if (!side.m_sOthersName.IsEmpty() && tally.m_iOthers > 0)
			SetText(prefix + "_Others", string.Format("%1: %2 of %3 killed", side.m_sOthersName, tally.m_iOthersKilled, tally.m_iOthers));
	}

	//------------------------------------------------------------------------------------------------
	protected void FillObjective(string row, GC_ScoredObjective objective, int part, int all, int points)
	{
		SetText(row + "_Label", objective.m_sTitle);
		SetText(row + "_Result", objective.GetResultText(part, all));
		SetText(row + "_Points", string.Format("%1 / %2", points, objective.m_iPoints));

		// Green for all points, red for none, blue for a part of them.
		Color color = Color.FromSRGBA(120, 170, 225, 255);
		string icon = "check";
		if (points <= 0)
		{
			color = Color.FromSRGBA(220, 75, 65, 255);
			icon = "cancel";
		}
		else if (points >= objective.m_iPoints)
		{
			color = Color.FromSRGBA(105, 190, 95, 255);
		}

		m_wRoot.FindAnyWidget(row + "_Result").SetColor(color);
		ImageWidget image = ImageWidget.Cast(m_wRoot.FindAnyWidget(row + "_Icon"));
		image.LoadImageFromSet(0, ICONS, icon);
		image.SetColor(color);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetFlag(string name, FactionKey key)
	{
		ImageWidget image = ImageWidget.Cast(m_wRoot.FindAnyWidget(name));
		SCR_Faction faction = SCR_Faction.Cast(GetGame().GetFactionManager().GetFactionByKey(key));
		image.SetVisible(faction && !faction.GetFactionFlag().IsEmpty() && image.LoadImageTexture(0, faction.GetFactionFlag()));
	}

	//------------------------------------------------------------------------------------------------
	protected void SetShown(string name, bool shown)
	{
		m_wRoot.FindAnyWidget(name).SetVisible(shown);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetText(string name, string text)
	{
		TextWidget.Cast(m_wRoot.FindAnyWidget(name)).SetText(text);
	}
}
