[ComponentEditorProps(category: "GC Lobby/Mission", description: "Keeps this AI sentry at its authored position while native AI selects and engages targets.")]
class GC_StaticSentryComponentClass : ScriptComponentClass
{
}

class GC_StaticSentryComponent : ScriptComponent
{
	[Attribute("", UIWidgets.Object, "Optional extras for posts in trenches, bunkers and behind sandbags. Leave empty to only lock movement.")]
	protected ref GC_StaticSentrySettings m_Settings;

	protected ref GC_StaticSentryPost m_Post;

	override protected void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);
		if (Replication.IsServer() && !SCR_Global.IsEditMode())
			GetGame().GetCallqueue().CallLater(Start, 0);
	}

	protected void Start()
	{
		m_Post = GC_StaticSentryPost.Hold(GetOwner(), m_Settings);
	}

	override void OnDelete(IEntity owner)
	{
		GetGame().GetCallqueue().Remove(Start);
		if (m_Post)
			m_Post.Stop();
		m_Post = null;
		super.OnDelete(owner);
	}
}
