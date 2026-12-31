#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRealNumberGOC;
class ISlot;

class CRealNumberComparisonGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRealNumberComparisonGOC);

  CRealNumberComparisonGOC(SGOComponentInfo& info);
  ~CRealNumberComparisonGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void InitializeOutput(CStateManager& mgr);

  void CalculateOutputValue(CStateManager& mgr);

  void AddInputRange(CStateManager& mgr, NGOCIter::CLinkedComponentRange& range);

  void OnInputValueChangedEvent(CStateManager& mgr);

private:
  // The game inlines it; the name is a guess.
  inline const CRealNumberGOC* GetInput(const CStateManager& mgr, NScriptMsg::EScriptLink link) const;

  rstl::vector< rstl::single_ptr< ISlot > > mInputSlots;
};
CHECK_SIZEOF(CRealNumberComparisonGOC, 0x80);
