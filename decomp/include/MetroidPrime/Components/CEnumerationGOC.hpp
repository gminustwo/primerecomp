#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;

// Holds one value of an enumeration; the objects connected to that value hear when it is set or asked for.
class CEnumerationGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CEnumerationGOC);

  CEnumerationGOC(SGOComponentInfo& info);
  ~CEnumerationGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaLoadedCallback(CStateManager& mgr) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleDebugState(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline const CDataEnumValue& GetValue() const { return mValue; }
  void OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  bool SetValue(CStateManager& mgr, const NScriptMsg::SOriginator& originator, const CDataEnumValue& value);
  void NotifyValue(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  rstl::single_ptr< ISlot > ConnectValueChangedEvent(TFunctorR< void, CStateManager& > callback);

private:
  CDataEnumValue mValue;
  bool mSettingValue;
  bool mNotifyPending; // it still has to tell its first value
  TSignalR< void, CStateManager& > mValueChanged;
};
CHECK_SIZEOF(CEnumerationGOC, 0x80);
