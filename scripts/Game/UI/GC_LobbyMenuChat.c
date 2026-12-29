//! Owns native chat input/update/cleanup for GC Lobby menus that contain ChatHud.
class GC_LobbyMenuChat
{
	protected MenuBase m_Menu;
	protected SCR_ChatPanel m_Panel;
	protected InputManager m_InputManager;
	protected Widget m_wBeforeChat;

	//------------------------------------------------------------------------------------------------
	static bool OwnsChat(MenuBase menu)
	{
		return GC_Lobby_PreviewMenu.Cast(menu) || GC_Lobby_SlottingMenu.Cast(menu)
			|| GC_Lobby_SpectatorMenu.Cast(menu) || GC_Lobby_DebriefMenu.Cast(menu)
			|| GC_Lobby_VotingMenu.Cast(menu) || GC_AdminToolsMenu.Cast(menu);
	}

	//------------------------------------------------------------------------------------------------
	void Start(MenuBase menu)
	{
		m_Menu = menu;
		Widget panelWidget = menu.GetRootWidget().FindAnyWidget("ChatPanel");
		if (!panelWidget)
			return;

		m_Panel = SCR_ChatPanel.Cast(panelWidget.FindHandler(SCR_ChatPanel));
		if (m_Panel && GC_LobbyPhaseMenu.Cast(menu))
		{
			m_Panel.GetOnChatOpen().Insert(OnPhaseChatOpen);
			m_Panel.GetOnChatClosed().Insert(OnPhaseChatClosed);
		}
		m_InputManager = GetGame().GetInputManager();
		if (m_Panel && m_InputManager)
			m_InputManager.AddActionListener("ChatToggle", EActionTrigger.DOWN, OnToggleRequested);
		Show();
	}

	//------------------------------------------------------------------------------------------------
	protected void OnPhaseChatOpen()
	{
		if (!m_Menu || !m_Menu.IsFocused())
			return;

		m_wBeforeChat = GetGame().GetWorkspace().GetFocusedWidget();
		GC_LobbyPlayerController player = GC_LobbyPlayerController.Cast(GetGame().GetPlayerController());
		if (player)
			player.GC_SuspendWelcome(GC_LobbyPhaseMenu.Cast(m_Menu));
	}

	//------------------------------------------------------------------------------------------------
	protected void OnPhaseChatClosed()
	{
		GC_LobbyPhaseMenu phase = GC_LobbyPhaseMenu.Cast(m_Menu);
		if (phase && phase.IsFocused())
			phase.QueueControllerFocus(m_wBeforeChat);
		m_wBeforeChat = null;
	}

	//------------------------------------------------------------------------------------------------
	void Show()
	{
		if (!m_Panel || !GC_LobbyManager.GetManager())
			return;

		SCR_ChatPanelManager manager = SCR_ChatPanelManager.GetInstance();
		manager.HideAllChatPanels();
		manager.ShowChatPanel(m_Panel);
	}

	//------------------------------------------------------------------------------------------------
	void Hide()
	{
		Close();
		if (m_Panel)
			m_Panel.GetWidget().SetVisible(false);
	}

	//------------------------------------------------------------------------------------------------
	void Update(float timeSlice)
	{
		// Incoming messages start the native fade directly, even with the input closed.
		if (!m_Panel || !m_Panel.GC_NeedsMenuUpdate())
			return;

		if (m_Panel.IsOpen() && (GetGame().GetMenuManager().GetTopMenu() != m_Menu || !m_Menu.GetRootWidget().IsVisible()))
			Close();
		m_Panel.OnUpdateChat(timeSlice);
	}

	//------------------------------------------------------------------------------------------------
	bool IsOpen()
	{
		return m_Panel && m_Panel.IsOpen();
	}

	//------------------------------------------------------------------------------------------------
	void Close()
	{
		GetGame().GetCallqueue().Remove(Toggle);
		if (IsOpen())
			SCR_ChatPanelManager.GetInstance().CloseChatPanel(m_Panel);
	}

	//------------------------------------------------------------------------------------------------
	void Stop()
	{
		if (m_Panel && GC_LobbyPhaseMenu.Cast(m_Menu))
		{
			m_Panel.GetOnChatOpen().Remove(OnPhaseChatOpen);
			m_Panel.GetOnChatClosed().Remove(OnPhaseChatClosed);
		}
		Close();
		if (m_InputManager)
			m_InputManager.RemoveActionListener("ChatToggle", EActionTrigger.DOWN, OnToggleRequested);
		m_InputManager = null;
		m_wBeforeChat = null;
		m_Panel = null;
		m_Menu = null;
		GetGame().GetCallqueue().CallLater(SCR_ChatPanelManager.GetInstance().OnMenuClosed, 1);
	}

	//------------------------------------------------------------------------------------------------
	void OnToggleRequested()
	{
		QueueChat();
	}

	//------------------------------------------------------------------------------------------------
	//! Defer past the Select event so that it cannot also submit the message.
	void QueueChat(Widget tutorialButton = null)
	{
		GetGame().GetCallqueue().Remove(Toggle);
		GetGame().GetCallqueue().CallLater(Toggle, 0, false, tutorialButton != null, tutorialButton);
	}

	//------------------------------------------------------------------------------------------------
	protected void Toggle(bool writeToAdmin, Widget source)
	{
		if (!GC_LobbyManager.GetManager() || !m_Panel || !m_Menu)
			return;
		if (GetGame().GetMenuManager().GetTopMenu() != m_Menu || !m_Menu.GetRootWidget().IsVisible())
			return;

		if (writeToAdmin)
		{
			GC_LobbyPhaseMenu phase = GC_LobbyPhaseMenu.Cast(m_Menu);
			if (!phase || !phase.CanShowWelcome() || !source || !source.IsVisibleInHierarchy() || !source.IsEnabledInHierarchy())
				return;
			Widget modal = GetGame().GetWorkspace().GetModal();
			if (modal && !SCR_WidgetTools.InHierarchy(source, modal))
				return;
		}
		if (m_Panel.IsOpen())
			Close();
		else
			m_Panel.GC_OpenMenuChat(writeToAdmin);
	}
}

//! Lobby menus own their chat input, including while the spectator HUD is hidden.
//! Do not let the gameplay HUD open an invisible input that consumes later actions.
modded class SCR_ChatHud
{
	//------------------------------------------------------------------------------------------------
	override protected void Callback_OnToggleAction()
	{
		if (GC_LobbyManager.GetManager())
		{
			MenuBase menu = GetGame().GetMenuManager().GetTopMenu();
			if (GC_LobbyMenuChat.OwnsChat(menu))
				return;
		}
		super.Callback_OnToggleAction();
	}
}

//! A gameplay HUD may attach after the lobby menu. Keep native panel selection
//! consistent with MenuRootBase.ShowChat when that late panel registers.
[BaseContainerProps(configRoot: true)]
modded class SCR_ChatPanelManager
{
	//------------------------------------------------------------------------------------------------
	override void Register(SCR_ChatPanel panel)
	{
		super.Register(panel);
		if (!GC_LobbyManager.GetManager())
			return;

		MenuBase menu = GetGame().GetMenuManager().GetTopMenu();
		if (!GC_LobbyMenuChat.OwnsChat(menu))
			return;

		Widget root = menu.GetRootWidget();
		Widget chatWidget = root.FindAnyWidget("ChatPanel");
		if (!chatWidget)
			return;

		SCR_ChatPanel menuPanel = SCR_ChatPanel.Cast(chatWidget.FindHandler(SCR_ChatPanel));
		if (!menuPanel)
			return;

		HideAllChatPanels();
		ShowChatPanel(menuPanel);
	}
}
