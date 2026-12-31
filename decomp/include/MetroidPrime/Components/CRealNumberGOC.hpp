#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CRealNumberGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRealNumberGOC);

  CRealNumberGOC(SGOComponentInfo& info);
  ~CRealNumberGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaLoadedCallback(CStateManager& mgr) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleDebugState(CStateManager& mgr, const CScriptMsg& msg);

  bool SetValue(CStateManager& mgr, float value); // whether it was another before
  void NotifyValue(CStateManager& mgr, const NScriptMsg::SOriginator& originator);

  rstl::single_ptr< ISlot > ConnectValueChangedEvent(TFunctorR< void, CStateManager& > callback);
  inline float GetValue() const { return mValue; }

private:
  float mValue;
  bool mIsSettingValue;
  bool mNotifyAtStart; // guess
  TSignalR< void, CStateManager& > mValueChanged;
};
CHECK_SIZEOF(CRealNumberGOC, 0x80);
