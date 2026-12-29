//! One life. A man who gets a new body after his death is a second man.
class GC_ScoredMan
{
	IEntity m_Body;
	GC_Slot m_Slot;
	string m_sGroup;
	ResourceName m_sPrefab;
	bool m_bLeader;
	bool m_bOther;
	bool m_bDead;
	bool m_bLeft;
}

//! Server only: everybody who fought for one side. The dead stay on the list after their bodies are removed.
class GC_ScoredForce
{
	protected GC_ScoredSide m_Side;
	protected ref array<ref GC_ScoredMan> m_aMen = {};
	protected ref set<IEntity> m_KnownBodies = new set<IEntity>();

	protected static const float UNHURT = 0.95;

	//------------------------------------------------------------------------------------------------
	void GC_ScoredForce(GC_ScoredSide side)
	{
		m_Side = side;
	}

	//------------------------------------------------------------------------------------------------
	void AddPlayer(GC_Slot slot)
	{
		SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(slot.GetEntity());
		if (IsNewMan(character))
			Add(character).m_Slot = slot;
	}

	//------------------------------------------------------------------------------------------------
	void AddSoldier(IEntity body, SCR_AIGroup group)
	{
		SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(body);
		if (!IsNewMan(character))
			return;

		GC_ScoredMan man = Add(character);
		man.m_sGroup = group.GetName();
		man.m_bLeader = group.GetLeaderEntity() == body;
		man.m_bOther = m_Side.m_aGroups && !m_Side.m_aGroups.IsEmpty() && !m_Side.m_aGroups.Contains(man.m_sGroup);
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsNewMan(SCR_ChimeraCharacter character)
	{
		if (!character || m_KnownBodies.Contains(character) || character.GetFactionKey() != m_Side.m_sFaction)
			return false;

		return !character.FindComponent(GC_LobbySpectatorBodyComponent);
	}

	//------------------------------------------------------------------------------------------------
	protected GC_ScoredMan Add(SCR_ChimeraCharacter character)
	{
		GC_ScoredMan man = new GC_ScoredMan();
		man.m_Body = character;
		if (character.GetPrefabData())
			man.m_sPrefab = character.GetPrefabData().GetPrefabName();

		m_aMen.Insert(man);
		m_KnownBodies.Insert(character);
		return man;
	}

	//------------------------------------------------------------------------------------------------
	//! Remember who is dead. A body that is removed alive has left and no longer counts.
	void Update()
	{
		bool removed;
		foreach (GC_ScoredMan man : m_aMen)
		{
			if (man.m_bLeft)
				continue;

			if (!man.m_Body || man.m_Body.IsDeleted())
			{
				removed = true;
				if (man.m_bDead)
					continue;

				man.m_bDead = man.m_Slot && man.m_Slot.IsKIA();
				man.m_bLeft = !man.m_bDead;
				continue;
			}

			if (man.m_bDead)
				continue;

			SCR_CharacterDamageManagerComponent damage = GetDamage(man);
			man.m_bDead = damage && damage.GetState() == EDamageState.DESTROYED;
		}

		if (!removed)
			return;

		// The engine can give a removed body's address to a new one.
		m_KnownBodies.Clear();
		foreach (GC_ScoredMan known : m_aMen)
		{
			if (known.m_Body && !known.m_Body.IsDeleted())
				m_KnownBodies.Insert(known.m_Body);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected SCR_CharacterDamageManagerComponent GetDamage(GC_ScoredMan man)
	{
		return SCR_CharacterDamageManagerComponent.Cast(man.m_Body.FindComponent(SCR_CharacterDamageManagerComponent));
	}

	//------------------------------------------------------------------------------------------------
	//! \param[in] others True for the men outside the side's Groups, who give no points
	void Count(bool others, out int all, out int dead, out int wounded)
	{
		all = 0;
		dead = 0;
		wounded = 0;
		foreach (GC_ScoredMan man : m_aMen)
		{
			if (man.m_bLeft || man.m_bOther != others)
				continue;

			all++;
			if (man.m_bDead)
			{
				dead++;
				continue;
			}

			if (!man.m_Body)
				continue;

			SCR_CharacterDamageManagerComponent damage = GetDamage(man);
			if (damage && (damage.IsBleeding() || damage.GetHealthScaled() < UNHURT))
				wounded++;
		}
	}

	//------------------------------------------------------------------------------------------------
	GC_ScoredMan FindMan(string group, ResourceName prefab)
	{
		foreach (GC_ScoredMan man : m_aMen)
		{
			if (man.m_bLeft || man.m_sGroup != group)
				continue;

			if (man.m_sPrefab == prefab || (prefab.IsEmpty() && man.m_bLeader))
				return man;
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	//! Everybody alive counts, also the men outside the side's Groups.
	int CountInside(GC_MissionAreaGeometry area)
	{
		int inside;
		foreach (GC_ScoredMan man : m_aMen)
		{
			if (!man.m_bLeft && !man.m_bDead && man.m_Body && area.ContainsEntity(man.m_Body, man.m_Body.GetOrigin()))
				inside++;
		}

		return inside;
	}
}
