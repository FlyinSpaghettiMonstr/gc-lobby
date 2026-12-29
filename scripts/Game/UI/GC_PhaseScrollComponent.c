//! The stock scroller reads a shared right-stick action. Restrict it to the
//! document, card or report that owns focus when multiple panels share a menu.
class GC_PhaseScrollComponent : SCR_GamepadScrollComponent
{
	[Attribute("", UIWidgets.EditBox, "Ancestor whose controls scroll this panel")]
	protected string m_sFocusRegion;

	protected Widget m_wFocusRegion;

	//------------------------------------------------------------------------------------------------
	override void HandlerAttached(Widget w)
	{
		super.HandlerAttached(w);
		if (!m_sFocusRegion.IsEmpty())
		{
			m_wFocusRegion = w;
			while (m_wFocusRegion && m_wFocusRegion.GetName() != m_sFocusRegion)
				m_wFocusRegion = m_wFocusRegion.GetParent();
		}
		if (!m_wFocusRegion)
			SetEnabled(false);
	}

	//------------------------------------------------------------------------------------------------
	override void OnEachFrame()
	{
		if (!m_wScroll || !m_wFocusRegion || !m_wScroll.IsVisibleInHierarchy() || !m_wScroll.IsEnabledInHierarchy())
			return;
		if (GetVScrollInput() == 0 || GetGame().GetInputManager().GetLastUsedInputDevice() != EInputDeviceType.GAMEPAD)
			return;

		WorkspaceWidget workspace = GetGame().GetWorkspace();
		Widget modal = workspace.GetModal();
		if (modal && !SCR_WidgetTools.InHierarchy(m_wScroll, modal))
			return;
		Widget focus = workspace.GetFocusedWidget();
		if (focus && SCR_WidgetTools.InHierarchy(focus, m_wFocusRegion))
			super.OnEachFrame();
	}
}
