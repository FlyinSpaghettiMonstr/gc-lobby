//! One silhouette per vehicle variant. Defer the 3D preview until hover or focus.
class GC_GroupVehicleComponent : SCR_ScriptedWidgetComponent
{
	protected static const ResourceName LAYOUT = "{F14FAB11B91F9489}UI/layouts/Groups/Lobby_GroupVehicle.layout";
	protected GC_Lobby_SlottingMenu m_Menu;
	protected ResourceName m_sPrefab;
	protected string m_sName;
	protected ImageWidget m_wIcon;
	protected Widget m_wHighlight;

	//------------------------------------------------------------------------------------------------
	static void Populate(Widget strip, SCR_AIGroup group, GC_Lobby_SlottingMenu menu)
	{
		if (!strip)
			return;

		Widget list = strip.FindAnyWidget("SquadVehicles");
		if (!list)
			return;

		while (list.GetChildren())
			list.GetChildren().RemoveFromHierarchy();
		strip.SetVisible(false);
		if (!group || !menu)
			return;

		map<ResourceName, int> counts = new map<ResourceName, int>();
		foreach (ResourceName prefab : group.GC_GetVehiclePreviews())
		{
			if (!prefab.IsEmpty())
				counts.Set(prefab, counts.Get(prefab) + 1);
		}

		foreach (ResourceName prefab, int count : counts)
		{
			Resource resource = Resource.Load(prefab);
			if (!resource || !resource.IsValid())
				continue;

			IEntitySource source = SCR_BaseContainerTools.FindEntitySource(resource);
			if (!source)
				continue;

			typename vehicleType = source.GetClassName().ToType();
			if (!vehicleType || !vehicleType.IsInherited(Vehicle))
				continue;

			Widget button = GetGame().GetWorkspace().CreateWidgets(LAYOUT, list);
			if (!button)
				continue;

			GC_GroupVehicleComponent vehicle = GC_GroupVehicleComponent.Cast(button.FindHandler(GC_GroupVehicleComponent));
			if (vehicle)
				vehicle.Bind(menu, prefab, resource, count);
		}
		strip.SetVisible(list.GetChildren() != null);
	}

	//------------------------------------------------------------------------------------------------
	protected void Bind(GC_Lobby_SlottingMenu menu, ResourceName prefab, Resource resource, int count)
	{
		m_Menu = menu;
		m_sPrefab = prefab;
		m_wIcon = ImageWidget.Cast(m_wRoot.FindAnyWidget("VehicleIcon"));
		m_wHighlight = m_wRoot.FindAnyWidget("VehicleHighlight");

		IEntityComponentSource editable = SCR_EditableEntityComponentClass.GetEditableEntitySource(resource);
		SCR_UIInfo info;
		if (editable)
			info = SCR_UIInfo.GetInfo(editable, "m_UIInfo");
		if (info)
		{
			info.SetIconTo(m_wIcon);
			m_sName = WidgetManager.Translate(info.GetName());
		}
		if (m_sName.IsEmpty() || m_sName.StartsWith("#"))
			m_sName = FilePath.StripExtension(FilePath.StripPath(prefab));

		if (count > 1)
		{
			TextWidget label = TextWidget.Cast(m_wRoot.FindAnyWidget("VehicleCount"));
			label.SetTextFormat("×%1", count);
			label.SetVisible(true);
		}
	}

	//------------------------------------------------------------------------------------------------
	void SetHighlighted(bool active)
	{
		m_wHighlight.SetVisible(active);
		float position[2] = {0, 0};
		if (active)
			position[0] = 4;
		AnimateWidget.StopAllAnimations(m_wIcon);
		AnimateWidget.Position(m_wIcon, position, 8);
	}

	//------------------------------------------------------------------------------------------------
	override bool OnMouseEnter(Widget w, int x, int y)
	{
		if (m_Menu)
			m_Menu.ShowVehiclePreview(this, m_sPrefab, m_sName);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	override bool OnMouseLeave(Widget w, Widget enterW, int x, int y)
	{
		if (m_Menu)
			m_Menu.EndVehiclePreview(this);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	override bool OnFocus(Widget w, int x, int y)
	{
		if (m_Menu && GetGame().GetInputManager().GetLastUsedInputDevice() != EInputDeviceType.MOUSE)
		{
			// Native focus can move past the visible end of the horizontal list.
			ScrollLayoutWidget scroll = ScrollLayoutWidget.Cast(w.GetParent().GetParent());
			if (scroll)
			{
				float left, top, width, height;
				w.GetScreenPos(left, top);
				w.GetScreenSize(width, height);
				scroll.ScrollToView(left, top, width, height);
			}

			m_Menu.ShowVehiclePreview(this, m_sPrefab, m_sName);
		}
		return false;
	}

	//------------------------------------------------------------------------------------------------
	override bool OnFocusLost(Widget w, int x, int y)
	{
		if (m_Menu)
			m_Menu.EndVehiclePreview(this);
		return false;
	}

	//------------------------------------------------------------------------------------------------
	override bool OnClick(Widget w, int x, int y, int button)
	{
		// Keep a preview click out of the header's collapse handler.
		return button == 0;
	}

	//------------------------------------------------------------------------------------------------
	override void HandlerDeattached(Widget w)
	{
		if (m_Menu)
			m_Menu.EndVehiclePreview(this);
		if (m_wIcon)
			AnimateWidget.StopAllAnimations(m_wIcon);
		super.HandlerDeattached(w);
	}
}
