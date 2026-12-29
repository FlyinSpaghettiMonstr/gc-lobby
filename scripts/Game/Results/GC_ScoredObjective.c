//! Something a side gets points for. The server measures it once, when the mission ends.
[BaseContainerProps(description: "Shared base; choose a concrete objective instead.", visible: false, insertable: false)]
class GC_ScoredObjective
{
	[Attribute("", UIWidgets.EditBox, "REQUIRED. Text on the results screen, such as Destroy the fuel truck. Keep it under about 30 characters.")]
	string m_sTitle;

	[Attribute("100", UIWidgets.EditBox, "REQUIRED. Points for the whole objective.", params: "1 1000")]
	int m_iPoints;

	[Attribute("0", UIWidgets.ComboBox, "Percentage: half done gives half the points. Absolute: all points or none. No difference if there is only one thing to achieve.", enums: {ParamEnum("Percentage", "0"), ParamEnum("Absolute", "1")})]
	int m_iScoring;

	[Attribute("100", UIWidgets.EditBox, "Only with Absolute. Percent that has to be done to get the points.", params: "1 100")]
	int m_iNeededPercent;

	//------------------------------------------------------------------------------------------------
	//! \return What is wrong with the settings, or an empty string.
	string GetProblem(GC_LobbyManager manager)
	{
		if (m_sTitle.IsEmpty())
			return "it has no Title";

		if (m_iPoints < 1 || m_iPoints > 1000)
			return "its Points are not between 1 and 1000";

		if (m_iNeededPercent < 1 || m_iNeededPercent > 100)
			return "its Needed Percent is not between 1 and 100";

		return string.Empty;
	}

	//------------------------------------------------------------------------------------------------
	//! Server only.
	//! \param[out] part How much was achieved
	//! \param[out] all How much could be achieved, zero if there was nothing to measure
	void Measure(GC_LobbyManager manager, GC_ScoredEntities entities, GC_ScoredForce own, GC_ScoredForce enemy, out int part, out int all)
	{
		part = 0;
		all = 0;
	}

	//------------------------------------------------------------------------------------------------
	//! Names of the vehicles and objects that have to be watched during the match.
	array<string> GetWatchedEntities()
	{
		return null;
	}

	//------------------------------------------------------------------------------------------------
	int GetPoints(int part, int all)
	{
		if (m_iScoring == 0)
			return GetShare(m_iPoints, part, all);

		if (all > 0 && part * 100 >= m_iNeededPercent * all)
			return m_iPoints;

		return 0;
	}

	//------------------------------------------------------------------------------------------------
	string GetResultText(int part, int all)
	{
		return string.Format("%1 of %2", part, all);
	}

	//------------------------------------------------------------------------------------------------
	static int GetShare(int points, int part, int all)
	{
		if (all <= 0)
			return 0;

		float share = part;
		return Math.Round(points * share / all);
	}
}

//! Points for mission flags. Works with everything the mission's own events and conditions can find out.
[BaseContainerProps(), BaseContainerCustomTitleField("m_sTitle")]
class GC_FlagObjective : GC_ScoredObjective
{
	[Attribute("", UIWidgets.Auto, "REQUIRED. Names from the manager's Mission Flags. With several flags each one gives the same share of the points.")]
	ref array<string> m_aFlags;

	[Attribute("0", UIWidgets.CheckBox, "Unchecked: points for each flag that is set. Checked: points for each flag that is still NOT set at the end, for the side that has to prevent it.")]
	bool m_bPrevent;

	[Attribute("Done", UIWidgets.EditBox, "Result shown if the side succeeded, such as Destroyed or Kept. Only used with a single flag.")]
	string m_sSuccessText;

	[Attribute("Failed", UIWidgets.EditBox, "Result shown if the side failed. Only used with a single flag.")]
	string m_sFailureText;

	//------------------------------------------------------------------------------------------------
	override string GetProblem(GC_LobbyManager manager)
	{
		string problem = super.GetProblem(manager);
		if (!problem.IsEmpty())
			return problem;

		if (!m_aFlags || m_aFlags.IsEmpty())
			return "it has no Flags";

		foreach (string flag : m_aFlags)
		{
			if (!manager.HasFlag(flag))
				return string.Format("the flag '%1' is not in the manager's Mission Flags", flag);
		}

		return string.Empty;
	}

	//------------------------------------------------------------------------------------------------
	override void Measure(GC_LobbyManager manager, GC_ScoredEntities entities, GC_ScoredForce own, GC_ScoredForce enemy, out int part, out int all)
	{
		part = 0;
		all = m_aFlags.Count();
		foreach (string flag : m_aFlags)
		{
			if (manager.GetFlag(flag) != m_bPrevent)
				part++;
		}
	}

	//------------------------------------------------------------------------------------------------
	override string GetResultText(int part, int all)
	{
		if (all != 1)
			return super.GetResultText(part, all);

		if (part > 0)
			return m_sSuccessText;

		return m_sFailureText;
	}
}

//! Points for the share of one side's men who were killed or survived.
[BaseContainerProps(), BaseContainerCustomTitleField("m_sTitle")]
class GC_PersonnelObjective : GC_ScoredObjective
{
	[Attribute("0", UIWidgets.ComboBox, "Whose men are counted.", enums: {ParamEnum("The enemy's", "0"), ParamEnum("This side's own", "1")})]
	int m_iWho;

	[Attribute("0", UIWidgets.ComboBox, "Killed: points for the share that died. Survived: points for the share that is alive, wounded men included.", enums: {ParamEnum("Killed", "0"), ParamEnum("Survived", "1")})]
	int m_iCount;

	//------------------------------------------------------------------------------------------------
	override void Measure(GC_LobbyManager manager, GC_ScoredEntities entities, GC_ScoredForce own, GC_ScoredForce enemy, out int part, out int all)
	{
		GC_ScoredForce force = enemy;
		if (m_iWho == 1)
			force = own;

		int wounded;
		force.Count(false, all, part, wounded);
		if (m_iCount == 1)
			part = all - part;
	}

	//------------------------------------------------------------------------------------------------
	override string GetResultText(int part, int all)
	{
		return string.Format("%1%%", GetShare(100, part, all));
	}
}

//! Points for one important AI soldier, such as a commander.
[BaseContainerProps(), BaseContainerCustomTitleField("m_sTitle")]
class GC_CharacterObjective : GC_ScoredObjective
{
	[Attribute("", UIWidgets.EditBox, "REQUIRED. World name of the AI group he is in.")]
	string m_sGroup;

	[Attribute("", UIWidgets.ResourceNamePicker, "Character prefab that tells him apart from the others in the group. Empty: the group's leader when the match starts.", params: "et")]
	ResourceName m_sPrefab;

	[Attribute("0", UIWidgets.CheckBox, "Unchecked: he is an enemy and has to die. Checked: he is one of this side's own men and has to survive.")]
	bool m_bProtect;

	[Attribute("Killed", UIWidgets.EditBox, "Result shown if the side succeeded, such as Killed or Survived.")]
	string m_sSuccessText;

	[Attribute("Failed", UIWidgets.EditBox, "Result shown if the side failed.")]
	string m_sFailureText;

	//------------------------------------------------------------------------------------------------
	override string GetProblem(GC_LobbyManager manager)
	{
		string problem = super.GetProblem(manager);
		if (problem.IsEmpty() && m_sGroup.IsEmpty())
			return "it has no Group";

		return problem;
	}

	//------------------------------------------------------------------------------------------------
	override void Measure(GC_LobbyManager manager, GC_ScoredEntities entities, GC_ScoredForce own, GC_ScoredForce enemy, out int part, out int all)
	{
		part = 0;
		all = 0;
		GC_ScoredForce force = enemy;
		if (m_bProtect)
			force = own;

		GC_ScoredMan man = force.FindMan(m_sGroup, m_sPrefab);
		if (!man)
		{
			PrintFormat("GC | Results | '%1': nobody in group '%2' matched, so it gives no points.", m_sTitle, m_sGroup, level: LogLevel.ERROR);
			return;
		}

		all = 1;
		if (man.m_bDead != m_bProtect)
			part = 1;
	}

	//------------------------------------------------------------------------------------------------
	override string GetResultText(int part, int all)
	{
		if (part > 0)
			return m_sSuccessText;

		return m_sFailureText;
	}
}

//! Points for vehicles and objects placed in the world, destroyed or kept.
[BaseContainerProps(), BaseContainerCustomTitleField("m_sTitle")]
class GC_EntityObjective : GC_ScoredObjective
{
	[Attribute("", UIWidgets.Auto, "REQUIRED. World names of the vehicles or objects. With several names each one gives the same share of the points.")]
	ref array<string> m_aEntities;

	[Attribute("0", UIWidgets.CheckBox, "Unchecked: points for each one that is destroyed. Checked: points for each one that is still there.")]
	bool m_bProtect;

	[Attribute("Destroyed", UIWidgets.EditBox, "Result shown if the side succeeded, such as Destroyed or Kept. Only used with a single name.")]
	string m_sSuccessText;

	[Attribute("Failed", UIWidgets.EditBox, "Result shown if the side failed, such as Failed or Lost. Only used with a single name.")]
	string m_sFailureText;

	//------------------------------------------------------------------------------------------------
	override string GetProblem(GC_LobbyManager manager)
	{
		string problem = super.GetProblem(manager);
		if (problem.IsEmpty() && (!m_aEntities || m_aEntities.IsEmpty()))
			return "it has no Entities";

		return problem;
	}

	//------------------------------------------------------------------------------------------------
	override array<string> GetWatchedEntities()
	{
		return m_aEntities;
	}

	//------------------------------------------------------------------------------------------------
	override void Measure(GC_LobbyManager manager, GC_ScoredEntities entities, GC_ScoredForce own, GC_ScoredForce enemy, out int part, out int all)
	{
		part = 0;
		all = 0;
		foreach (string name : m_aEntities)
		{
			if (!entities.WasSeen(name))
			{
				PrintFormat("GC | Results | '%1': nothing in the world was named '%2', so it is left out.", m_sTitle, name, level: LogLevel.ERROR);
				continue;
			}

			all++;
			if (entities.IsLost(name) != m_bProtect)
				part++;
		}
	}

	//------------------------------------------------------------------------------------------------
	override string GetResultText(int part, int all)
	{
		if (m_aEntities.Count() != 1)
			return super.GetResultText(part, all);

		if (part > 0)
			return m_sSuccessText;

		return m_sFailureText;
	}
}

//! Points for having more living men than the enemy in an area when the mission ends.
[BaseContainerProps(), BaseContainerCustomTitleField("m_sTitle")]
class GC_AreaObjective : GC_ScoredObjective
{
	[Attribute("", UIWidgets.Auto, "REQUIRED. World name of the area. It goes to the side with more living men inside when the mission ends, players and AI. Equal numbers give it to nobody. For other rules use an Area Control Condition that sets a mission flag, and a flag objective.")]
	GC_AreaName m_sArea;

	[Attribute("Held", UIWidgets.EditBox, "Result shown if the side holds the area.")]
	string m_sSuccessText;

	[Attribute("Not held", UIWidgets.EditBox, "Result shown if it does not.")]
	string m_sFailureText;

	//------------------------------------------------------------------------------------------------
	override string GetProblem(GC_LobbyManager manager)
	{
		string problem = super.GetProblem(manager);
		if (!problem.IsEmpty())
			return problem;

		if (m_sArea.IsEmpty())
			return "it has no Area";

		if (!GC_MissionAreaGeometry.SupportsEntity(GetGame().GetWorld().FindEntityByName(m_sArea)))
			return string.Format("there is no area named '%1' in the world", m_sArea);

		return string.Empty;
	}

	//------------------------------------------------------------------------------------------------
	override void Measure(GC_LobbyManager manager, GC_ScoredEntities entities, GC_ScoredForce own, GC_ScoredForce enemy, out int part, out int all)
	{
		part = 0;
		all = 1;
		GC_MissionAreaGeometry area = new GC_MissionAreaGeometry();
		area.m_Reference = new GC_AreaEntityReference();
		area.m_Reference.m_sName = m_sArea;
		area.m_Reference.Sample(GetGame().GetWorld());
		area.Sample();
		if (area.IsAvailable() && own.CountInside(area) > enemy.CountInside(area))
			part = 1;
	}

	//------------------------------------------------------------------------------------------------
	override string GetResultText(int part, int all)
	{
		if (part > 0)
			return m_sSuccessText;

		return m_sFailureText;
	}
}
