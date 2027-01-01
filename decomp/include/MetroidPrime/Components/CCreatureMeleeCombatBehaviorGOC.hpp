#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CPlayerDeathFallGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureMeleeCombatBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CCreatureDeployActionBehaviorGOC;
class CCreatureNavigateBehaviorGOC;
class CCreaturePositioningGOC;
class CCreatureTargetingGOC;
class CCreatureTurnBehaviorGOC;
class CDamageInfo;
class CDataEnumValue;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CPathFindGOC;
class CSteeringGOC;
class CVector3f;
class ICreatureAction;

class CCreatureMeleeCombatBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureMeleeCombatBehaviorGOC);

  CCreatureMeleeCombatBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureMeleeCombatBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  typedef rstl::vector< rstl::ncrc_ptr< ICreatureAction > > TActions;
  void Think(CStateManager& mgr, float dt);
  bool SetupRequiredComponents(const CStateManager& mgr);
  void SetupOptionalComponents();
  void ConnectCreatureFunctors(CStateManager& mgr);
  void HandlePlayerDeathfallRespawn(CStateManager& mgr, const CVector3f& position);
  const bool AllowPathSearch(CStateManager& mgr) const;
  void HandleOnTargetChanged(CStateManager& mgr, const TUniqueId target);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void Reset(CStateManager& mgr);
  bool ShouldNavigateBackToTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  void TrySelectAttack(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void TrySelectUsableAttack(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void TrySelectRunningChargeAttack(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void TrySelectMoveToTargetAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void MeleeCombat(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  const CRelAngle GetTurnThreshold(const CStateManager& mgr) const;
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  const rstl::optional_object< CVector3f > GetDesiredPosition(const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetNavigationBehavior(const CStateManager& mgr) const;
  const CPathFindGOC* GetPathfindingComponent(const CStateManager& mgr) const;
  bool WillRequireTurnToFaceTargetAtDest(const CStateManager& mgr, const CVector3f& destination) const;
  const CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  void HandleDamaged(CStateManager& mgr, int arg, int arg2, TUniqueId id, const CDamageInfo& info, TUniqueId id2);
  const rstl::optional_object< CVector3f > GetTeamPosition(const CStateManager& mgr) const;
  const CCreaturePositioningGOC* GetPositioningComponent(const CStateManager& mgr) const;
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  const CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  const CCreatureDeployActionBehaviorGOC* GetDeployActionBehavior(const CStateManager& mgr) const;
  const CCreatureTurnBehaviorGOC* GetTurnBehavior(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< ISlot > mPlayerRespawnConnection;
  TUniqueId mAnimationControllerId;
  TUniqueId mTargetingId;
  TUniqueId x90_;
  TUniqueId mNavigateBehaviorId;
  TUniqueId mSteeringId;
  TUniqueId mDeployActionId;
  TUniqueId mPathFindId;
  TUniqueId mTurnBehaviorId;
  TUniqueId mPositioningId;
  rstl::auto_ptr< ICreatureActionSelector > mAttackSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mAttacks;
  rstl::auto_ptr< ICreatureActionSelector > mRunningChargeSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mRunningChargeAttacks;
  rstl::auto_ptr< ICreatureActionSelector > mMoveToTargetSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mMoveToTargetActions;
  rstl::optional_object< CVector3f > mLastTargetPosition;
  float mTimeSinceLocomotionModeChange;
  float mTimeSinceDamaged;
  TUniqueId mNavigationTargetId;
  bool mInMeleeCombat;
};
CHECK_SIZEOF(CCreatureMeleeCombatBehaviorGOC, 0x140);
