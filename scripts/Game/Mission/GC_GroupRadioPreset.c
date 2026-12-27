//! The two native VON wheel sources. Never reserve an extra frequency here.
[BaseContainerProps(), BaseContainerCustomStringTitleField("m_sRadio")]
class GC_GroupRadioPreset
{
	[Attribute("", UIWidgets.ResourceNamePicker, "Exact radio prefab already in the loadout. Empty entries are ignored.", "et")]
	ResourceName m_sRadio;

	[Attribute("1", UIWidgets.EditBox, "Channel number, starting at 1.", params: "1 32")]
	int m_iChannel;

	[Attribute("0", UIWidgets.CheckBox, "Tune to the faction manager's platoon frequency instead of this group's frequency.")]
	bool m_bFactionNet;

	//------------------------------------------------------------------------------------------------
	void Apply(BaseRadioComponent radio, SCR_Faction faction, int groupFrequency)
	{
		if (m_iChannel < 1 || m_iChannel > radio.TransceiversCount())
			return;

		int frequency = groupFrequency;
		if (m_bFactionNet)
			frequency = faction.GetFactionRadioFrequency();

		BaseTransceiver channel = radio.GetTransceiver(m_iChannel - 1);
		if (!channel || frequency <= 0 || frequency < channel.GetMinFrequency() || frequency > channel.GetMaxFrequency())
			return;

		int step = channel.GetFrequencyResolution();
		if (step > 0 && (frequency - channel.GetMinFrequency()) % step != 0)
			return;

		string key = faction.GetFactionRadioEncryptionKey();
		if (radio.GetEncryptionKey() != key)
			radio.SetEncryptionKey(key);
		if (channel.GetFrequency() != frequency)
			channel.SetFrequency(frequency);
	}
}
