#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class ISlot;

class CRealNumberFunctionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRealNumberFunctionGOC);

  CRealNumberFunctionGOC(SGOComponentInfo& info);
  ~CRealNumberFunctionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void InitializeOutput(CStateManager& mgr);

  void CalculateOutputValue(CStateManager& mgr);

  void OnInputValueChangedEvent(CStateManager& mgr);

private:
  rstl::vector< rstl::single_ptr< ISlot > > mInputSlots;
};
CHECK_SIZEOF(CRealNumberFunctionGOC, 0x80);
