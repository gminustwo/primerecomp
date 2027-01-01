#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CCinematicStateProxyMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCinematicStateProxyMP1GOC);

  CCinematicStateProxyMP1GOC(SGOComponentInfo& info);
  ~CCinematicStateProxyMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryCurrentState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnCinematicStarted(CStateManager& mgr);
  void OnCinematicEnded(CStateManager& mgr);

private:
  rstl::single_ptr< ISlot > mCinematicStartedSlot;
  rstl::single_ptr< ISlot > mCinematicEndedSlot;
};
CHECK_SIZEOF(CCinematicStateProxyMP1GOC, 0x80);
