//! Pause opens over the focused phase screen so resuming returns to the same view.
class GC_LobbyPhaseMenu : ChimeraMenuBase
{
	protected ref GC_LobbyMenuChat m_MenuChat;
	protected GC_LobbyVoiceHints m_VoiceHints;
	protected ref GC_LobbyMenuFocus m_MenuFocus = new GC_LobbyMenuFocus();
	protected Widget m_wResumeFocus;

	//------------------------------------------------------------------------------------------------
	override void OnMenuFocusGained()
	{
		super.OnMenuFocusGained();
		m_MenuFocus.Start(this);
		Widget hints = GetRootWidget().FindAnyWidget("VoiceHints");
		if (hints)
		{
			m_VoiceHints = GC_LobbyVoiceHints.Cast(hints.FindHandler(GC_LobbyVoiceHints));
			if (m_VoiceHints)
				m_VoiceHints.Refresh();
		}
		GetGame().GetInputManager().AddActionListener("VONTransceiverCycle", EActionTrigger.DOWN, CycleLobbyRadio);
		GetGame().GetInputManager().AddActionListener(UIConstants.MENU_ACTION_BACK, EActionTrigger.DOWN, RequestPhasePause);
		GetGame().GetInputManager().AddActionListener(UIConstants.MENU_ACTION_SELECT_HOLD, EActionTrigger.DOWN, GC_ContextMenuComponent.OpenFocused);
		GetGame().OnInputDeviceIsGamepadInvoker().Insert(OnControllerChanged);
		QueueControllerFocus(m_wResumeFocus);
		m_wResumeFocus = null;
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuFocusLost()
	{
		// Returning from another menu should resume at the row that opened it.
		if (GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD)
			m_wResumeFocus = GetGame().GetWorkspace().GetFocusedWidget();
		GC_ContextMenuComponent.CloseFor(this);
		m_MenuFocus.Stop();
		GetGame().GetInputManager().RemoveActionListener("VONTransceiverCycle", EActionTrigger.DOWN, CycleLobbyRadio);
		m_VoiceHints = null;
		GC_LobbyPlayerController player = GC_LobbyPlayerController.Cast(GetGame().GetPlayerController());
		if (player)
			player.GC_SuspendWelcome(this);
		GetGame().GetInputManager().RemoveActionListener(UIConstants.MENU_ACTION_BACK, EActionTrigger.DOWN, RequestPhasePause);
		GetGame().GetInputManager().RemoveActionListener(UIConstants.MENU_ACTION_SELECT_HOLD, EActionTrigger.DOWN, GC_ContextMenuComponent.OpenFocused);
		GetGame().OnInputDeviceIsGamepadInvoker().Remove(OnControllerChanged);
		GetGame().GetCallqueue().Remove(RestoreControllerFocus);
		GetGame().GetCallqueue().Remove(OpenPhasePause);
		super.OnMenuFocusLost();
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuUpdate(float tDelta)
	{
		super.OnMenuUpdate(tDelta);
		m_MenuFocus.Update(IsFocused() && (!m_MenuChat || !m_MenuChat.IsOpen()));
		GC_LobbyPlayerController player = GC_LobbyPlayerController.Cast(GetGame().GetPlayerController());
		if (player && player.GC_WelcomeCurrent() && IsFocused() && (!m_MenuChat || !m_MenuChat.IsOpen()))
			GetGame().GetInputManager().ActivateContext("GC_LobbyPanel");
	}

	//------------------------------------------------------------------------------------------------
	int GetLobbyTalkSlot()
	{
		if (m_VoiceHints)
			return m_VoiceHints.GetTarget();
		return GC_LobbyRadio.CHAT;
	}

	//------------------------------------------------------------------------------------------------
	protected void CycleLobbyRadio()
	{
		// The default cycle chord includes Back. Its release must not also dismiss this screen.
		if (m_VoiceHints && CanFocusController() && m_VoiceHints.CycleRadio())
			GetGame().GetInputManager().ResetAction(UIConstants.MENU_ACTION_BACK);
	}

	//------------------------------------------------------------------------------------------------
	protected void OnControllerChanged(bool isGamepad)
	{
		if (isGamepad)
			QueueControllerFocus();
	}

	//------------------------------------------------------------------------------------------------
	//! Wait for the menu's dynamic rows and the closing control to finish their updates.
	void QueueControllerFocus(Widget previous = null)
	{
		GetGame().GetCallqueue().Remove(RestoreControllerFocus);
		GetGame().GetCallqueue().CallLater(RestoreControllerFocus, 0, false, previous);
	}

	//------------------------------------------------------------------------------------------------
	bool CanShowWelcome()
	{
		return IsFocused() && (!m_MenuChat || !m_MenuChat.IsOpen()) && !GetGame().GetMenuManager().IsAnyDialogOpen()
			&& !GC_ContextMenuComponent.IsOpen();
	}

	//------------------------------------------------------------------------------------------------
	protected bool CanFocusController()
	{
		return IsFocused() && GC_LobbyGameMode.GetGameMode() && (!m_MenuChat || !m_MenuChat.IsOpen())
			&& GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD
			&& !GetGame().GetMenuManager().IsAnyDialogOpen() && !GetGame().GetWorkspace().GetModal()
			&& !GC_ContextMenuComponent.IsOpen();
	}

	//------------------------------------------------------------------------------------------------
	protected Widget GetDefaultControllerFocus()
	{
		return null;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsUsableMenuControl(Widget control)
	{
		return control && control.IsFocusable() && control.IsVisibleInHierarchy() && control.IsEnabledInHierarchy()
			&& GetGame().GetMenuManager().GetOwnerMenu(control) == this;
	}

	//------------------------------------------------------------------------------------------------
	protected void RestoreControllerFocus(Widget previous = null)
	{
		if (!IsFocused() || !GC_LobbyGameMode.GetGameMode() || (m_MenuChat && m_MenuChat.IsOpen()))
			return;

		GC_LobbyPlayerController player = GC_LobbyPlayerController.Cast(GetGame().GetPlayerController());
		if (player)
		{
			player.GC_TryWelcome();
			if (player.GC_OwnsWelcome(this))
				return;
		}
		if (!CanFocusController())
			return;

		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (IsUsableMenuControl(previous))
		{
			if (workspace.GetFocusedWidget() != previous)
				workspace.SetFocusedWidget(previous);
			return;
		}
		if (IsUsableMenuControl(workspace.GetFocusedWidget()))
			return;

		Widget target = GetDefaultControllerFocus();
		if (target && target.IsFocusable() && target.IsVisibleInHierarchy() && target.IsEnabledInHierarchy())
			workspace.SetFocusedWidget(target);
	}

	//------------------------------------------------------------------------------------------------
	protected bool DismissOverlay()
	{
		GC_LobbyPlayerController player = GC_LobbyPlayerController.Cast(GetGame().GetPlayerController());
		return player && player.GC_DismissWelcome();
	}

	//------------------------------------------------------------------------------------------------
	protected void RequestPhasePause()
	{
		// Opening after the back event prevents that same press from dismissing Pause.
		if (!IsFocused() || !GC_LobbyGameMode.GetGameMode() || (m_MenuChat && m_MenuChat.IsOpen())
			|| GetGame().GetMenuManager().IsAnyDialogOpen() || GC_ContextMenuComponent.IsOpen())
			return;
		if (DismissOverlay() || GetGame().GetWorkspace().GetModal())
			return;
		GetGame().GetCallqueue().Remove(OpenPhasePause);
		GetGame().GetCallqueue().CallLater(OpenPhasePause, 0);
	}

	//------------------------------------------------------------------------------------------------
	protected void OpenPhasePause()
	{
		if (IsFocused() && GC_LobbyGameMode.GetGameMode() && !GetGame().GetMenuManager().IsAnyDialogOpen())
			ArmaReforgerScripted.OpenPauseMenu(false, true);
	}
}
