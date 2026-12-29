//! Local presentation lasts at most one connection. Never gate a gameplay request on a tip.
modded class GC_LobbyPlayerController
{
	//! Include early offers in the owner's initial replication snapshot.
	[RplProp(condition: RplCondition.OwnerOnly, onRplName: "GC_TryWelcome")]
	protected bool m_bGC_WelcomeOffered;
	protected bool m_bGC_FirstVisit;
	protected bool m_bGC_ChoseFaction;
	protected bool m_bGC_RosterDismissed;
	protected static const ResourceName GC_WELCOME_LAYOUT = "{6BFA000200000001}UI/layouts/Lobby_Welcome.layout";
	protected static const string GC_DISCORD_HOST = "discord.globalconflicts.net";
	protected bool m_bGC_TutorialStarted;
	protected GC_LobbyManager m_GC_WelcomeManager;
	protected Widget m_wGC_Welcome;
	protected GC_LobbyPhaseMenu m_GC_WelcomeMenu;
	protected bool m_bGC_WelcomeModal;
	protected SCR_ButtonTextComponent m_GC_Continue;
	protected SCR_ButtonTextComponent m_GC_Skip;
	protected SCR_ButtonTextComponent m_GC_Discord;
	protected SCR_ButtonTextComponent m_GC_WelcomeChat;
	ref ScriptInvoker m_OnGC_FirstVisit = new ScriptInvoker();

	//------------------------------------------------------------------------------------------------
	void GC_OfferFirstVisit()
	{
		if (!Replication.IsServer() || !GC_LobbyGameMode.GetGameMode())
			return;
		m_bGC_WelcomeOffered = true;
		Replication.BumpMe();
		if (GetGame().GetPlayerController() == this)
			GC_TryWelcome();
	}

	//------------------------------------------------------------------------------------------------
	override protected void OnInit(IEntity owner)
	{
		super.OnInit(owner);
		if (GetGame().InPlayMode() && !Replication.IsServer())
			GC_TryWelcome();
	}

	//------------------------------------------------------------------------------------------------
	void GC_TryWelcome()
	{
		if (!m_bGC_WelcomeOffered || (m_bGC_FirstVisit && !m_wGC_Welcome))
			return;

		auto queue = GetGame().GetCallqueue();
		queue.Remove(GC_TryWelcome);
		if (!GetGame().GetGameMode() || !GetGame().GetPlayerController() || ArmaReforgerLoadingAnim.IsOpen())
		{
			queue.CallLater(GC_TryWelcome, 250);
			return;
		}
		if (!GC_LobbyGameMode.GetGameMode() || GetGame().GetPlayerController() != this)
			return;

		// A late website reply must never cover a spawned player or the spectator camera.
		// An eligible phase retries on focus gain, including after a pause or a role change.
		GC_LobbyPhaseMenu menu = GC_LobbyPhaseMenu.Cast(GetGame().GetMenuManager().GetTopMenu());
		if (!GC_Lobby_PreviewMenu.Cast(menu) && !GC_Lobby_SlottingMenu.Cast(menu))
			return;

		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (!workspace || !menu.CanShowWelcome() || (workspace.GetModal() && workspace.GetModal() != m_wGC_Welcome))
		{
			queue.CallLater(GC_TryWelcome, 250);
			return;
		}
		bool changedMenu = m_GC_WelcomeMenu != menu;
		m_GC_WelcomeMenu = menu;
		if (m_wGC_Welcome)
		{
			m_wGC_Welcome.SetVisible(true);
			if (m_bGC_TutorialStarted)
				workspace.SetFocusedWidget(m_GC_WelcomeChat.GetRootWidget());
			else
				GC_FocusWelcome();
			if (changedMenu)
				m_OnGC_FirstVisit.Invoke();
			return;
		}
		m_wGC_Welcome = workspace.CreateWidgets(GC_WELCOME_LAYOUT, workspace);
		if (!m_wGC_Welcome)
		{
			queue.CallLater(GC_TryWelcome, 1000);
			return;
		}
		GC_BindWelcome();
		m_bGC_FirstVisit = true;
		GC_FocusWelcome();
		m_OnGC_FirstVisit.Invoke();
	}

	//------------------------------------------------------------------------------------------------
	bool GC_OwnsWelcome(GC_LobbyPhaseMenu menu)
	{
		return m_wGC_Welcome && m_GC_WelcomeMenu == menu;
	}

	//------------------------------------------------------------------------------------------------
	void GC_SuspendWelcome(GC_LobbyPhaseMenu menu)
	{
		if (!GC_OwnsWelcome(menu))
			return;

		GC_ReleaseWelcomeFocus();
		m_wGC_Welcome.SetVisible(false);
		m_GC_WelcomeMenu = null;
	}

	//------------------------------------------------------------------------------------------------
	bool GC_ShowRosterTips()
	{
		return m_bGC_TutorialStarted && !m_bGC_RosterDismissed;
	}

	//------------------------------------------------------------------------------------------------
	bool GC_ChoseFaction()
	{
		return m_bGC_ChoseFaction;
	}

	//------------------------------------------------------------------------------------------------
	//! One connection owns the welcome. Changing the active menu cannot restart or dismiss it.
	bool GC_WelcomeCurrent()
	{
		return m_wGC_Welcome && m_GC_WelcomeMenu && !m_bGC_TutorialStarted && GetGame().GetPlayerController() == this && GC_LobbyGameMode.GetGameMode();
	}

	//------------------------------------------------------------------------------------------------
	protected void GC_BindWelcome()
	{
		m_GC_Continue = SCR_ButtonTextComponent.GetButtonText("WelcomeStart", m_wGC_Welcome);
		m_GC_Skip = SCR_ButtonTextComponent.GetButtonText("WelcomeSkip", m_wGC_Welcome);
		m_GC_Discord = SCR_ButtonTextComponent.GetButtonText("WelcomeDiscord", m_wGC_Welcome);
		m_GC_WelcomeChat = SCR_ButtonTextComponent.GetButtonText("WelcomeChat", m_wGC_Welcome);
		m_GC_WelcomeChat.m_OnClicked.Insert(GC_LobbyPhaseMenu.RequestTutorialChat);
		m_GC_Continue.SetText("#GC-Welcome_Start");
		m_GC_Continue.m_OnClicked.Insert(GC_ContinueWelcome);
		m_GC_Continue.m_OnFocus.Insert(GC_ShowStartShortcut);
		m_GC_Continue.m_OnFocusLost.Insert(GC_HideStartShortcut);
		m_GC_Skip.m_OnClicked.Insert(GC_SkipWelcome);
		TextWidget.Cast(m_wGC_Welcome.FindAnyWidget("DiscordAddress")).SetText(GC_DISCORD_HOST);
		m_GC_Discord.m_OnClicked.Insert(GC_OpenWelcomeDiscord);
		m_GC_Continue.GetRootWidget().SetNavigation(WidgetNavigationDirection.UP, WidgetNavigationRuleType.EXPLICIT, "WelcomeChat");
		m_GC_Discord.GetRootWidget().SetNavigation(WidgetNavigationDirection.UP, WidgetNavigationRuleType.EXPLICIT, "WelcomeChat");
		m_GC_WelcomeChat.GetRootWidget().SetNavigation(WidgetNavigationDirection.DOWN, WidgetNavigationRuleType.EXPLICIT, "WelcomeStart");
		// Skip sits outside the card, beyond the usual directional search cone.
		m_GC_Continue.GetRootWidget().SetNavigation(WidgetNavigationDirection.DOWN, WidgetNavigationRuleType.EXPLICIT, "WelcomeSkip");
		m_GC_Discord.GetRootWidget().SetNavigation(WidgetNavigationDirection.DOWN, WidgetNavigationRuleType.EXPLICIT, "WelcomeSkip");
		m_GC_Skip.GetRootWidget().SetNavigation(WidgetNavigationDirection.UP, WidgetNavigationRuleType.EXPLICIT, "WelcomeStart");
	}

	//------------------------------------------------------------------------------------------------
	protected void GC_ShowStartShortcut(Widget button)
	{
		button.FindAnyWidget("StartShortcut").SetVisible(true);
	}

	//------------------------------------------------------------------------------------------------
	protected void GC_HideStartShortcut(Widget button)
	{
		button.FindAnyWidget("StartShortcut").SetVisible(false);
	}

	//------------------------------------------------------------------------------------------------
	//! The welcome lives above the phase menus. Only its initial question is modal.
	protected void GC_FocusWelcome()
	{
		if (!GC_WelcomeCurrent())
			return;

		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (!workspace)
			return;

		if (m_bGC_WelcomeModal)
		{
			Widget focus = workspace.GetFocusedWidget();
			if (workspace.GetModal() == m_wGC_Welcome && (!focus || !SCR_WidgetTools.InHierarchy(focus, m_wGC_Welcome)))
				workspace.SetFocusedWidget(m_GC_Continue.GetRootWidget());
			return;
		}
		m_bGC_WelcomeModal = true;
		workspace.AddModal(m_wGC_Welcome, m_GC_Continue.GetRootWidget());
	}

	//------------------------------------------------------------------------------------------------
	void GC_ReleaseWelcomeFocus()
	{
		if (!m_bGC_WelcomeModal)
			return;

		m_bGC_WelcomeModal = false;
		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (workspace && m_wGC_Welcome)
			workspace.RemoveModal(m_wGC_Welcome);
	}

	//------------------------------------------------------------------------------------------------
	bool GC_DismissWelcome()
	{
		if (!m_wGC_Welcome || !m_GC_WelcomeMenu || GetGame().GetPlayerController() != this || !GC_LobbyGameMode.GetGameMode())
			return false;
		Widget modal = GetGame().GetWorkspace().GetModal();
		if (modal && modal != m_wGC_Welcome)
			return false;

		GC_DismissRosterTips();
		GC_CloseWelcome();
		m_OnGC_FirstVisit.Invoke();
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void GC_WelcomePhaseChanged(SCR_EGameModeState phase)
	{
		if (phase != SCR_EGameModeState.PREGAME || m_GC_WelcomeManager != GC_LobbyManager.GetManager()
			|| GetGame().GetPlayerController() != this)
			GC_CloseWelcome();
	}

	//------------------------------------------------------------------------------------------------
	protected void GC_ContinueWelcome(SCR_ButtonBaseComponent button)
	{
		if (!GC_WelcomeCurrent())
			return;
		GC_ReleaseWelcomeFocus();
		m_bGC_TutorialStarted = true;
		m_GC_WelcomeManager = GC_LobbyManager.GetManager();
		if (m_GC_WelcomeManager && m_GC_WelcomeManager.GetLobbyPhase() == SCR_EGameModeState.PREGAME)
		{
			m_GC_WelcomeManager.m_OnLobbyPhaseChanged.Insert(GC_WelcomePhaseChanged);
			m_wGC_Welcome.FindAnyWidget("GuideWelcome").SetVisible(false);
			m_wGC_Welcome.FindAnyWidget("WelcomeShade").SetVisible(false);
			Widget waiting = m_wGC_Welcome.FindAnyWidget("WelcomeWaiting");
			Widget chat = m_GC_WelcomeChat.GetRootWidget();
			waiting.AddChild(chat);
			FrameSlot.SetOffsets(chat, -214, 8, 8, -56);
			chat.SetNavigation(WidgetNavigationDirection.DOWN, WidgetNavigationRuleType.EXPLICIT, "WelcomeSkip");
			m_GC_Skip.GetRootWidget().SetNavigation(WidgetNavigationDirection.UP, WidgetNavigationRuleType.EXPLICIT, "WelcomeChat");
			waiting.SetVisible(true);
			GetGame().GetWorkspace().SetFocusedWidget(chat);
		}
		else
			GC_CloseWelcome();
		m_OnGC_FirstVisit.Invoke();
	}

	//------------------------------------------------------------------------------------------------
	protected void GC_SkipWelcome(SCR_ButtonBaseComponent button)
	{
		GC_DismissWelcome();
	}

	//------------------------------------------------------------------------------------------------
	protected void GC_OpenWelcomeDiscord(SCR_ButtonBaseComponent button)
	{
		if (!GC_WelcomeCurrent())
			return;
		PlatformService platform = GetGame().GetPlatformService();
		if (platform)
			platform.OpenBrowser("https://" + GC_DISCORD_HOST + "/");
	}

	//------------------------------------------------------------------------------------------------
	void GC_CloseWelcome()
	{
		GetGame().GetCallqueue().Remove(GC_TryWelcome);
		GC_ReleaseWelcomeFocus();
		if (m_GC_WelcomeManager)
			m_GC_WelcomeManager.m_OnLobbyPhaseChanged.Remove(GC_WelcomePhaseChanged);
		m_GC_WelcomeManager = null;
		if (m_GC_Continue)
		{
			m_GC_Continue.m_OnFocus.Remove(GC_ShowStartShortcut);
			m_GC_Continue.m_OnFocusLost.Remove(GC_HideStartShortcut);
			m_GC_Continue.m_OnClicked.Remove(GC_ContinueWelcome);
		}
		if (m_GC_Skip)
			m_GC_Skip.m_OnClicked.Remove(GC_SkipWelcome);
		if (m_GC_Discord)
			m_GC_Discord.m_OnClicked.Remove(GC_OpenWelcomeDiscord);
		if (m_GC_WelcomeChat)
			m_GC_WelcomeChat.m_OnClicked.Remove(GC_LobbyPhaseMenu.RequestTutorialChat);
		if (m_wGC_Welcome)
			m_wGC_Welcome.RemoveFromHierarchy();
		m_wGC_Welcome = null;
		m_GC_WelcomeMenu = null;
		m_GC_Continue = null;
		m_GC_Skip = null;
		m_GC_Discord = null;
		m_GC_WelcomeChat = null;
		if (GetGame().GetPlayerController() != this || !GetGame().GetMenuManager())
			return;
		GC_LobbyPhaseMenu menu = GC_LobbyPhaseMenu.Cast(GetGame().GetMenuManager().GetTopMenu());
		if (menu)
			menu.QueueControllerFocus();
	}

	//------------------------------------------------------------------------------------------------
	void GC_NoticeFactionChoice()
	{
		m_bGC_ChoseFaction = true;
	}

	//------------------------------------------------------------------------------------------------
	void GC_DismissRosterTips()
	{
		m_bGC_RosterDismissed = true;
	}

}
