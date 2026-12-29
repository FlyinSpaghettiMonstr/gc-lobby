//! Reforger parents the open list to the workspace, outside the menu's widget tree.
class GC_LobbyComboBox : SCR_ComboBoxComponent
{
	protected static GC_LobbyComboBox s_OpenCombo;

	override void OpenList()
	{
		super.OpenList();
		if (m_bOpened && m_wElementsRoot)
			s_OpenCombo = this;
	}

	override void CloseList()
	{
		if (s_OpenCombo == this)
			s_OpenCombo = null;
		super.CloseList();
	}

	static bool OwnsList(MenuBase owner, Widget modal)
	{
		return s_OpenCombo && s_OpenCombo.m_wElementsRoot == modal && s_OpenCombo.m_wRoot
			&& GetGame().GetMenuManager().GetOwnerMenu(s_OpenCombo.m_wRoot) == owner;
	}
}

//! Editable filter using the game's combo list, row buttons and edit field.
class GC_AdminSearchFilter : GC_LobbyComboBox
{
	ref ScriptInvoker m_OnFilterChanged = new ScriptInvoker();
	protected EditBoxWidget m_Input;
	protected SCR_ButtonTextComponent m_Field;
	protected SCR_EventHandlerComponent m_InputEvents;
	protected ref array<string> m_aValues = {};
	protected ref array<string> m_aSearchTerms = {};
	protected string m_sValue;
	protected bool m_bChosen;
	protected bool m_bBuildingList;
	protected bool m_bSettingText;

	//------------------------------------------------------------------------------------------------
	override void HandlerAttached(Widget w)
	{
		super.HandlerAttached(w);
		m_Input = EditBoxWidget.Cast(w.FindAnyWidget("FilterInput"));
		m_InputEvents = SCR_EventHandlerComponent.Cast(m_Input.FindHandler(SCR_EventHandlerComponent));
		m_InputEvents.GetOnChange().Insert(OnInput);
		m_InputEvents.GetOnClick().Insert(OpenList);
		m_InputEvents.GetOnFocus().Insert(OnInputFocus);
		m_OnChanged.Insert(OnChoice);
		m_Field = SCR_ButtonTextComponent.GetButtonText("FilterField", w);
		m_Field.GetRootWidget().FindAnyWidget("Text").SetVisible(false);
		m_Field.m_OnClicked.Insert(OnField);
	}

	//------------------------------------------------------------------------------------------------
	void SetChoices(array<string> labels, array<string> values, array<string> searchTerms)
	{
		// ClearAll and every AddItem otherwise rebuild and re-add the open modal.
		m_bBuildingList = true;
		int focusedIndex = -1;
		string focusedValue;
		if (m_bOpened)
		{
			focusedIndex = m_aElementWidgets.Find(m_Workspace.GetFocusedWidget());
			if (focusedIndex >= 0 && focusedIndex < m_aValues.Count())
				focusedValue = m_aValues[focusedIndex];
			if (m_wElementsRoot && m_Workspace.GetModal() == m_wElementsRoot)
				m_Workspace.RemoveModal(m_wElementsRoot);
		}
		ClearAll();
		m_aValues.Copy(values);
		m_aSearchTerms.Copy(searchTerms);
		foreach (string label : labels)
			AddItem(label);
		if (m_bChosen)
		{
			m_iSelectedItem = m_aValues.Find(m_sValue);
			if (m_iSelectedItem > 0)
				SetInputText(m_aElementNames[m_iSelectedItem]);
			else if (m_iSelectedItem < 0)
			{
				m_bChosen = false;
				m_sValue = "";
				SetInputText("");
			}
		}
		m_bBuildingList = false;
		if (m_bOpened)
		{
			CreateEntries();
			FocusOpenList(focusedIndex, focusedValue);
		}
	}

	//------------------------------------------------------------------------------------------------
	void SetContextChoice(string value, string label)
	{
		m_bChosen = !value.IsEmpty();
		m_sValue = value;
		m_iSelectedItem = m_aValues.Find(value);
		SetInputText(label);
	}

	//------------------------------------------------------------------------------------------------
	string GetFilterValue()
	{
		if (m_bChosen)
			return m_sValue;
		string query = m_Input.GetText();
		query.TrimInPlace();
		string all = m_aElementNames[0];
		all.ToLower();
		string normalized = query;
		normalized.ToLower();
		if (normalized == all)
			return "";
		return query;
	}

	//------------------------------------------------------------------------------------------------
	bool HasChoice()
	{
		return m_bChosen;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnField(SCR_ButtonBaseComponent button)
	{
		if (m_bOpened)
			CloseList();
		else
			OpenList();
	}

	//------------------------------------------------------------------------------------------------
	protected void OnInputFocus()
	{
		if (!m_InputManager.IsUsingMouseAndKeyboard())
		{
			m_Workspace.SetFocusedWidget(m_Field.GetRootWidget());
			return;
		}
		// Native combo creation temporarily moves focus; finish this event before opening.
		GetGame().GetCallqueue().CallLater(OpenFocusedList, 0);
	}

	//------------------------------------------------------------------------------------------------
	protected void OpenFocusedList()
	{
		if (m_InputManager.IsUsingMouseAndKeyboard() && m_Workspace.GetFocusedWidget() == m_Input)
			OpenList();
	}

	//------------------------------------------------------------------------------------------------
	override void OpenList()
	{
		if (m_bOpened)
			return;
		super.OpenList();
		if (!m_bOpened)
			return;
		FocusOpenList();
		GetGame().GetCallqueue().CallLater(CheckFocus, 100, true);
	}

	//------------------------------------------------------------------------------------------------
	protected void FocusOpenList(int focusedIndex = -1, string focusedValue = "")
	{
		ApplySearch();
		if (!m_InputManager.IsUsingMouseAndKeyboard())
		{
			// Stock combo focus is the selected or first item. Only move it when
			// a live refresh preserved a different item the player was browsing.
			if (focusedIndex >= 0)
			{
				int index = m_aValues.Find(focusedValue);
				if (index >= 0 && index < m_aElementWidgets.Count() && m_aElementWidgets[index].IsVisible())
					m_Workspace.SetFocusedWidget(m_aElementWidgets[index]);
			}
			return;
		}
		m_Workspace.SetFocusedWidget(m_Input);
		m_Input.ActivateWriteMode();
	}

	//------------------------------------------------------------------------------------------------
	override void CreateEntries()
	{
		if (m_bBuildingList)
			return;
		m_bBuildingList = true;
		super.CreateEntries();
		// Mouse users can type in the field above the list. Gamepad navigation
		// stays in the stock modal until the player chooses an item or goes Back.
		if (m_wElementsRoot && m_InputManager.IsUsingMouseAndKeyboard())
			m_Workspace.RemoveModal(m_wElementsRoot);
		m_bBuildingList = false;
	}

	//------------------------------------------------------------------------------------------------
	override void CloseList()
	{
		// Native modal focus callbacks can fire while entries are being rebuilt.
		if (m_bBuildingList)
			return;
		GetGame().GetCallqueue().Remove(OpenFocusedList);
		GetGame().GetCallqueue().Remove(CheckFocus);
		Widget focused = m_Workspace.GetFocusedWidget();
		Widget ancestor = focused;
		bool inside;
		while (ancestor)
		{
			if (ancestor == m_wRoot || ancestor == m_wElementsRoot)
				inside = true;
			ancestor = ancestor.GetParent();
		}
		super.CloseList();
		if (!inside && focused)
			m_Workspace.SetFocusedWidget(focused);
		else if (inside && m_Field && !m_InputManager.IsUsingMouseAndKeyboard() && m_wRoot.IsVisibleInHierarchy()
			&& m_wRoot.IsEnabledInHierarchy() && SCR_MenuHelper.IsInTopMenu(m_wRoot))
			m_Workspace.SetFocusedWidget(m_Field.GetRootWidget());
	}

	//------------------------------------------------------------------------------------------------
	protected void CheckFocus()
	{
		Widget focused = m_Workspace.GetFocusedWidget();
		while (focused)
		{
			if (focused == m_wRoot || focused == m_wElementsRoot)
				return;
			focused = focused.GetParent();
		}
		CloseList();
	}

	//------------------------------------------------------------------------------------------------
	protected void OnInput(Widget widget)
	{
		if (m_bSettingText)
			return;
		m_bChosen = false;
		m_sValue = "";
		m_iSelectedItem = -1;
		OpenList();
		ApplySearch();
		m_OnFilterChanged.Invoke();
	}

	//------------------------------------------------------------------------------------------------
	protected void ApplySearch()
	{
		string query;
		if (!m_bChosen)
			query = m_Input.GetText();
		query.TrimInPlace();
		query.ToLower();
		foreach (int index, Widget row : m_aElementWidgets)
		{
			string terms = m_aElementNames[index] + " " + m_aSearchTerms[index];
			terms.ToLower();
			row.SetVisible(index == 0 || query.IsEmpty() || terms.Contains(query));
		}
		if (m_wScrollLayout)
			m_wScrollLayout.SetSliderPos(0, 0);
	}

	//------------------------------------------------------------------------------------------------
	protected void OnChoice(SCR_SelectionWidgetComponent combo, int index)
	{
		if (index < 0 || index >= m_aValues.Count())
			return;
		m_bChosen = true;
		m_sValue = m_aValues[index];
		string label = m_aElementNames[index];
		if (index == 0)
			label = "";
		SetInputText(label);
		m_OnFilterChanged.Invoke();
	}

	//------------------------------------------------------------------------------------------------
	protected void SetInputText(string text)
	{
		m_bSettingText = true;
		m_Input.SetText(text);
		m_bSettingText = false;
	}

	//------------------------------------------------------------------------------------------------
	override void HandlerDeattached(Widget w)
	{
		GetGame().GetCallqueue().Remove(OpenFocusedList);
		GetGame().GetCallqueue().Remove(CheckFocus);
		if (m_InputEvents)
		{
			m_InputEvents.GetOnChange().Remove(OnInput);
			m_InputEvents.GetOnClick().Remove(OpenList);
			m_InputEvents.GetOnFocus().Remove(OnInputFocus);
		}
		m_OnChanged.Remove(OnChoice);
		if (m_Field)
			m_Field.m_OnClicked.Remove(OnField);
		m_Field = null;
		super.HandlerDeattached(w);
	}
}
