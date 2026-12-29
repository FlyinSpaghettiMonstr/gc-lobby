//! Ends the mission by points. The sides and their objectives are on the game mode's GC_ScoredResultsComponent.
[BaseContainerProps(), BaseContainerCustomStringTitleField("End Mission With Results Action")]
class GC_EndMissionWithResultsAction : GC_ActionBase
{
	[Attribute("", UIWidgets.EditBox, "How the mission ended, in one sentence, such as The militia is back at its camp. Up to 200 characters. The points decide who won. Needs a GC_ScoredResultsComponent with two Sides and their Objectives on the GC_LobbyGameMode.")]
	string m_sReason;

	//------------------------------------------------------------------------------------------------
	override GC_RuleAction BuildAction()
	{
		GC_EndMissionWithResultsScript script = new GC_EndMissionWithResultsScript();
		script.m_sReason = m_sReason;
		GC_RuleAction action = new GC_RuleAction();
		action.m_eDo = GC_ERuleAction.CUSTOM_SCRIPT;
		action.m_Script = script;
		return action;
	}
}

class GC_EndMissionWithResultsScript : GC_MissionScript
{
	string m_sReason;

	//------------------------------------------------------------------------------------------------
	override bool Run(GC_LobbyManager manager)
	{
		GC_ScoredResultsComponent results = GC_ScoredResultsComponent.GetInstance();
		if (results)
			return results.EndMission(manager, m_sReason);

		// A mission without the component still has to end.
		Print("GC | Results | End Mission With Results Action needs a GC_ScoredResultsComponent on the GC_LobbyGameMode. The mission ends without results.", LogLevel.ERROR);
		return manager && manager.EnterPostGame(GC_MissionResult.Build(0, null), m_sReason);
	}
}
