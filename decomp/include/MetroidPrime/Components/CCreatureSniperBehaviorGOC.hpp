#pragma once

#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CSniperPointGOC;
class CStateManagerObject;
class CAIPostOwnerGOC;
class CCreatureNavigateBehaviorGOC;
class CCreatureTargetingGOC;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CLineOfSightGOC;
class CPathFindGOC;

class CCreatureSniperBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureSniperBehaviorGOC);

  CCreatureSniperBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureSniperBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  inline CSniperPointGOC* SniperPoint(const CStateManager& mgr) const;
  bool SetupRequiredComponents();
  void ConnectCreatureFunctors(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void HandleAssignedAIPostChanged(CStateManager& mgr, const TUniqueId id);
  void HandleOnTargetChanged(CStateManager& mgr, const TUniqueId id);
  bool HasSniperPoints(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasLinkedSniperPoints(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasLinkedSniperPoints(const CStateManager& mgr) const;
  bool HasAssignedSniperPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsOnAssignedSniperPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsOnAssignedSniperPoint(const CStateManager& mgr) const;
  bool ShouldNavigateToSniperPoint(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldExitBehavior(CStateManager& mgr, const CFSMProperties& properties) const;
  void UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void SetInitialLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void NotifyReachedSniperPoint(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void Sniper(CStateManager& mgr, const EFSMStateMsg msg, const CFSMProperties& properties, const float dt);
  void ReleaseSniperPoint(CStateManager& mgr);
  void MarkLinkedSniperPoints(CStateManager& mgr, const bool marked);
  void CancelTaskRequests(CStateManager& mgr);
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  const CSniperPointGOC* GetSniperPoint(const CStateManager& mgr) const;
  bool CalculateHasLineOfSightAtSniperPoint(const CStateManager& mgr, const CSniperPointGOC& point,
                                            const CEntityGOC& target) const;
  bool HasLineOfSightAtSniperPoint(const CStateManager& mgr) const;
  float GetDistanceSquaredFromSniperPoint(const CStateManager& mgr) const;
  void ClaimBestSniperPoint(CStateManager& mgr);
  const CLineOfSightGOC* GetLineOfSightGOC(const CStateManager& mgr) const;
  void FindLinkedSniperPoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& points) const;
  const CPathFindGOC* GetPathfindingComponent(const CStateManager& mgr) const;
  void UpdateLocomotionMode(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  const CAIPostOwnerGOC* GetAIPostOwnerComponent(const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetNavigateBehavior(const CStateManager& mgr) const;

private:
  rstl::single_ptr< ISlot > mAIPostChangedConnection;
  TUniqueId mTargetingId;
  TUniqueId mPathFindId;
  TUniqueId mNavigateBehaviorId;
  TUniqueId mAIPostOwnerId;
  TUniqueId mLineOfSightId;
  rstl::optional_object< CAITaskRequest > mClaimRequest;
  rstl::optional_object< CAITaskRequest > mLineOfSightRequest;
  float mTimeWithoutLineOfSight;
  float mTimeWithoutPoint;
  float mLocomotionTime;
  bool mSniping;
  bool mMarkedLinkedPoints;
  bool mNotifiedReached;
  bool mHasLineOfSight;
};
CHECK_SIZEOF(CCreatureSniperBehaviorGOC, 0xc0);
