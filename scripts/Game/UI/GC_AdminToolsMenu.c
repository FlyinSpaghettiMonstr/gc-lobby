//! Native menu lifetime, focus and input ownership for the full-screen tools.
class GC_AdminToolsMenu : ChimeraMenuBase
{
	protected ref GC_LobbyMenuChat m_MenuChat;
	protected ref GC_LobbyMenuFocus m_MenuFocus = new GC_LobbyMenuFocus();

	//------------------------------------------------------------------------------------------------
	override void OnMenuOpen()
	{
		super.OnMenuOpen();
		m_MenuChat = new GC_LobbyMenuChat();
		m_MenuChat.Start(this);
		SCR_PlayerController controller = SCR_PlayerController.Cast(GetGame().GetPlayerController());
		if (controller)
			controller.GC_RequestAdminViewOpen(false);
		GetGame().GetInputManager().AddActionListener("MenuBack", EActionTrigger.DOWN, OnBack);
	}

	//------------------------------------------------------------------------------------------------
	//! The server may lose a role before the client receives a notification.
	override void OnMenuUpdate(float tDelta)
	{
		super.OnMenuUpdate(tDelta);
		if (!GC_AdminSession.HasAccess(GetGame().GetPlayerController()))
		{
			Close();
			return;
		}

		if (m_MenuChat)
			m_MenuChat.Update(tDelta);
		m_MenuFocus.Update(IsFocused() && (!m_MenuChat || !m_MenuChat.IsOpen()));
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuFocusGained()
	{
		super.OnMenuFocusGained();
		m_MenuFocus.Start(this);
		GetGame().GetInputManager().AddActionListener(UIConstants.MENU_ACTION_SELECT_HOLD, EActionTrigger.DOWN, GC_ContextMenuComponent.OpenFocused);
		GetGame().OnInputDeviceIsGamepadInvoker().Insert(FocusTools);
		FocusTools(GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD);
		if (m_MenuChat)
			m_MenuChat.Show();
		WidgetManager.SetCursor(0);
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuFocusLost()
	{
		GC_ContextMenuComponent.CloseFor(this);
		m_MenuFocus.Stop();
		GetGame().GetInputManager().RemoveActionListener(UIConstants.MENU_ACTION_SELECT_HOLD, EActionTrigger.DOWN, GC_ContextMenuComponent.OpenFocused);
		GetGame().OnInputDeviceIsGamepadInvoker().Remove(FocusTools);
		if (m_MenuChat)
			m_MenuChat.Hide();
		super.OnMenuFocusLost();
	}

	//------------------------------------------------------------------------------------------------
	protected void FocusTools(bool gamepad)
	{
		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (!gamepad || !IsFocused() || workspace.GetModal() || (m_MenuChat && m_MenuChat.IsOpen()))
			return;

		Widget focus = workspace.GetFocusedWidget();
		if (focus && focus.IsVisibleInHierarchy() && focus.IsEnabledInHierarchy() && focus.IsFocusable())
			return;

		workspace.SetFocusedWidget(GetRootWidget().FindAnyWidget("ToolModeration"));
	}

	//------------------------------------------------------------------------------------------------
	protected void OnBack()
	{
		if (!IsFocused() || (m_MenuChat && m_MenuChat.IsOpen()) || GC_ContextMenuComponent.IsOpen()
			|| GC_AdminPlayerPicker.CloseControllerRoster() || GetGame().GetWorkspace().GetModal())
			return;
		GetGame().GetCallqueue().CallLater(Close, 0);
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuClose()
	{
		if (m_MenuChat)
			m_MenuChat.Stop();
		m_MenuChat = null;
		GC_AdminToolsComponent panel = GC_AdminToolsComponent.Cast(GetRootWidget().FindHandler(GC_AdminToolsComponent));
		if (panel)
			panel.HidePlayerLists();
		GetGame().GetCallqueue().Remove(Close);
		GetGame().GetInputManager().RemoveActionListener("MenuBack", EActionTrigger.DOWN, OnBack);
		super.OnMenuClose();
	}
}
