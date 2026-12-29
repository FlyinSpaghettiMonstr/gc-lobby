//! Choose the destination for held radio presses without changing voice membership.
class GC_GamepadVoiceComponent : SCR_ScriptedWidgetComponent
{
	[Attribute("0")]
	protected bool m_bControllerOnly;

	[Attribute("0")]
	protected bool m_bChannelOnly;

	protected GC_LobbyManager m_Manager;
	protected GC_LobbyPlayerController m_Player;
	protected SCR_ButtonTextComponent m_Channel;
	protected SCR_ButtonTextComponent m_Faction;
	protected int m_iTarget = GC_LobbyRadio.CHAT;

	//------------------------------------------------------------------------------------------------
	override void HandlerAttached(Widget w)
	{
		super.HandlerAttached(w);
		if (SCR_Global.IsEditMode())
			return;

		m_Channel = SCR_ButtonTextComponent.GetButtonText("TalkChannel", w);
		m_Faction = SCR_ButtonTextComponent.GetButtonText("TalkFaction", w);
		if (!m_Channel || !m_Faction)
			return;
		// Match the hold hint and fit both targets in the roster's faction column.
		TextWidget.Cast(m_Channel.GetRootWidget().FindAnyWidget("Text")).SetExactFontSize(20);
		TextWidget.Cast(m_Faction.GetRootWidget().FindAnyWidget("Text")).SetExactFontSize(20);
		m_Channel.m_OnClicked.Insert(OnSelected);
		m_Faction.m_OnClicked.Insert(OnSelected);
		m_Manager = GC_LobbyManager.GetManager();
		if (m_Manager)
		{
			m_Manager.m_OnPriorityVoiceChanged.Insert(Refresh);
			m_Manager.m_OnVoiceAssignmentChanged.Insert(OnPlayerChanged);
			m_Manager.m_OnPlayerAffiliationChanged.Insert(OnPlayerChanged);
			m_Manager.m_OnLobbyPhaseChanged.Insert(OnPhaseChanged);
		}
		GetGame().OnInputDeviceIsGamepadInvoker().Insert(RefreshDevice);
		Refresh();
	}

	//------------------------------------------------------------------------------------------------
	override void HandlerDeattached(Widget w)
	{
		if (m_Channel)
			m_Channel.m_OnClicked.Remove(OnSelected);
		if (m_Faction)
			m_Faction.m_OnClicked.Remove(OnSelected);
		if (m_Player)
			m_Player.m_OnLobbyRadioChanged.Remove(Refresh);
		if (m_Manager)
		{
			m_Manager.m_OnPriorityVoiceChanged.Remove(Refresh);
			m_Manager.m_OnVoiceAssignmentChanged.Remove(OnPlayerChanged);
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
	protected void OnSelected(SCR_ButtonBaseComponent button)
	{
		if (m_Player && GetGame().GetPlayerController() == m_Player && !GetGame().GetInputManager().GetActionTriggered("VONChannel"))
		{
			m_iTarget = GC_LobbyRadio.CHAT;
			if (button == m_Faction && !m_bChannelOnly && m_Player.CanUseLobbyFactionVoice())
				m_iTarget = GC_LobbyRadio.FACTION;
		}
		Refresh();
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
		if (!m_wRoot || !m_Channel || !m_Faction)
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
		bool canTalk = gamepad && m_Player && m_Player.CanUseLobbyTalkSlot(GC_LobbyRadio.CHAT);
		bool both = canTalk && !m_bChannelOnly && m_Player.CanUseLobbyFactionVoice();
		if (!both)
		{
			m_iTarget = GC_LobbyRadio.CHAT;
			Widget focus = GetGame().GetWorkspace().GetFocusedWidget();
			if (gamepad && (focus == m_Channel.GetRootWidget() || focus == m_Faction.GetRootWidget()))
			{
				GC_LobbyPhaseMenu owner = GC_LobbyPhaseMenu.Cast(GetGame().GetMenuManager().GetOwnerMenu(focus));
				if (owner)
					owner.QueueControllerFocus();
			}
		}

		m_wRoot.FindAnyWidget("Bindings").SetVisible(!gamepad && !m_bControllerOnly);
		m_wRoot.FindAnyWidget("GamepadVoice").SetVisible(canTalk);
		m_wRoot.FindAnyWidget("ChannelOnly").SetVisible(!both);
		m_Channel.SetVisible(both);
		m_Faction.SetVisible(both);
		m_Channel.SetToggled(m_iTarget == GC_LobbyRadio.CHAT, false, false);
		m_Faction.SetToggled(m_iTarget == GC_LobbyRadio.FACTION, false, false);
	}
}
