//! Server only: remembers which named vehicles and objects existed and which are lost.
//! A wrong name was never seen, which must not count as destroyed.
class GC_ScoredEntities
{
	protected ref map<string, bool> m_mSeen = new map<string, bool>();
	protected ref map<string, bool> m_mLost = new map<string, bool>();

	//------------------------------------------------------------------------------------------------
	void Watch(array<string> names)
	{
		if (!names)
			return;

		foreach (string name : names)
		{
			m_mSeen.Set(name, false);
			m_mLost.Set(name, false);
		}
	}

	//------------------------------------------------------------------------------------------------
	void Update()
	{
		for (int i; i < m_mLost.Count(); i++)
		{
			string name = m_mLost.GetKey(i);
			if (m_mLost.GetElement(i))
				continue;

			IEntity entity = GetGame().GetWorld().FindEntityByName(name);
			if (!entity)
			{
				if (m_mSeen.Get(name))
					m_mLost.Set(name, true);

				continue;
			}

			m_mSeen.Set(name, true);
			SCR_DamageManagerComponent damage = SCR_DamageManagerComponent.GetDamageManager(entity);
			if (damage && damage.GetState() == EDamageState.DESTROYED)
				m_mLost.Set(name, true);
		}
	}

	//------------------------------------------------------------------------------------------------
	bool WasSeen(string name)
	{
		return m_mSeen.Get(name);
	}

	//------------------------------------------------------------------------------------------------
	bool IsLost(string name)
	{
		return m_mLost.Get(name);
	}
}
