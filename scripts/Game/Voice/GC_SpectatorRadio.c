//! Native radio discovery; never derives encryption from the viewer's faction.
class GC_SpectatorRadio
{
	static const ResourceName RECEIVER = "{D392A10030000001}Prefabs/Radio_Spectator_Receiver.et";
	static const int MAX_RECEIVERS = 16;

	static void GetRadios(IEntity character, out array<BaseRadioComponent> radios)
	{
		radios = {};
		if (!character || character.FindComponent(GC_LobbySpectatorBodyComponent))
			return;
		SCR_ChimeraCharacter subject = SCR_ChimeraCharacter.Cast(character);
		if (!subject || !subject.GetCharacterController() || subject.GetCharacterController().GetLifeState() == ECharacterLifeState.DEAD)
			return;
		InventoryStorageManagerComponent inventory = InventoryStorageManagerComponent.Cast(character.FindComponent(InventoryStorageManagerComponent));
		if (!inventory)
			return;
		array<IEntity> items = {};
		inventory.GetItems(items);
		// Discovery is shared by the picker and the authority. Keep optional
		// Slider versions compatible without treating every VON device as a radio.
		typename listener = "GRAY_SpeakerReceiver".ToType();
		typename phone = "GRAY_V60Component".ToType();
		typename computer = "GRAY_MilkyWayComponent".ToType();
		typename vehicle = "GRAY_VehicleEndpoint".ToType();
		foreach (IEntity item : items)
		{
			if (!item || item.IsDeleted())
				continue;
			// A kit can contain dozens of items. Only inspect optional device
			// types after finding a candidate field radio.
			BaseRadioComponent radio = BaseRadioComponent.Cast(item.FindComponent(BaseRadioComponent));
			if (!radio || !item.FindComponent(SCR_RadioComponent) || radio.IsEditorRadio()
				|| !item.GetPrefabData() || item.GetPrefabData().GetPrefabName() == GC_LobbyRadio.PREFAB)
				continue;
			if ((listener && item.FindComponent(listener)) || (phone && item.FindComponent(phone))
				|| (computer && item.FindComponent(computer)) || (vehicle && item.FindComponent(vehicle)))
				continue;
			string key = radio.GetEncryptionKey();
			if (key == GRAY_SpectatorVoice.KEY || key == "GRAY_MW_OFFLINE" || key == "GRAY_V60_NET" || key.StartsWith("GRAY_V60_NET_"))
				continue;
			for (int i; i < radio.TransceiversCount(); i++)
			{
				if (IsFieldDial(radio.GetTransceiver(i)))
				{
					radios.Insert(radio);
					break;
				}
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	static bool IsFieldDial(BaseTransceiver dial)
	{
		return dial && RadioTransceiver.Cast(dial) && dial.GetFrequency() > 0 && dial.GetFrequency() <= 2479000;
	}

	//------------------------------------------------------------------------------------------------
	static void Revoke(IEntity receiver)
	{
		if (!receiver || receiver.IsDeleted())
			return;
		BaseRadioComponent radio = BaseRadioComponent.Cast(receiver.FindComponent(BaseRadioComponent));
		if (radio && radio.IsPowered())
			radio.SetPower(false);
		SCR_EntityHelper.DeleteEntityAndChildren(receiver);
	}

	static RplId GetId(BaseRadioComponent radio)
	{
		RplComponent replication = RplComponent.Cast(radio.GetOwner().FindComponent(RplComponent));
		if (replication)
			return replication.Id();
		return RplId.Invalid();
	}
}

class GC_SpectatorRadioStorageComponentClass : SCR_UniversalInventoryStorageComponentClass
{
}

//! Dedicated native inventory storage, present only on the spectator body.
class GC_SpectatorRadioStorageComponent : SCR_UniversalInventoryStorageComponent
{
}
