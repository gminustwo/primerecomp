#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGuid;
class ISlot;

// Compares a variable of its area with some numbers, when asked or when the variable changes.
class CEnvironmentVarQueryGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CEnvironmentVarQueryGOC);

  CEnvironmentVarQueryGOC(SGOComponentInfo& info);
  ~CEnvironmentVarQueryGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Query(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  rstl::optional_object< int > GetEnvironmentVarValue(const CStateManager& mgr) const;

private:
  enum ESignalModificationEvent { kSME_No, kSME_Yes }; // the values' names are guesses

  void SetupCallbacks();
  void QueryEnvironmentVarConditions(CStateManager& mgr, int from, int to, ESignalModificationEvent signal,
                                     const NScriptMsg::SOriginator& originator);
  void EnvironmentVariableChangedCallback(CStateManager& mgr, const CGuid& id, int from, int to,
                                          const NScriptMsg::SOriginator& originator);

  rstl::single_ptr< ISlot > mChangedConnection;
};
CHECK_SIZEOF(CEnvironmentVarQueryGOC, 0x80);
