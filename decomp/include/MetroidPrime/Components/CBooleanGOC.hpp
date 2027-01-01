#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

class CBooleanGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBooleanGOC);

  CBooleanGOC(SGOComponentInfo& info);
  ~CBooleanGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaLoadedCallback(CStateManager& mgr) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetFalse(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTrue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleDebugState(CStateManager& mgr, const CScriptMsg& msg);

  void OnAction_SetState(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);

  bool SetState(CStateManager& mgr, bool state); // whether it was another before
  // Tells what it is, and sets it back if it is only a pulse.
  void QueryState(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  rstl::single_ptr< ISlot > ConnectStateChangedEvent(TFunctorR< void, CStateManager& > callback);

  // The game inlines it; the name is a guess.
  inline bool GetValue() const { return mValue; }

private:
  bool mValue;
  bool mSettingState;
  bool mQueryPending; // until the area is loaded or it is active
  TSignalR< void, CStateManager& > mStateChanged;
  char x70_[0x10]; // never used
};
CHECK_SIZEOF(CBooleanGOC, 0x80);
