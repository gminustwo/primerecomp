#pragma once

#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationControllerProxy;
class CFiniteStateMachineInstance;

namespace NResetObject {
class SResetContext;
class STeleportOptions;
} // namespace NResetObject

class CAnimationControllerGOC;
class CFSMProperties;

class CCreatureSecondaryAnimationGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureSecondaryAnimationGOC);

  CCreatureSecondaryAnimationGOC(SGOComponentInfo& info);
  ~CCreatureSecondaryAnimationGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  inline CAnimationControllerProxy* GetProxy() const { return mProxy.get(); } // the name is a guess

  typedef TFunctorR< void, CFiniteStateMachineInstance& > TConnectSecondaryFSMCallback;
  bool CacheRequiredComponentIds(CStateManager& mgr);
  void ConnectCreatureFunctors(CStateManager& mgr);
  void ConnectFSM();
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void OnTeleport(CStateManager& mgr, const NResetObject::STeleportOptions& options);
  void HandlePrimaryFSMUpdateCompleted(CStateManager& mgr, float dt);
  void ResetState(CStateManager& mgr);
  const CAnimationControllerGOC* GetPrimaryAnimationControllerGOC(const CStateManager& mgr) const;
  void ConnectConnectSecondaryFSM(const TConnectSecondaryFSMCallback& callback);
  bool IsSecondaryFSMEnabled(CStateManager& mgr, const CFSMProperties& properties) const;
  void StopSecondaryAnimation(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void NotifyConnectFSM(CFiniteStateMachineInstance& machine);

private:
  TUniqueId mAnimationControllerId;
  rstl::single_ptr< CAnimationControllerProxy > mProxy;
  rstl::single_ptr< CFSMController > mController;
  rstl::vector< TConnectSecondaryFSMCallback > mConnectFSMCallbacks;
  int mEnableState;
};
CHECK_SIZEOF(CCreatureSecondaryAnimationGOC, 0x80);
