#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IBroadcastListenerGOC.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CDataEnumValue;

class CBroadcastGlobalListenerGOC : public IBroadcastListenerGOC {
public:
  COMPONENT_CASTS(CBroadcastGlobalListenerGOC);

  CBroadcastGlobalListenerGOC(SGOComponentInfo& info);
  ~CBroadcastGlobalListenerGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void DataEnumPingedCallback(CStateManager& mgr, const CDataEnumValue& value,
                              const NScriptMsg::SOriginator& originator);

private:
  rstl::single_ptr< ISlot > mPingedSlot;
};
CHECK_SIZEOF(CBroadcastGlobalListenerGOC, 0x80);
