#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IToneSelectorGOC.hpp"
#include "types.h"

class CToneSelectorSequenceGOC : public IToneSelectorGOC {
public:
  COMPONENT_CASTS(CToneSelectorSequenceGOC);

  CToneSelectorSequenceGOC(SGOComponentInfo& info);
  ~CToneSelectorSequenceGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  SToneSelection GetToneSelection(const CStateManager& mgr, int index) const override;
};
CHECK_SIZEOF(CToneSelectorSequenceGOC, 0x40);
