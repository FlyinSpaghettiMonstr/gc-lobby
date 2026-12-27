class GC_LobbyPlayerLoadoutComponentClass : SCR_PlayerLoadoutComponentClass
{
}

//! A role prefab can supply all gear without a native deploy-menu catalogue.
class GC_LobbyPlayerLoadoutComponent : SCR_PlayerLoadoutComponent
{
	//------------------------------------------------------------------------------------------------
	override protected void OnFactionChanged(FactionAffiliationComponent owner, Faction old, Faction current)
	{
		// The inherited callback only validates a previously assigned native loadout.
		if (!m_Loadout && GC_LobbyGameMode.GetGameMode() && !GetGame().GetLoadoutManager())
			return;

		super.OnFactionChanged(owner, old, current);
	}
}
