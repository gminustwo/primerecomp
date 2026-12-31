#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NUIRelayGOC {
struct SUIProxyEventData;
}

// Covers the screen with a picture or an effect when somebody asks for it, one transition at a time.
class CGraphicalTransitionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGraphicalTransitionGOC);

  CGraphicalTransitionGOC(SGOComponentInfo& info);
  ~CGraphicalTransitionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_TransitionOpenedCB(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TransitionClosedCB(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeginFrame(CStateManager& mgr, float dt);
  void UIProxyEventCallback(CStateManager& mgr, const NUIRelayGOC::SUIProxyEventData& data);
  bool OpenInternal(CStateManager& mgr);
  bool CloseInternal(CStateManager& mgr);
  bool KillInternal(CStateManager& mgr);
  bool SwapInternal(CStateManager& mgr);

private:
  // The names of these and of the fields are guesses.
  enum EState { kS_None, kS_Opening, kS_Open, kS_Killing, kS_Swapping, kS_Closing, kS_Closed };

  inline void QueueMessagesForTransition(CStateManager& mgr, NScriptMsg::EScriptEvent event,
                                         const CDataEnumValue& transition);

  TFrameSignal::slot mBeginFrameSlot;
  rstl::single_ptr< ISlot > mUIProxyEventSlot;
  EState mState;
};
CHECK_SIZEOF(CGraphicalTransitionGOC, 0xc0);
