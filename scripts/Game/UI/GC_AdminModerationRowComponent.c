//! Preserve native left-click selection; right-click opens the shared context menu.
class GC_AdminModerationRowComponent : SCR_ScriptedWidgetComponent
{
	//------------------------------------------------------------------------------------------------
	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (button != 1)
			return false;
		return OpenContextMenu();
	}

	//------------------------------------------------------------------------------------------------
	bool OpenContextMenu()
	{
		return GC_ContextMenuComponent.Open(GetActionContext(), m_wRoot);
	}

	//------------------------------------------------------------------------------------------------
	GC_ContextMenuContext GetActionContext()
	{
		Widget parent = m_wRoot.GetParent();
		while (parent)
		{
			GC_AdminModerationComponent form = GC_AdminModerationComponent.Cast(parent.FindHandler(GC_AdminModerationComponent));
			if (form)
				return form.GetPlayerContext(SCR_ButtonBaseComponent.Cast(m_wRoot.FindHandler(SCR_ButtonBaseComponent)));
			parent = parent.GetParent();
		}
		return null;
	}
}
