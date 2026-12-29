//! What a sentry does beyond standing still. Everything is off by default.
[BaseContainerProps()]
class GC_StaticSentrySettings
{
	[Attribute("0", UIWidgets.CheckBox, "Fire from the post. Skips the run to better cover that starts a normal attack, and errands such as healing a comrade or investigating a noise.")]
	bool m_bFightFromPost;

	[Attribute("0", UIWidgets.CheckBox, "Crouch to reload and now and then under fire, then stand up again to shoot. For posts with cover up to the chest.")]
	bool m_bDuck;

	[Attribute("0", UIWidgets.EditBox, "Walk back to the post when a blast or a fight has moved the sentry more than this many meters away. 0: never.", params: "0 100")]
	float m_fReturnDistance;

	[Attribute("0", UIWidgets.EditBox, "While nothing happens, look around up to this many degrees to either side of the starting direction. 0: off.", params: "0 180")]
	float m_fWatchAngle;

	[Attribute("0", UIWidgets.CheckBox, "Let go while the group has a waypoint, so that a Game Master can move the sentry.")]
	bool m_bFollowWaypoints;
}

//! Keeps one AI character at the place where it stands. GC_StaticSentryComponent uses this for placed characters.
//! Scripts that spawn characters call Hold on the server and keep the result for as long as the post is needed.
class GC_StaticSentryPost : Managed
{
	protected static const int UPDATE_MS = 250;
	protected static const float RETURN_RETRY_SECONDS = 5;

	protected ref GC_StaticSentrySettings m_Settings;
	protected GC_LobbyGameMode m_Mode;
	protected SCR_ChimeraCharacter m_Character;
	protected CharacterControllerComponent m_Controller;
	protected AIControlComponent m_AI;
	protected bool m_bOwnsMovementLock;
	protected bool m_bAtPost = true;
	protected vector m_vPost;
	protected float m_fHeading;
	protected float m_fDownUntil;
	protected float m_fNextDuck;
	protected float m_fNextReturn;

	// Set while the extra settings act on the character's AI.
	protected SCR_AIUtilityComponent m_Utility;
	protected ref SCR_AITargetReaction_SelectedTargetChangedBase m_NativeAttackReaction;
	protected ref SCR_AITargetReactionBase m_NativeRetreatReaction;
	protected ref GC_StaticSentryTargetReaction m_AttackReaction;

	//------------------------------------------------------------------------------------------------
	//! \param settings leave empty to only lock movement
	//! \return null outside GC Lobby, on clients and for entities without a character controller and AI
	static GC_StaticSentryPost Hold(IEntity entity, GC_StaticSentrySettings settings = null)
	{
		SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(entity);
		GC_LobbyGameMode mode = GC_LobbyGameMode.GetGameMode();
		if (!character || !mode || character.GetWorld() != mode.GetWorld() || !Replication.IsServer())
			return null;

		CharacterControllerComponent controller = character.GetCharacterController();
		AIControlComponent ai = AIControlComponent.Cast(character.FindComponent(AIControlComponent));
		if (!controller || !ai)
			return null;

		GC_StaticSentryPost post = new GC_StaticSentryPost();
		post.m_Settings = settings;
		post.m_Mode = mode;
		post.m_Character = character;
		post.m_Controller = controller;
		post.m_AI = ai;
		post.m_vPost = character.GetOrigin();
		vector transform[4];
		character.GetWorldTransform(transform);
		vector angles = transform[2].VectorToAngles();
		post.m_fHeading = angles[0];
		GetGame().GetCallqueue().CallLater(post.Update, UPDATE_MS, true);
		post.Update();
		return post;
	}

	//------------------------------------------------------------------------------------------------
	void ~GC_StaticSentryPost()
	{
		Stop();
	}

	//------------------------------------------------------------------------------------------------
	//! Frees the character for good and gives its AI back its own reactions.
	void Stop()
	{
		if (GetGame() && GetGame().GetCallqueue())
			GetGame().GetCallqueue().Remove(Update);
		Release();
	}

	//------------------------------------------------------------------------------------------------
	float GetHeading()
	{
		return m_fHeading;
	}

	//------------------------------------------------------------------------------------------------
	GC_StaticSentrySettings GetSettings()
	{
		return m_Settings;
	}

	//------------------------------------------------------------------------------------------------
	//! False while the character is free, for example because a player controls it.
	bool IsFightingFromPost()
	{
		return m_Utility && m_Settings && m_Settings.m_bFightFromPost;
	}

	//------------------------------------------------------------------------------------------------
	protected void Update()
	{
		if (!m_Character || !m_Controller || !m_AI || !m_Mode || m_Mode != GC_LobbyGameMode.GetGameMode() || !Replication.IsServer())
		{
			Stop();
			return;
		}

		// Game Master possession and other changes of controller can occur without respawning the character.
		PlayerManager players = GetGame().GetPlayerManager();
		if (!m_AI.IsAIActivated() || !players || players.GetPlayerIdFromControlledEntity(m_Character) > 0)
		{
			Release();
			return;
		}

		if (!m_Settings)
		{
			LockMovement();
			return;
		}

		SCR_AIUtilityComponent utility = FindUtility();
		if (!utility || IsUnderOrders(utility))
		{
			Release();
			return;
		}

		if (utility != m_Utility)
			Attach(utility);

		if (m_Character.IsInVehicle())
		{
			// A gunner's post is his gun. Should he leave it, this is where he returns to.
			ReleaseMovementLock();
			m_vPost = m_Character.GetOrigin();
			if (m_Settings.m_bFightFromPost)
				DropErrands();
			return;
		}

		m_bAtPost = IsAtPost();
		if (m_bAtPost)
		{
			LockMovement();
		}
		else
		{
			ReleaseMovementLock();
			WalkBack();
		}

		// Also on the way back, or a fight draws him further and further away.
		if (m_Settings.m_bFightFromPost)
		{
			DropErrands();
			StayReady();
		}

		if (m_Settings.m_bDuck && !m_Controller.IsUnconscious())
			UpdateStance();
	}

	//------------------------------------------------------------------------------------------------
	protected SCR_AIUtilityComponent FindUtility()
	{
		AIAgent agent = m_AI.GetAIAgent();
		if (!agent)
			return null;

		SCR_AIUtilityComponent utility = SCR_AIUtilityComponent.Cast(agent.FindComponent(SCR_AIUtilityComponent));
		if (!utility || !utility.m_ConfigComponent)
			return null;

		return utility;
	}

	//------------------------------------------------------------------------------------------------
	//! A gunner leaves his gun when an enemy is out of its reach. He may walk back and sit down again.
	protected bool IsUnderOrders(notnull SCR_AIUtilityComponent utility)
	{
		if (SCR_AIGetInVehicle.Cast(utility.GetCurrentBehavior()))
			return true;

		if (!m_Settings.m_bFollowWaypoints)
			return false;

		AIGroup group = m_AI.GetAIAgent().GetParentGroup();
		return group && group.GetCurrentWaypoint();
	}

	//------------------------------------------------------------------------------------------------
	//! Once he has left the post he counts as back when his walk has ended there.
	protected bool IsAtPost()
	{
		if (m_Settings.m_fReturnDistance <= 0)
			return true;

		if (vector.DistanceXZ(m_Character.GetOrigin(), m_vPost) > m_Settings.m_fReturnDistance)
			return false;

		return m_bAtPost || !m_Utility.FindActionOfType(GC_StaticSentryReturnBehavior);
	}

	//------------------------------------------------------------------------------------------------
	protected void WalkBack()
	{
		float now = GetGame().GetWorld().GetWorldTime() / 1000;
		if (now < m_fNextReturn || m_Utility.FindActionOfType(GC_StaticSentryReturnBehavior))
			return;

		m_fNextReturn = now + RETURN_RETRY_SECONDS;
		m_Utility.AddAction(new GC_StaticSentryReturnBehavior(m_Utility, null, m_vPost, GC_StaticSentryReturnBehavior.PRIORITY, radius: 0.5));
	}

	//------------------------------------------------------------------------------------------------
	protected void Attach(notnull SCR_AIUtilityComponent utility)
	{
		Detach();
		m_Utility = utility;
		if (m_Settings.m_bFightFromPost)
		{
			SCR_AIConfigComponent config = utility.m_ConfigComponent;
			m_NativeAttackReaction = config.m_Reaction_SelectedTargetChanged;
			m_NativeRetreatReaction = config.m_Reaction_RetreatFromTarget;
			m_AttackReaction = new GC_StaticSentryTargetReaction();
			m_AttackReaction.m_Post = this;
			config.m_Reaction_SelectedTargetChanged = m_AttackReaction;
			config.m_Reaction_RetreatFromTarget = null;
		}

		if (m_Settings.m_fWatchAngle > 0)
		{
			GC_StaticSentryBehavior behavior = new GC_StaticSentryBehavior(utility, null);
			behavior.m_Post = this;
			utility.AddAction(behavior);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void Detach()
	{
		if (m_Utility)
		{
			m_Utility.SetStateAllActionsOfType(GC_StaticSentryBehavior, EAIActionState.FAILED);
			m_Utility.SetStateAllActionsOfType(GC_StaticSentryReturnBehavior, EAIActionState.FAILED);
			SCR_AIConfigComponent config = m_Utility.m_ConfigComponent;
			if (m_AttackReaction && config && config.m_Reaction_SelectedTargetChanged == m_AttackReaction)
			{
				config.m_Reaction_SelectedTargetChanged = m_NativeAttackReaction;
				config.m_Reaction_RetreatFromTarget = m_NativeRetreatReaction;
			}
		}

		m_Utility = null;
		m_AttackReaction = null;
		m_NativeAttackReaction = null;
		m_NativeRetreatReaction = null;
	}

	//------------------------------------------------------------------------------------------------
	protected void Release()
	{
		ReleaseMovementLock();
		Detach();
	}

	//------------------------------------------------------------------------------------------------
	protected void LockMovement()
	{
		if (m_Controller.GetDisableMovementControls() || (m_bOwnsMovementLock && !m_Settings))
			return;

		m_Controller.SetDisableMovementControls(true);
		m_bOwnsMovementLock = true;
	}

	//------------------------------------------------------------------------------------------------
	protected void ReleaseMovementLock()
	{
		if (m_bOwnsMovementLock && m_Controller)
			m_Controller.SetDisableMovementControls(false);
		m_bOwnsMovementLock = false;
	}

	//------------------------------------------------------------------------------------------------
	//! Any group member may be sent to help a comrade. A sentry can't walk there, so he would wait and not shoot.
	protected void DropErrands()
	{
		m_Utility.SetStateAllActionsOfType(SCR_AIProvideAmmoBehavior, EAIActionState.FAILED);
		m_Utility.SetStateAllActionsOfType(SCR_AIMedicHealBehavior, EAIActionState.FAILED);
		m_Utility.SetStateAllActionsOfType(SCR_AIPickupInventoryItemsBehavior, EAIActionState.FAILED);
		m_Utility.SetStateAllActionsOfType(SCR_AIMoveIndividuallyBehavior, EAIActionState.FAILED);
	}

	//------------------------------------------------------------------------------------------------
	//! AI that tries to run somewhere doesn't shoot, even when its movement is locked.
	protected void StayReady()
	{
		m_Utility.SetStateAllActionsOfType(SCR_AIHealWaitBehavior, EAIActionState.FAILED);
		m_Utility.SetStateAllActionsOfType(SCR_AIMoveAndInvestigateBehavior, EAIActionState.FAILED);
		m_Utility.SetStateAllActionsOfType(SCR_AIMoveInFormationBehavior, EAIActionState.FAILED);
		m_Utility.SetStateAllActionsOfType(SCR_AIAvoidCharacterBehavior, EAIActionState.FAILED);
		// Off the post he is free to run from a grenade.
		if (m_bAtPost)
			m_Utility.SetStateAllActionsOfType(SCR_AIMoveFromDangerBehavior, EAIActionState.FAILED, true);

		// Covering fire and watching for the source of a shot include a search for cover.
		SCR_AIBehaviorBase behavior = m_Utility.GetCurrentBehavior();
		if (behavior && !SCR_AIMoveFromDangerBehavior.Cast(behavior))
			behavior.m_bUseCombatMove = false;
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateStance()
	{
		float now = GetGame().GetWorld().GetWorldTime() / 1000;
		if (m_Controller.IsReloading())
		{
			m_fDownUntil = now + 0.5;
		}
		else if (now > m_fNextDuck && m_Utility.m_ThreatSystem && m_Utility.m_ThreatSystem.GetState() == EAIThreatState.THREATENED)
		{
			m_fDownUntil = now + Math.RandomFloat(2, 4.5);
			m_fNextDuck = m_fDownUntil + Math.RandomFloat(4, 9);
		}

		ECharacterStance stance = ECharacterStance.STAND;
		if (now < m_fDownUntil)
			stance = ECharacterStance.CROUCH;

		if (m_Controller.GetStance() != stance)
			SCR_AIStanceHandling.SetStance(m_Controller, stance);
	}
}

//! An attack without the run to better cover that normally comes first.
class GC_StaticSentryAttackBehavior : SCR_AIAttackBehavior
{
	GC_StaticSentryPost m_Post;

	//------------------------------------------------------------------------------------------------
	void GC_StaticSentryAttackBehavior(SCR_AIUtilityComponent utility, SCR_AIActivityBase groupActivity, BaseTarget target, BaseTarget prevTarget, float priorityLevel = PRIORITY_LEVEL_NORMAL)
	{
	}

	//------------------------------------------------------------------------------------------------
	override float CustomEvaluate()
	{
		float priority = super.CustomEvaluate();
		if (m_Post && m_Post.IsFightingFromPost())
			m_bUseCombatMove = false;
		return priority;
	}
}

//! Answers each new target with that attack.
class GC_StaticSentryTargetReaction : SCR_AITargetReaction_SelectedTargetChanged
{
	GC_StaticSentryPost m_Post;

	//------------------------------------------------------------------------------------------------
	override protected void CreateAttackActionForTarget(notnull SCR_AIUtilityComponent utility, notnull BaseTarget target, BaseTarget prevTarget)
	{
		if (!target.GetTargetEntity())
			return;

		GC_StaticSentryAttackBehavior behavior = new GC_StaticSentryAttackBehavior(utility, null, target, prevTarget);
		behavior.m_Post = m_Post;
		utility.AddAction(behavior);
	}
}

//! The walk back to the post. Enemies he can shoot at come first, looking for the source of shots doesn't.
class GC_StaticSentryReturnBehavior : SCR_AIMoveIndividuallyBehavior
{
	static const float PRIORITY = PRIORITY_BEHAVIOR_ATTACK_NOT_SELECTED + 1;

	//------------------------------------------------------------------------------------------------
	void GC_StaticSentryReturnBehavior(SCR_AIUtilityComponent utility, SCR_AIActivityBase groupActivity, vector pos, float priority = PRIORITY_BEHAVIOR_MOVE_INDIVIDUALLY, float priorityLevel = PRIORITY_LEVEL_NORMAL, IEntity ent = null, float radius = 1.0)
	{
	}
}

//! What a sentry does while nothing else is going on: watch the sector.
class GC_StaticSentryBehavior : SCR_AIWaitBehavior
{
	// Above idling, below looking for the source of a shot.
	protected static const float PRIORITY = 2.5;

	GC_StaticSentryPost m_Post;
	protected float m_fNextLook;

	//------------------------------------------------------------------------------------------------
	void GC_StaticSentryBehavior(SCR_AIUtilityComponent utility, SCR_AIActivityBase groupActivity)
	{
		SetPriority(PRIORITY);
	}

	//------------------------------------------------------------------------------------------------
	//! Runs repeatedly for as long as this is the most important thing to do.
	override void OnActionExecuted()
	{
		super.OnActionExecuted();
		if (!m_Post || !m_Utility || !m_Utility.m_OwnerEntity)
			return;

		GC_StaticSentrySettings settings = m_Post.GetSettings();
		float now = GetGame().GetWorld().GetWorldTime() / 1000;
		vector place = m_Utility.m_OwnerEntity.GetOrigin();
		if (settings.m_fWatchAngle <= 0 || now < m_fNextLook || !m_Utility.m_LookAction)
			return;

		m_fNextLook = now + Math.RandomFloat(4, 14);
		float heading = m_Post.GetHeading() + Math.RandomFloat(-settings.m_fWatchAngle, settings.m_fWatchAngle);
		vector direction = Vector(heading, 0, 0).AnglesToVector();
		m_Utility.m_LookAction.LookAt(place + direction * 40 + vector.Up * 1.5, 1, 3);
	}
}
