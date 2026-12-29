//! Pause opens over the focused phase screen so resuming returns to the same view.
class GC_LobbyPhaseMenu : ChimeraMenuBase
{
	protected ref GC_LobbyMenuChat m_MenuChat;

	//------------------------------------------------------------------------------------------------
	//! The welcome can move between Preview and Slotting while the website offer remains active.
	static void RequestTutorialChat(SCR_ButtonBaseComponent button)
	{
		GC_LobbyPhaseMenu phase = GC_LobbyPhaseMenu.Cast(GetGame().GetMenuManager().GetTopMenu());
		if (phase && phase.m_MenuChat && button)
			phase.m_MenuChat.QueueChat(button.GetRootWidget());
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuFocusGained()
	{
		super.OnMenuFocusGained();
		GetGame().GetInputManager().AddActionListener(UIConstants.MENU_ACTION_BACK, EActionTrigger.DOWN, RequestPhasePause);
		GetGame().GetInputManager().AddActionListener(UIConstants.MENU_ACTION_SELECT_HOLD, EActionTrigger.DOWN, GC_ContextMenuComponent.OpenFocused);
		GetGame().OnInputDeviceIsGamepadInvoker().Insert(OnControllerChanged);
		QueueControllerFocus();
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuFocusLost()
	{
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
		GC_LobbyPlayerController player = GC_LobbyPlayerController.Cast(GetGame().GetPlayerController());
		if (player && player.GC_WelcomeCurrent() && IsFocused() && (!m_MenuChat || !m_MenuChat.IsOpen()))
			GetGame().GetInputManager().ActivateContext("GC_LobbyPanel");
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
		if (IsUsableMenuControl(workspace.GetFocusedWidget()))
			return;

		if (IsUsableMenuControl(previous))
		{
			workspace.SetFocusedWidget(previous);
			return;
		}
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
