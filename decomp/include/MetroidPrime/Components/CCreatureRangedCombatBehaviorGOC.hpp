#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
class CCreatureDeployActionBehaviorGOC;
class CCreatureNavigateBehaviorGOC;
class CCreaturePositioningGOC;
class CCreatureTargetingGOC;
class CCreatureTurnBehaviorGOC;
class CFSMControllerGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CLineOfSightGOC;
class CPathFindGOC;
class CSteeringGOC;
class CVector3f;

class CCreatureRangedCombatBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureRangedCombatBehaviorGOC);

  CCreatureRangedCombatBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureRangedCombatBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  void Think(CStateManager& mgr, const float dt);
  bool CacheRequiredComponents();
  void CacheOptionalComponents();
  void ConnectCreatureFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  const rstl::optional_object< CVector3f > GetTeamPosition(const CStateManager& mgr) const;
  const CCreaturePositioningGOC* GetPositioningGOC(const CStateManager& mgr) const;
  void AdjustTeamPosHeight(CVector3f& position, const CStateManager& mgr) const;
  const CPathFindGOC* GetPathFindGOC(const CStateManager& mgr) const;
  const CCreatureTargetingGOC* GetCreatureTargetingGOC(const CStateManager& mgr) const;
  const CFSMControllerGOC* GetFSMControllerGOC(const CStateManager& mgr) const;
  const CCreatureDeployActionBehaviorGOC* GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const;
  const CCreatureTurnBehaviorGOC* GetCreatureTurnBehaviorGOC(const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetCreatureNavigateBehaviorGOC(const CStateManager& mgr) const;
  const CSteeringGOC* GetSteeringComponent(const CStateManager& mgr) const;
  const CLineOfSightGOC* GetLineOfSightGOC(const CStateManager& mgr) const;
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void HandleOnTargetChanged(CStateManager& mgr, const TUniqueId id);
  bool HasRangedCombatBehavior(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldNavigateBackToTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HeightAdjustmentNeeded(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HeightAdjustmentNeeded(const CStateManager& mgr) const;
  void TrySelectAttack(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void UpdateLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void RangedCombat(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  const CRelAngle GetTurnThreshold(const CStateManager& mgr) const;
  float GetDistanceToTargetSquaredNoUp(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mFSMControllerId;
  TUniqueId mCreatureTargetingId;
  TUniqueId mCreatureDeployActionBehaviorId;
  TUniqueId mPathFindId;
  TUniqueId mCreatureTurnBehaviorId;
  TUniqueId mCreatureNavigateBehaviorId;
  TUniqueId mSteeringId;
  TUniqueId mLineOfSightId;
  TUniqueId mCreaturePositioningId;
  rstl::auto_ptr< ICreatureActionSelector > mActionSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mActions;
  rstl::optional_object< CVector3f > mNavigationTarget;
  float mLocomotionTime;
  TUniqueId mNavigationTargetId;
  bool mInRangedCombat;
};
CHECK_SIZEOF(CCreatureRangedCombatBehaviorGOC, 0x100);
