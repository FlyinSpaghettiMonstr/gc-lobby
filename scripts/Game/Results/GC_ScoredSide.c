//! One side of the results screen. The mission maker has to describe exactly two.
[BaseContainerProps(), BaseContainerCustomTitleField("m_sFaction")]
class GC_ScoredSide
{
	[Attribute("", UIWidgets.Auto, "REQUIRED. Faction key of this side, such as US or USSR.")]
	FactionKey m_sFaction;

	[Attribute("", UIWidgets.Object, "REQUIRED. What this side gets points for, 1 to 6 entries, shown in this order. Give both sides the same total, normally 1000 points.")]
	ref array<ref GC_ScoredObjective> m_aObjectives;

	[Attribute("", UIWidgets.EditBox, "Name above the column. Empty: the faction's name.")]
	string m_sName;

	[Attribute("", UIWidgets.EditBox, "Word used in the verdict, such as CANADIAN for CANADIAN TACTICAL VICTORY. Empty: the name above the column.")]
	string m_sVictoryName;

	[Attribute("", UIWidgets.Auto, "World names of the AI groups whose men count for this side. Players of the faction always count. Empty: every AI soldier of the faction counts. A man stays with the group he was first seen in.")]
	ref array<string> m_aGroups;

	[Attribute("", UIWidgets.EditBox, "Heading above the personnel numbers, such as BASE GARRISON. Empty: the name above the column.")]
	string m_sPersonnelName;

	[Attribute("", UIWidgets.EditBox, "Only with Groups. Label of a line for the faction's other AI soldiers, who are listed but give no points, such as Reinforcements, no points. Empty: no such line.")]
	string m_sOthersName;

	[Attribute("", UIWidgets.Auto, "World names of the vehicles listed under Vehicles lost. This gives no points. Empty: the line is left out.")]
	ref array<string> m_aVehicles;

	//------------------------------------------------------------------------------------------------
	string GetDisplayName()
	{
		if (!m_sName.IsEmpty())
			return m_sName;

		Faction faction = GetGame().GetFactionManager().GetFactionByKey(m_sFaction);
		if (faction)
			return WidgetManager.Translate(faction.GetFactionName());

		return m_sFaction;
	}

	//------------------------------------------------------------------------------------------------
	string GetVictoryName()
	{
		if (!m_sVictoryName.IsEmpty())
			return m_sVictoryName;

		return GetDisplayName();
	}

	//------------------------------------------------------------------------------------------------
	string GetPersonnelName()
	{
		if (!m_sPersonnelName.IsEmpty())
			return m_sPersonnelName;

		return GetDisplayName();
	}

	//------------------------------------------------------------------------------------------------
	GC_ScoredObjective FindObjective(string title)
	{
		foreach (GC_ScoredObjective objective : m_aObjectives)
		{
			if (objective.m_sTitle == title)
				return objective;
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	int GetMaximumPoints()
	{
		int sum;
		foreach (GC_ScoredObjective objective : m_aObjectives)
		{
			sum += objective.m_iPoints;
		}

		return sum;
	}
}
