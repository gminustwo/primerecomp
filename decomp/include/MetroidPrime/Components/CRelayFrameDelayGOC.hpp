#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/deque.hpp"
#include "types.h"

// Passes a message on in the next frame.
class CRelayFrameDelayGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRelayFrameDelayGOC);

  CRelayFrameDelayGOC(SGOComponentInfo& info);
  ~CRelayFrameDelayGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Action(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeginFrame(CStateManager& mgr, float dt);

private:
  struct SDelayedMsg {
    inline SDelayedMsg(int frame, const NScriptMsg::SOriginator& originator) : mFrame(frame), mOriginator(originator) {}

    uint mFrame;
    NScriptMsg::SOriginator mOriginator;
  };

  TFrameSignal::slot mBeginFrameSlot;
  rstl::deque< SDelayedMsg > mDelayed;
};
CHECK_SIZEOF(CRelayFrameDelayGOC, 0xc0);
