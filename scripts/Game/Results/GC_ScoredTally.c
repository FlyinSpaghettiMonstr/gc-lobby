//! Final numbers of one side. Sent as plain numbers; every machine has the texts from the mission itself.
class GC_ScoredTally
{
	int m_iMen;
	int m_iKilled;
	int m_iWounded;
	int m_iOthers;
	int m_iOthersKilled;
	int m_iVehiclesLost;
	ref array<int> m_aParts = {};
	ref array<int> m_aWholes = {};
	ref array<int> m_aPoints = {};

	protected static const int FIXED = 6;
	protected static const int PER_OBJECTIVE = 3;

	//------------------------------------------------------------------------------------------------
	static int GetSize(GC_ScoredSide side)
	{
		return FIXED + side.m_aObjectives.Count() * PER_OBJECTIVE;
	}

	//------------------------------------------------------------------------------------------------
	void Measure(GC_LobbyManager manager, GC_ScoredSide side, GC_ScoredEntities entities, GC_ScoredForce own, GC_ScoredForce enemy)
	{
		own.Count(false, m_iMen, m_iKilled, m_iWounded);
		int othersWounded;
		own.Count(true, m_iOthers, m_iOthersKilled, othersWounded);
		if (side.m_aVehicles)
		{
			foreach (string vehicle : side.m_aVehicles)
			{
				if (entities.IsLost(vehicle))
					m_iVehiclesLost++;
			}
		}

		foreach (GC_ScoredObjective objective : side.m_aObjectives)
		{
			int part;
			int all;
			objective.Measure(manager, entities, own, enemy, part, all);
			m_aParts.Insert(part);
			m_aWholes.Insert(all);
			m_aPoints.Insert(objective.GetPoints(part, all));
		}
	}

	//------------------------------------------------------------------------------------------------
	int GetPoints()
	{
		int sum;
		foreach (int points : m_aPoints)
		{
			sum += points;
		}

		return sum;
	}

	//------------------------------------------------------------------------------------------------
	void Write(notnull array<int> values)
	{
		values.Insert(m_iMen);
		values.Insert(m_iKilled);
		values.Insert(m_iWounded);
		values.Insert(m_iOthers);
		values.Insert(m_iOthersKilled);
		values.Insert(m_iVehiclesLost);
		foreach (int i, int points : m_aPoints)
		{
			values.Insert(m_aParts[i]);
			values.Insert(m_aWholes[i]);
			values.Insert(points);
		}
	}

	//------------------------------------------------------------------------------------------------
	void Read(notnull array<int> values, int start, int objectives)
	{
		m_iMen = values[start];
		m_iKilled = values[start + 1];
		m_iWounded = values[start + 2];
		m_iOthers = values[start + 3];
		m_iOthersKilled = values[start + 4];
		m_iVehiclesLost = values[start + 5];
		for (int i; i < objectives; i++)
		{
			int first = start + FIXED + i * PER_OBJECTIVE;
			m_aParts.Insert(values[first]);
			m_aWholes.Insert(values[first + 1]);
			m_aPoints.Insert(values[first + 2]);
		}
	}
}
