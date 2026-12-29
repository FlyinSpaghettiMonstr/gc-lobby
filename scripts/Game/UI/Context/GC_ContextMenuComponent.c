enum GC_EContextPicker
{
	NONE,
	TEAM,
	COMMANDER
}

//! A row has one hover path, including its color, tooltip and preview.
class GC_LobbyRowButton : SCR_ButtonBaseComponent
{
	protected bool m_bRowHovered;

	//------------------------------------------------------------------------------------------------
	//! Rows with data-dependent colors still use Reforger's normal button hover.
	void SetRowColors(Widget background, Color normal, Color hovered)
	{
		if (!background)
			return;
		m_wBackground = background;
		m_bUseColorization = true;
		SetBackgroundColors(normal, hovered);
		if (m_bRowHovered)
			background.SetColor(hovered);
		else
			background.SetColor(normal);
	}

	//------------------------------------------------------------------------------------------------
	override bool OnMouseEnter(Widget w, int x, int y)
	{
		m_bRowHovered = true;
		return super.OnMouseEnter(w, x, y);
	}

	//------------------------------------------------------------------------------------------------
	override bool OnMouseLeave(Widget w, Widget enterW, int x, int y)
	{
		m_bRowHovered = false;
		return super.OnMouseLeave(w, enterW, x, y);
	}

	//------------------------------------------------------------------------------------------------
	override bool OnFocus(Widget w, int x, int y)
	{
		super.OnFocus(w, x, y);
		if (GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD)
			return OnMouseEnter(w, x, y);
		return false;
	}

	//------------------------------------------------------------------------------------------------
	override bool OnFocusLost(Widget w, int x, int y)
	{
		super.OnFocusLost(w, x, y);
		if (GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD || WidgetManager.GetWidgetUnderCursor() != w)
			return OnMouseLeave(w, null, x, y);
		return false;
	}
}

//! Mouse secondary click and the controller's MenuSelectHold share each row's target resolution.
class GC_ContextButtonComponent : GC_LobbyRowButton
{
	//! Focus can inspect the available actions without selecting a target or executing one.
	GC_ContextMenuContext GetActionContext()
	{
		return null;
	}

	//------------------------------------------------------------------------------------------------
	void OpenContextMenu()
	{
		GC_ContextMenuComponent.Open(GetActionContext(), m_wRoot);
	}

	//------------------------------------------------------------------------------------------------
	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (button == 1)
		{
			OpenContextMenu();
			return true;
		}

		return super.OnClick(w, x, y, button);
	}
}

//! Use each existing button's mouse colors and show the bound action for the focused row.
class GC_LobbyMenuFocus
{
	protected MenuBase m_Owner;
	protected RichTextWidget m_wLabel;
	protected Widget m_wLastTarget;
	protected Widget m_wFocus;
	protected SCR_ButtonBaseComponent m_Button;
	protected bool m_bToggled;
	protected GC_LobbyManager m_Manager;

	//------------------------------------------------------------------------------------------------
	void Start(MenuBase owner)
	{
		m_Owner = owner;
		m_wLabel = RichTextWidget.Cast(owner.GetRootWidget().FindAnyWidget("ContextShortcut"));
		m_Manager = GC_LobbyManager.GetManager();
		if (m_Manager && m_wLabel)
		{
			m_Manager.m_OnSlotLotteriesChanged.Insert(Invalidate);
			m_Manager.m_OnVoiceAssignmentChanged.Insert(OnPlayerChanged);
			m_Manager.m_OnPlayerRoleChanged.Insert(OnPlayerChanged);
		}
	}

	//------------------------------------------------------------------------------------------------
	void Stop()
	{
		UpdateButton(null);
		if (m_Manager)
		{
			m_Manager.m_OnSlotLotteriesChanged.Remove(Invalidate);
			m_Manager.m_OnVoiceAssignmentChanged.Remove(OnPlayerChanged);
			m_Manager.m_OnPlayerRoleChanged.Remove(OnPlayerChanged);
		}
		Invalidate();
		m_Owner = null;
		m_Manager = null;
		m_wLabel = null;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnPlayerChanged(int playerId)
	{
		if (playerId == SCR_PlayerController.GetLocalPlayerId())
			Invalidate();
	}

	//------------------------------------------------------------------------------------------------
	protected void Invalidate()
	{
		m_wLastTarget = null;
		if (m_wLabel)
			m_wLabel.SetVisible(false);
	}

	//------------------------------------------------------------------------------------------------
	//! Stock buttons normally draw a separate border on focus. Reuse their authored hover fill.
	protected void UpdateButton(Widget focus)
	{
		if (focus == m_wFocus && (!m_Button || m_bToggled == m_Button.IsToggled()))
			return;

		if (m_Button && m_Button.GetRootWidget())
			m_Button.ColorizeBackground(false);
		m_wFocus = focus;
		m_Button = null;
		if (!focus)
			return;

		SCR_ButtonBaseComponent button = SCR_ButtonBaseComponent.Cast(focus.FindHandler(SCR_ButtonBaseComponent));
		if (!button || !button.m_bUseColorization || !button.m_wBackground || GC_LobbyRowButton.Cast(button)
			|| GC_HeaderButtonComponent.Cast(button))
			return;

		m_Button = button;
		m_bToggled = button.IsToggled();
		if (button.m_wBorder && button.m_bShowBorderOnFocus && !button.m_bShowBorderOnHover)
		{
			AnimateWidget.StopAllAnimations(button.m_wBorder);
			button.ShowBorder(false, false);
		}
		AnimateWidget.StopAnimation(button.m_wBackground, WidgetAnimationColor);
		if (m_bToggled)
			button.m_wBackground.SetColor(button.m_BackgroundSelectedHovered);
		else
			button.m_wBackground.SetColor(button.m_BackgroundHovered);
	}

	//------------------------------------------------------------------------------------------------
	//! Some GC controls open a list or dialog directly under the workspace.
	protected bool OwnsControl(Widget control, Widget modal)
	{
		if (modal && !SCR_WidgetTools.InHierarchy(control, modal))
			return false;
		if (GetGame().GetMenuManager().GetOwnerMenu(control) == m_Owner)
			return true;
		if (modal && (GC_ContextMenuComponent.OwnsPopup(m_Owner, modal) || GC_AdminPlayerPicker.OwnsRoster(m_Owner, modal)
			|| GC_LobbyComboBox.OwnsList(m_Owner, modal)))
			return true;

		GC_LobbyPhaseMenu phase = GC_LobbyPhaseMenu.Cast(m_Owner);
		GC_LobbyPlayerController player = GC_LobbyPlayerController.Cast(GetGame().GetPlayerController());
		return phase && player && player.GC_OwnsWelcome(phase, control);
	}

	//------------------------------------------------------------------------------------------------
	void Update(bool available)
	{
		if (!m_Owner)
			return;
		WorkspaceWidget workspace = GetGame().GetWorkspace();
		InputManager input = GetGame().GetInputManager();
		Widget target;
		if (available && input.GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD && !GetGame().GetMenuManager().IsAnyDialogOpen())
			target = workspace.GetFocusedWidget();
		Widget modal = workspace.GetModal();
		if (target && (!target.IsVisibleInHierarchy() || !target.IsEnabledInHierarchy() || !OwnsControl(target, modal)))
			target = null;
		UpdateButton(target);
		if (!m_wLabel)
			return;
		if (modal || !input.IsActionActive(UIConstants.MENU_ACTION_SELECT_HOLD))
			target = null;
		if (!target)
		{
			if (m_wLastTarget || m_wLabel.IsVisible())
				Invalidate();
			return;
		}
		if (target == m_wLastTarget)
			return;

		m_wLastTarget = target;
		m_wLabel.SetVisible(false);
		GC_ContextMenuContext context;
		GC_ContextButtonComponent button = GC_ContextButtonComponent.Cast(target.FindHandler(GC_ContextButtonComponent));
		GC_SlotButtonComponent slot = GC_SlotButtonComponent.Cast(button);
		if (slot && slot.CanOpenLottery())
		{
			m_wLabel.SetText("#GC-Lottery_Options");
			m_wLabel.SetVisible(true);
			return;
		}
		if (button)
			context = button.GetActionContext();
		else
		{
			GC_AdminModerationRowComponent row = GC_AdminModerationRowComponent.Cast(target.FindHandler(GC_AdminModerationRowComponent));
			if (row)
				context = row.GetActionContext();
		}
		if (!context)
			return;

		array<ref GC_ContextMenuAction> actions = {};
		GC_ContextMenuActionRegistry.CollectVisible(context, actions, true);
		if (actions.IsEmpty())
			return;
		m_wLabel.SetText("#GC-Context_Actions");
		m_wLabel.SetVisible(true);
	}
}

class GC_ContextMenuActionButtonComponent : SCR_ButtonBaseComponent
{
	// Radio choices are built per popup; keep their action alive until detach.
	protected ref GC_ContextMenuAction m_Action;
	protected ref GC_ContextMenuContext m_Context;

	void Bind(GC_ContextMenuAction action, GC_ContextMenuContext context)
	{
		m_Action = action;
		m_Context = context;

		TextWidget label = TextWidget.Cast(m_wRoot.FindAnyWidget("ContextActionLabel"));
		if (label && m_Action)
			label.SetText(m_Action.GetLabel(m_Context));

		ImageWidget icon = ImageWidget.Cast(m_wRoot.FindAnyWidget("ContextActionIcon"));
		if (icon && m_Action)
		{
			ResourceName iconResource = m_Action.GetIcon(m_Context);
			string iconQuad = m_Action.GetIconQuad(m_Context);
			icon.SetVisible(iconResource != string.Empty);
			if (iconResource != string.Empty)
			{
				if (iconQuad.IsEmpty())
					icon.LoadImageTexture(0, iconResource);
				else
					icon.LoadImageFromSet(0, iconResource, iconQuad);
			}
		}

		GC_SlotTeamAction team = GC_SlotTeamAction.Cast(action);
		if (team && icon)
			team.TintChoice(icon);

		SetEnabled(m_Action && m_Action.CanExecute(m_Context));
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (button != 0 || !m_Action)
			return true;
		// The target can change between opening the list and confirming an action.
		if (!m_Action.CanExecute(m_Context))
		{
			GC_ContextMenuComponent.Close();
			return true;
		}

		GC_SlotTeamAction team = GC_SlotTeamAction.Cast(m_Action);
		if (team && team.OpensPicker())
			return GC_ContextMenuComponent.Open(m_Context, m_wRoot, GC_EContextPicker.TEAM);

		GC_AdminCommanderAction commander = GC_AdminCommanderAction.Cast(m_Action);
		if (commander && commander.OpensPicker(m_Context))
			return GC_ContextMenuComponent.Open(m_Context, m_wRoot, GC_EContextPicker.COMMANDER);

		// Release the modal before an action opens a dialog or another menu.
		ref GC_ContextMenuAction action = m_Action;
		ref GC_ContextMenuContext context = m_Context;
		GC_ContextMenuComponent.Close();
		action.Execute(context);
		return true;
	}

	override void HandlerDeattached(Widget w)
	{
		m_Action = null;
		m_Context = null;
		super.HandlerDeattached(w);
	}
}

//! Single popup presenter shared by lobby, briefing, and spectator surfaces.
class GC_ContextMenuComponent : SCR_ScriptedWidgetComponent
{
	protected static const ResourceName MENU_LAYOUT = "{6A57000000000001}UI/layouts/Context/Lobby_Context_Menu.layout";
	protected static const ResourceName ACTION_LAYOUT = "{6A57000000000002}UI/layouts/Context/Lobby_Context_Action.layout";
	protected static const ResourceName GROUP_HEADER_LAYOUT = "{6A57000000000003}UI/layouts/Context/Lobby_Context_GroupHeader.layout";
	protected static const float MENU_WIDTH = 280.0;
	protected static const float HEADER_HEIGHT = 34.0;
	protected static const float GROUP_HEADER_HEIGHT = 22.0;
	protected static const float ACTION_HEIGHT = 36.0;
	protected static const float MENU_PADDING = 8.0;

	protected static Widget s_wActiveMenu;

	protected VerticalLayoutWidget m_wActions;
	protected TextWidget m_wHeader;
	protected ref GC_ContextMenuContext m_Context;
	protected GC_LobbyManager m_LobbyManager;
	protected InputManager m_InputManager;
	protected float m_fMenuHeight;
	protected float m_fMenuWidth = MENU_WIDTH;
	protected bool m_bPicker;
	protected MenuBase m_OwnerMenu;
	protected Widget m_wReturnFocus;
	protected Widget m_wFirstAction;

	override void HandlerAttached(Widget w)
	{
		super.HandlerAttached(w);
		m_wActions = VerticalLayoutWidget.Cast(w.FindAnyWidget("ContextActions"));
		m_wHeader = TextWidget.Cast(w.FindAnyWidget("ContextHeaderText"));
		m_OwnerMenu = GetGame().GetMenuManager().GetTopMenu();
		m_LobbyManager = GC_LobbyManager.GetManager();
		if (m_LobbyManager)
		{
			m_LobbyManager.m_OnPlayerRoleChanged.Insert(OnPlayerRoleChanged);
			m_LobbyManager.m_OnFactionRulesChanged.Insert(OnFactionRulesChanged);
			m_LobbyManager.m_OnSlotLotteriesChanged.Insert(OnLotteriesChanged);
		}

		m_InputManager = GetGame().GetInputManager();
		InputManager inputManager = m_InputManager;
		if (inputManager)
		{
			inputManager.AddActionListener("MouseLeft", EActionTrigger.UP, RequestClose);
			inputManager.AddActionListener("MouseRight", EActionTrigger.DOWN, RequestClose);
			inputManager.AddActionListener("MenuBack", EActionTrigger.DOWN, RequestClose);
			inputManager.AddActionListener("MenuOpen", EActionTrigger.DOWN, RequestClose);
		#ifdef WORKBENCH
			inputManager.AddActionListener("MenuBackWB", EActionTrigger.DOWN, RequestClose);
			inputManager.AddActionListener("MenuOpenWB", EActionTrigger.DOWN, RequestClose);
		#endif
		}
	}

	override void HandlerDeattached(Widget w)
	{
		// The game can already be tearing down when an open popup is destroyed.
		if (GetGame())
			GetGame().GetCallqueue().Remove(CloseRequestedMenu);
		InputManager inputManager = m_InputManager;
		if (inputManager)
		{
			inputManager.RemoveActionListener("MouseLeft", EActionTrigger.UP, RequestClose);
			inputManager.RemoveActionListener("MouseRight", EActionTrigger.DOWN, RequestClose);
			inputManager.RemoveActionListener("MenuBack", EActionTrigger.DOWN, RequestClose);
			inputManager.RemoveActionListener("MenuOpen", EActionTrigger.DOWN, RequestClose);
		#ifdef WORKBENCH
			inputManager.RemoveActionListener("MenuBackWB", EActionTrigger.DOWN, RequestClose);
			inputManager.RemoveActionListener("MenuOpenWB", EActionTrigger.DOWN, RequestClose);
		#endif
		}

		if (s_wActiveMenu == m_wRoot)
			s_wActiveMenu = null;
		if (m_LobbyManager)
		{
			m_LobbyManager.m_OnPlayerRoleChanged.Remove(OnPlayerRoleChanged);
			m_LobbyManager.m_OnFactionRulesChanged.Remove(OnFactionRulesChanged);
			m_LobbyManager.m_OnSlotLotteriesChanged.Remove(OnLotteriesChanged);
		}

		m_Context = null;
		m_LobbyManager = null;
		m_InputManager = null;
		m_wHeader = null;
		m_wActions = null;
		super.HandlerDeattached(w);
	}

	//------------------------------------------------------------------------------------------------
	static bool IsOpen()
	{
		return s_wActiveMenu != null;
	}

	//------------------------------------------------------------------------------------------------
	static void OpenFocused()
	{
		if (IsOpen() || GetGame().GetInputManager().GetLastUsedInputDevice() != EInputDeviceType.GAMEPAD)
			return;

		MenuManager menus = GetGame().GetMenuManager();
		WorkspaceWidget workspace = GetGame().GetWorkspace();
		Widget focused = workspace.GetFocusedWidget();
		if (!focused || !focused.IsVisibleInHierarchy() || !focused.IsEnabledInHierarchy()
			|| menus.IsAnyDialogOpen() || workspace.GetModal())
			return;

		MenuBase owner = menus.GetOwnerMenu(focused);
		if (!owner || owner != menus.GetTopMenu() || !owner.IsFocused())
			return;

		GC_ContextButtonComponent button = GC_ContextButtonComponent.Cast(focused.FindHandler(GC_ContextButtonComponent));
		if (button)
		{
			button.OpenContextMenu();
			return;
		}

		// Moderation keeps the shared table button and its separate context handler.
		GC_AdminModerationRowComponent moderation = GC_AdminModerationRowComponent.Cast(focused.FindHandler(GC_AdminModerationRowComponent));
		if (moderation)
			moderation.OpenContextMenu();
	}

	//------------------------------------------------------------------------------------------------
	static bool Open(GC_ContextMenuContext context, Widget sourceWidget, GC_EContextPicker picker = GC_EContextPicker.NONE)
	{
		if (!context || !sourceWidget)
			return false;
		if (!GC_LobbyManager.GetManager() && (context.GetTargetType() != GC_EContextTargetType.MODERATION_PLAYER
			|| !GC_AdminSession.HasAccess(GetGame().GetPlayerController())))
			return false;

		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (!workspace)
			return false;

		// Submenus keep their position. Anchor a controller popup to its row,
		// even if the dormant mouse cursor is on the other side of the screen.
		float anchorX;
		float anchorY;
		Widget returnFocus;
		Widget screenRoot = sourceWidget;
		while (screenRoot.GetParent() && screenRoot != s_wActiveMenu)
			screenRoot = screenRoot.GetParent();

		if (screenRoot == s_wActiveMenu)
		{
			anchorX = FrameSlot.GetPosX(s_wActiveMenu);
			anchorY = FrameSlot.GetPosY(s_wActiveMenu);
			screenRoot = s_wActiveMenu.GetParent();
			GC_ContextMenuComponent previous = GC_ContextMenuComponent.Cast(s_wActiveMenu.FindHandler(GC_ContextMenuComponent));
			if (previous)
				returnFocus = previous.m_wReturnFocus;
		}
		else if (GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD)
		{
			returnFocus = workspace.GetFocusedWidget();
			float width, height;
			sourceWidget.GetScreenPos(anchorX, anchorY);
			sourceWidget.GetScreenSize(width, height);
			anchorX = workspace.DPIUnscale(anchorX + width * 0.5);
			anchorY = workspace.DPIUnscale(anchorY + height * 0.5);
		}
		else
		{
			int mouseX;
			int mouseY;
			WidgetManager.GetMousePos(mouseX, mouseY);
			anchorX = workspace.DPIUnscale(mouseX);
			anchorY = workspace.DPIUnscale(mouseY);
		}

		Close();
		s_wActiveMenu = workspace.CreateWidgets(MENU_LAYOUT, screenRoot);
		if (!s_wActiveMenu)
			return false;

		GC_ContextMenuComponent component = GC_ContextMenuComponent.Cast(s_wActiveMenu.FindHandler(GC_ContextMenuComponent));
		if (!component || !component.Build(context, picker))
		{
			Close();
			return false;
		}

		FrameSlot.SetPos(s_wActiveMenu, anchorX, anchorY);
		component.MoveInsideScreen();
		if (returnFocus)
		{
			component.m_wReturnFocus = returnFocus;
			workspace.AddModal(s_wActiveMenu, component.m_wFirstAction);
		}
		return true;
	}

	static bool OwnsPopup(MenuBase owner, Widget modal)
	{
		if (!owner || !s_wActiveMenu || modal != s_wActiveMenu)
			return false;
		GC_ContextMenuComponent popup = GC_ContextMenuComponent.Cast(modal.FindHandler(GC_ContextMenuComponent));
		return popup && popup.m_OwnerMenu == owner;
	}

	//! The workspace popup can outlive the menu that opened it.
	static void CloseFor(MenuBase owner, bool restoreFocus = false)
	{
		if (!s_wActiveMenu || !owner)
			return;
		GC_ContextMenuComponent popup = GC_ContextMenuComponent.Cast(s_wActiveMenu.FindHandler(GC_ContextMenuComponent));
		if (!popup || popup.m_OwnerMenu != owner)
			return;
		if (!restoreFocus)
			popup.m_wReturnFocus = null;
		Close();
	}

	//------------------------------------------------------------------------------------------------
	static void Close()
	{
		if (!s_wActiveMenu)
			return;

		Widget menu = s_wActiveMenu;
		s_wActiveMenu = null;
		GC_ContextMenuComponent component = GC_ContextMenuComponent.Cast(menu.FindHandler(GC_ContextMenuComponent));
		Widget target;
		if (component)
			target = component.m_wReturnFocus;
		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (workspace.GetModal() == menu)
			workspace.RemoveModal(menu);
		menu.RemoveFromHierarchy();
		if (target && target.IsVisibleInHierarchy() && target.IsEnabledInHierarchy())
		{
			MenuBase owner = GetGame().GetMenuManager().GetOwnerMenu(target);
			if (owner && owner.IsFocused() && !GetGame().GetMenuManager().IsAnyDialogOpen())
				workspace.SetFocusedWidget(target);
		}
	}

	protected bool Build(GC_ContextMenuContext context, GC_EContextPicker picker)
	{
		if (!context || !m_wActions || !m_wHeader)
			return false;

		m_Context = context;
		m_bPicker = picker != GC_EContextPicker.NONE;
		if (picker == GC_EContextPicker.COMMANDER)
			m_wHeader.SetTextFormat("MAKE CO  /  %1", context.GetTargetLabel());
		else if (picker == GC_EContextPicker.TEAM)
			m_wHeader.SetTextFormat("TEAM COLOR  /  %1", context.GetTargetLabel());
		else
		{
			m_wHeader.SetTextFormat("%1  /  %2", context.GetTargetTypeName(), context.GetTargetLabel());
			GC_PlayerNamePresentation.Apply(m_wHeader, context.GetLabelPlayerId());
		}

		array<ref GC_ContextMenuAction> actions = {};
		if (picker == GC_EContextPicker.COMMANDER)
			GC_AdminCommanderAction.CollectChoices(actions);
		else if (picker == GC_EContextPicker.TEAM)
			GC_SlotTeamAction.CollectChoices(actions);
		else
			GC_ContextMenuActionRegistry.CollectVisible(context, actions);

		// Keep long pickers inside short windowed clients.
		if (m_bPicker && actions.Count() > 10)
		{
			Widget second = m_wRoot.FindAnyWidget("ContextMoreColors");
			if (!second)
				return false;

			second.SetVisible(true);
			int rows = (actions.Count() + 1) / 2;
			foreach (int index, GC_ContextMenuAction choice : actions)
			{
				Widget column = m_wActions;
				if (index >= rows)
					column = second;
				if (!AddAction(choice, context, column))
					return false;
			}

			m_fMenuWidth = 2 * MENU_WIDTH - MENU_PADDING;
			m_fMenuHeight = HEADER_HEIGHT + rows * ACTION_HEIGHT + MENU_PADDING;
			return true;
		}

		array<string> groupLabels = {};
		int renderedActionCount;
		int renderedGroupCount;

		foreach (GC_ContextMenuAction action : actions)
		{
			string groupLabel = action.GetGroupLabel(context);
			if (!groupLabel.IsEmpty())
			{
				if (!groupLabels.Contains(groupLabel))
					groupLabels.Insert(groupLabel);
				continue;
			}

			if (AddAction(action, context, m_wActions))
				renderedActionCount++;
		}

		foreach (string groupLabel : groupLabels)
		{
			if (AddGroupHeader(groupLabel))
				renderedGroupCount++;

			foreach (GC_ContextMenuAction action : actions)
			{
				if (action.GetGroupLabel(context) == groupLabel && AddAction(action, context, m_wActions))
					renderedActionCount++;
			}
		}

		if (renderedActionCount == 0)
			return false;

		m_fMenuHeight = HEADER_HEIGHT + renderedGroupCount * GROUP_HEADER_HEIGHT + renderedActionCount * ACTION_HEIGHT + MENU_PADDING;
		return true;
	}

	protected bool AddGroupHeader(string label)
	{
		Widget headerWidget = GetGame().GetWorkspace().CreateWidgets(GROUP_HEADER_LAYOUT, m_wActions);
		if (!headerWidget)
			return false;

		TextWidget headerLabel = TextWidget.Cast(headerWidget.FindAnyWidget("ContextGroupHeaderLabel"));
		if (headerLabel)
			headerLabel.SetText(label);

		return true;
	}

	protected bool AddAction(GC_ContextMenuAction action, GC_ContextMenuContext context, Widget column)
	{
		Widget actionWidget = GetGame().GetWorkspace().CreateWidgets(ACTION_LAYOUT, column);
		if (!actionWidget)
			return false;

		GC_ContextMenuActionButtonComponent button = GC_ContextMenuActionButtonComponent.Cast(actionWidget.FindHandler(GC_ContextMenuActionButtonComponent));
		if (!button)
			return false;

		button.Bind(action, context);
		// A lottery slot offers entry or withdrawal first, even for a squad leader with team actions.
		if (actionWidget.IsEnabled() && (!m_wFirstAction || (context.GetLotteryId() > 0 && GC_SlotLotteryAction.Cast(action))))
			m_wFirstAction = actionWidget;
		return true;
	}

	protected void MoveInsideScreen()
	{
		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (!workspace)
			return;

		float screenWidth = workspace.DPIUnscale(workspace.GetWidth());
		float screenHeight = workspace.DPIUnscale(workspace.GetHeight());
		float x = Math.Clamp(FrameSlot.GetPosX(m_wRoot), 0.0, Math.Max(0.0, screenWidth - m_fMenuWidth));
		float y = Math.Clamp(FrameSlot.GetPosY(m_wRoot), 0.0, Math.Max(0.0, screenHeight - m_fMenuHeight));
		FrameSlot.SetPos(m_wRoot, x, y);
	}

	protected void OnPlayerRoleChanged(int playerId)
	{
		if (!m_Context)
			return;

		PlayerController playerController = GetGame().GetPlayerController();
		if (playerController && playerController.GetPlayerId() == playerId)
		{
			Close();
			return;
		}

		if (!m_bPicker && m_Context.GetLabelPlayerId() == playerId)
			GC_PlayerNamePresentation.Apply(m_wHeader, playerId);
	}

	//------------------------------------------------------------------------------------------------
	protected void OnLotteriesChanged()
	{
		if (!m_Context || !m_Context.GetSlot() || m_Context.GetTargetType() != GC_EContextTargetType.SLOT)
			return;

		// Keep focus stable when another player enters or a different draw changes.
		GC_SlotLottery draw = m_LobbyManager.GetLotteryForSlot(m_Context.GetSlot().GetID());
		int currentId;
		if (draw)
			currentId = draw.m_iId;
		if (currentId != m_Context.GetLotteryId())
			RequestClose();
	}

	//------------------------------------------------------------------------------------------------
	protected void OnFactionRulesChanged(int revision)
	{
		RequestClose();
	}

	protected void RequestClose()
	{
		GetGame().GetCallqueue().Call(CloseRequestedMenu);
	}

	protected void CloseRequestedMenu()
	{
		if (s_wActiveMenu == m_wRoot)
			Close();
	}
}
