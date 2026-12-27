//! GC Lobby transport helpers. Room selection remains owned by GC_LobbyManager.
class GC_LobbyRadio
{
	static const ResourceName PREFAB = "{9430FBD731A84B02}Prefabs/Radio_LobbyVoice.et";
	static const int ADMIN = 0;
	static const int CHAT = 1;
	static const int FACTION = 2;
	static const int GLOBAL_FREQUENCY = 1;
	// Two sides, each with a separate CO-only copy of room and faction speech.
	static const int COMMAND_FIRST = 3;
	static const int COMMAND_COUNT = 4;
	static const int COMMAND_OFFSET = 500000000;
	// Slider starts at 1. Reserve both upper endpoints outside room allocation.
	static const int ADMIN_FREQUENCY = 999999998;
	static const int INACTIVE_FREQUENCY = 999999999;

	//------------------------------------------------------------------------------------------------
	//! A CO transmission replaces their original room transmission. Give it to
	//! that same audience plus Global, never the reverse.
	static int CommandFrequency(int source, int chat, int faction)
	{
		if (source == INACTIVE_FREQUENCY || (chat != GLOBAL_FREQUENCY && source != chat && source != faction))
			return INACTIVE_FREQUENCY;

		return COMMAND_OFFSET + source;
	}

	//------------------------------------------------------------------------------------------------
	static BaseRadioComponent FindRadio(IEntity body)
	{
		if (!body || !body.FindComponent(GC_LobbySpectatorBodyComponent))
			return null;

		SCR_VoNComponent voice = SCR_VoNComponent.Cast(body.FindComponent(SCR_VoNComponent));
		if (!voice)
			return null;

		// A field radio override can leave only dial zero. Never authorize
		// broadcasts on a device that cannot be tuned to all Lobby routes.
		BaseRadioComponent radio = voice.GRAY_SpectatorRadio();
		if (!radio || radio.TransceiversCount() < COMMAND_FIRST + COMMAND_COUNT)
			return null;
		return radio;
	}
}
