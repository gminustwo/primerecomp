#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Turns the state of several booleans into that of one more.
class CLogicGateGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLogicGateGOC);

  CLogicGateGOC(SGOComponentInfo& info);
  ~CLogicGateGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void InitializeOutput(CStateManager& mgr);
  void CalculateOutputState(CStateManager& mgr);
  void OnInputStateChangedEvent(CStateManager& mgr);

private:
  typedef rstl::vector< TUniqueId > TInputs;

  static bool CalculateOutput(const CStateManagerObject& objects, int type, const TInputs& inputs);

  rstl::vector< rstl::single_ptr< ISlot > > mInputSlots;
};
CHECK_SIZEOF(CLogicGateGOC, 0x80);
