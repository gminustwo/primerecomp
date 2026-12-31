#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TSortedSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NResetObject {
class SResetContext;
}

// Runs an entity's state machine. The components that take part in it connect their part of its tables when asked to.
class CFSMControllerGOC : public CGameObjectComponent {
public:
  // Who comes first when it asks them: CAnimationControllerGOC, then the others. The names of the values are guesses.
  enum EConnectFSMPriority : int { kCFP_Animation, kCFP_Normal };
  typedef TFunctorR< void, CFiniteStateMachineInstance& > TConnectFSMCallback;

  COMPONENT_CASTS(CFSMControllerGOC);

  CFSMControllerGOC(SGOComponentInfo& info);
  ~CFSMControllerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void EnableFSMControllerUpdate(bool enable);
  void ConnectConnectFSM(const TConnectFSMCallback& callback, EConnectFSMPriority priority);
  void NotifyConnectFSM(CFiniteStateMachineInstance& machine);

  // The game inlines these; the names are guesses.
  inline CFSMController& Controller() { return *mController; }
  inline const CFSMController& GetController() const { return *mController; }

private:
  void ConstructFSMController(CStateManager& mgr);
  void ConnectFunctors(CStateManager& mgr);
  void ConnectFSM();
  void UpdateThinkHandle();
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);

  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CFSMController > mController;
  bool mUpdateEnabled;
  TSortedSignal< CFiniteStateMachineInstance& > mConnectFSM;

  friend struct SFSMControllerGOCLayout;
};
CHECK_SIZEOF(CFSMControllerGOC, 0xc0);

struct SFSMControllerGOCLayout {
  CHECK_OFFSETOF(CFSMControllerGOC, mController, 0x80);
  CHECK_OFFSETOF(CFSMControllerGOC, mUpdateEnabled, 0x88);
  CHECK_OFFSETOF(CFSMControllerGOC, mConnectFSM, 0x90);
};
