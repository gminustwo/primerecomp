#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CCreatureNavigateBehaviorGOC;
class CCreatureTurnBehaviorGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureLeashBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureLeashBehaviorGOC);

  CCreatureLeashBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureLeashBehaviorGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Leash(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  inline void UpdateLeashPoint(const CStateManager& mgr);

  inline void RequestLeash();

  typedef TFunctorR< void, const bool > TRequestLeashNotificationCallback;
  bool CacheRequiredComponentIds(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  bool IsLeashed(CStateManager& mgr, const CFSMProperties& properties) const;
  void SetTargetForNavigateToTargetModule(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CancelLeash(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Leash(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void NotifyLeashRequest(CStateManager& mgr);
  CAnimationControllerGOC* AnimControllerGOC(CStateManager& mgr) const;
  CCreatureNavigateBehaviorGOC* NavigateBehaviorGOC(CStateManager& mgr) const;
  CCreatureTurnBehaviorGOC* CreatureTurnBehaviorGOC(CStateManager& mgr) const;
  const rstl::optional_object< CVector3f > GetDesiredFaceDir(const CStateManager& mgr, float dt) const;
  const CRelAngle GetTurnThreshold(const CStateManager& mgr) const;
  void ConnectRequestLeashNotification(const TRequestLeashNotificationCallback& callback);

private:
  rstl::vector< TRequestLeashNotificationCallback > mRequestLeashNotifications;
  CTransform4f mLeashPoint;
  TUniqueId mAnimationControllerId;
  TUniqueId mCreatureNavigateBehaviorId;
  TUniqueId mCreatureTurnBehaviorId;
  bool mLeashed;
};
CHECK_SIZEOF(CCreatureLeashBehaviorGOC, 0xc0);
