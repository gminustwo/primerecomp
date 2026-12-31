#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CWaypointTargeting.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CCreatureNavigateBehaviorGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureAttackPathBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureAttackPathBehaviorGOC);

  CCreatureAttackPathBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureAttackPathBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void PickInitialPoint(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void PickInitialPoint(CStateManager& mgr, CVector3f position);
  bool SetupRequiredComponents(const CStateManager& mgr);
  bool HasAttackPath(const CStateManagerObject& objects) const;
  void FindLinkedAttackPathPoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& out) const;
  void ConnectFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool HasPath(CStateManager& mgr, const CFSMProperties& properties) const;
  bool PathOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ReachedTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldEarlyExit(CStateManager& mgr, const CFSMProperties& properties) const;
  bool PreviouslyEntered(CStateManager& mgr, const CFSMProperties& properties) const;
  void SetTargetForNavigateBehavior(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ClearReachedTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void NotifyCompleted(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void AttackPath(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  rstl::optional_object< CVector3f > GetCurrentPathPointPosition() const;
  const CCreatureNavigateBehaviorGOC* GetNavigateBehavior(const CStateManager& mgr) const;

private:
  rstl::auto_ptr< ICreatureCondition > mEarlyExitCondition;
  CWaypointTargeting mWaypoints;
  TUniqueId mCreatureNavigateBehaviorId;
  bool mAttacking;
  bool mPreviouslyEntered;
};
CHECK_SIZEOF(CCreatureAttackPathBehaviorGOC, 0xc0);
