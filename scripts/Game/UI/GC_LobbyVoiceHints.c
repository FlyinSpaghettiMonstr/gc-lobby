//! The existing voice legend displays the active radio and the native cycle binding.
class GC_LobbyVoiceHints : SCR_ScriptedWidgetComponent
{
	[Attribute("0")]
	protected bool m_bControllerOnly;

	[Attribute("0")]
	protected bool m_bChannelOnly;

	protected GC_LobbyManager m_Manager;
	protected GC_LobbyPlayerController m_Player;
	protected RichTextWidget m_wBindings;
	protected int m_iTarget = GC_LobbyRadio.CHAT;

	//------------------------------------------------------------------------------------------------
	override void HandlerAttached(Widget w)
	{
		super.HandlerAttached(w);
		if (SCR_Global.IsEditMode())
			return;

		m_wBindings = RichTextWidget.Cast(w.FindAnyWidget("Bindings"));
		if (!m_wBindings)
			return;

		m_Manager = GC_LobbyManager.GetManager();
		if (m_Manager)
		{
			m_Manager.m_OnPriorityVoiceChanged.Insert(Refresh);
			m_Manager.m_OnVoiceAssignmentChanged.Insert(OnPlayerChanged);
			m_Manager.m_OnPlayerRoleChanged.Insert(OnPlayerChanged);
			m_Manager.m_OnPlayerAffiliationChanged.Insert(OnPlayerChanged);
			m_Manager.m_OnLobbyPhaseChanged.Insert(OnPhaseChanged);
		}
		GetGame().OnInputDeviceIsGamepadInvoker().Insert(RefreshDevice);
		Refresh();
	}

	//------------------------------------------------------------------------------------------------
	override void HandlerDeattached(Widget w)
	{
		if (m_Player)
			m_Player.m_OnLobbyRadioChanged.Remove(Refresh);
		if (m_Manager)
		{
			m_Manager.m_OnPriorityVoiceChanged.Remove(Refresh);
			m_Manager.m_OnVoiceAssignmentChanged.Remove(OnPlayerChanged);
			m_Manager.m_OnPlayerRoleChanged.Remove(OnPlayerChanged);
			m_Manager.m_OnPlayerAffiliationChanged.Remove(OnPlayerChanged);
			m_Manager.m_OnLobbyPhaseChanged.Remove(OnPhaseChanged);
		}
		if (GetGame())
			GetGame().OnInputDeviceIsGamepadInvoker().Remove(RefreshDevice);
		super.HandlerDeattached(w);
	}

	//------------------------------------------------------------------------------------------------
	int GetTarget()
	{
		return m_iTarget;
	}

	//------------------------------------------------------------------------------------------------
	bool CycleRadio()
	{
		if (!m_Player || m_bChannelOnly || GetGame().GetPlayerController() != m_Player
			|| !m_Player.CanUseLobbyTalkSlot(GC_LobbyRadio.CHAT) || !m_Player.CanUseLobbyFactionVoice())
			return false;

		if (m_iTarget == GC_LobbyRadio.CHAT)
			m_iTarget = GC_LobbyRadio.FACTION;
		else
			m_iTarget = GC_LobbyRadio.CHAT;
		Refresh();
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnPlayerChanged(int playerId)
	{
		if (!m_Player || m_Player.GetPlayerId() == playerId)
			Refresh();
	}

	//------------------------------------------------------------------------------------------------
	protected void OnPhaseChanged(SCR_EGameModeState phase)
	{
		m_iTarget = GC_LobbyRadio.CHAT;
		Refresh();
	}

	//------------------------------------------------------------------------------------------------
	void Refresh()
	{
		RefreshDevice(GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD);
	}

	//------------------------------------------------------------------------------------------------
	protected void RefreshDevice(bool gamepad)
	{
		if (!m_wBindings)
			return;
		GC_LobbyPlayerController player = GC_LobbyPlayerController.Cast(GetGame().GetPlayerController());
		if (m_Player != player)
		{
			if (m_Player)
				m_Player.m_OnLobbyRadioChanged.Remove(Refresh);
			m_Player = player;
			if (m_Player)
				m_Player.m_OnLobbyRadioChanged.Insert(Refresh);
			m_iTarget = GC_LobbyRadio.CHAT;
		}
		if (!gamepad)
		{
			m_iTarget = GC_LobbyRadio.CHAT;
			m_wBindings.SetVisible(!m_bControllerOnly);
			if (m_bChannelOnly || !m_Player || !m_Player.CanUseLobbyFactionVoice())
				m_wBindings.SetText("#GC-Voice_PreviewBindings");
			else
				m_wBindings.SetText("#GC-Voice_MenuBindings");
			return;
		}

		bool canTalk = m_Player && m_Player.CanUseLobbyTalkSlot(GC_LobbyRadio.CHAT);
		m_wBindings.SetVisible(canTalk);
		if (!canTalk || m_bChannelOnly || !m_Player.CanUseLobbyFactionVoice())
		{
			m_iTarget = GC_LobbyRadio.CHAT;
			m_wBindings.SetText("#GC-Voice_Hold");
		}
		else if (m_iTarget == GC_LobbyRadio.FACTION)
			m_wBindings.SetText("#GC-Voice_Faction");
		else
			m_wBindings.SetText("#GC-Voice_Channel");
	}
}
