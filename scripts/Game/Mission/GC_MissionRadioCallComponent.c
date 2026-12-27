//! Opt in on the active mode only. The scenario decides whether the caller
//! has a usable radio on the required net and whether the request is valid.
class GC_MissionRadioCallComponentClass : SCR_BaseGameModeComponentClass
{
}

class GC_MissionRadioCallComponent : SCR_BaseGameModeComponent
{
	void OnRadioCall(IEntity caller)
	{
	}
}

modded class GC_LobbyPlayerController
{
	//------------------------------------------------------------------------------------------------
	void RequestMissionRadioCall()
	{
		if (GetGame().GetPlayerController() != this || !GC_LobbyManager.GetManager())
			return;

		if (Replication.IsServer())
			RpcAsk_MissionRadioCall();
		else
			Rpc(RpcAsk_MissionRadioCall);
	}

	//------------------------------------------------------------------------------------------------
	//! No client-supplied entity, faction, frequency or action identifier.
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void RpcAsk_MissionRadioCall()
	{
		GC_LobbyManager manager = GC_LobbyManager.GetManager();
		if (!Replication.IsServer() || !manager || manager.GetLobbyPhase() != SCR_EGameModeState.GAME)
			return;

		IEntity caller = GetControlledEntity();
		if (!caller || caller.FindComponent(GC_LobbySpectatorBodyComponent) || GetGame().GetPlayerManager().GetPlayerControlledEntity(GetPlayerId()) != caller)
			return;

		GC_MissionRadioCallComponent receiver = GC_MissionRadioCallComponent.Cast(manager.GetOwner().FindComponent(GC_MissionRadioCallComponent));
		if (receiver)
			receiver.OnRadioCall(caller);
	}
}
