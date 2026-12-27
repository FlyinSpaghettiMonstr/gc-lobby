//! Keep the same replicated inventory class chain on the Workbench host and its game peers.
modded class SCR_InventoryStorageManagerComponent
{
	//------------------------------------------------------------------------------------------------
	override bool IsAnimationReady()
	{
#ifdef WORKBENCH
		// The editor's posed character cannot play gameplay item gestures.
		if (GC_WorkbenchItemBrowser.IsActive(GetOwner()))
			return true;
#endif
		return super.IsAnimationReady();
	}
}
