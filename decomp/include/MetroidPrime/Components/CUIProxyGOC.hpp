#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NUIRelayGOC {
struct SUIProxyEventData;
} // namespace NUIRelayGOC

class CUIProxyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CUIProxyGOC);

  CUIProxyGOC(SGOComponentInfo& info);
  ~CUIProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UIProxyEventCallback(CStateManager& mgr, const NUIRelayGOC::SUIProxyEventData& data);

private:
  rstl::single_ptr< ISlot > mEventSlot;
};
CHECK_SIZEOF(CUIProxyGOC, 0x80);
