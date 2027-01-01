#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimCtrlState_Locomotion.hpp"
#include "MetroidPrime/CWaypointTargeting.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/set.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrPatrolSpeedActionPayload;
class CCreatureNavigateBehaviorGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CStateManagerObject;

class CCreaturePatrolBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreaturePatrolBehaviorGOC);

  CCreaturePatrolBehaviorGOC(SGOComponentInfo& info);
  ~CCreaturePatrolBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisablePatrolPause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetPatrolSpeed(CStateManager& mgr, const CScriptMsg& msg, const SLdrPatrolSpeedActionPayload& payload);
  void OnAction_DisablePatrol(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnablePatrol(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnablePatrolPause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReversePatrol(CStateManager& mgr, const CScriptMsg& msg);

  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectFunctors(CStateManager& mgr);
  void SetPatrolSpeed(CStateManager& mgr, NCreaturePasDefs::ELocomotionAnimation speed);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  const bool AllowCollisionAvoidance(const CStateManager& mgr) const;
  bool ShouldNavigateSurface(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasPath(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasPath(const CStateManager& mgr) const;
  bool PathOver(CStateManager& mgr, const CFSMProperties& properties) const;
  bool PathOver(const CStateManager& mgr) const;
  bool ReachedTarget(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsEnabled(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsPaused(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanSwitchToNewPath(CStateManager& mgr, const CFSMProperties& properties) const;
  void PickInitialPoint(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void PickInitialPoint(CStateManager& mgr);
  void SetTargetForNavigateBehavior(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetTargetForNavigateBehavior(CStateManager& mgr);
  void SetTargetForNavigateSurfaceBehavior(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetTargetForNavigateSurfaceBehavior(CStateManager& mgr);
  void UpdateTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateTarget(CStateManager& mgr);
  void ClearReachedTarget(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void NotifyCompleted(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Patrol(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void ResetPatrolSpeed();
  void SetPatrolPauseEnabled(bool on);
  void TryReversePatrolDirection(CStateManager& mgr, const TUniqueId& sender);
  rstl::optional_object< CVector3f > GetCurrentPathPointPosition() const;
  rstl::optional_object< CVector3f > GetPreviousPathPointPosition(const CStateManager& mgr) const;
  void FindLinkedPatrolPoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& points) const;
  void RestartPauseTimer(CStateManager& mgr);
  const CAnimCtrlState_Locomotion::ELocoState OverrideLocoState(const CStateManager& mgr, const float dt);
  void PatrolPauseTimerUpdate(CStateManager& mgr, float dt);
  const CCreatureNavigateBehaviorGOC* GetNavigateBehavior(const CStateManager& mgr) const;

private:
  CWaypointTargeting mTargeting;
  TUniqueId mNavigateBehaviorId;
  rstl::set< TUniqueId > mUsedPaths;
  float mPauseTimer;
  float mPatrolSpeed;
  NCreaturePasDefs::ELocomotionAnimation mPatrolSpeedAnimation;
  bool mPatrolling;
  bool mEnabled;
  bool mPauseEnabled;
  bool mPaused;
};
CHECK_SIZEOF(CCreaturePatrolBehaviorGOC, 0xc0);
