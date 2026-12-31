#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IToneSelectorGOC.hpp"
#include "types.h"

class CToneSelectorHintGOC : public IToneSelectorGOC {
public:
  COMPONENT_CASTS(CToneSelectorHintGOC);

  CToneSelectorHintGOC(SGOComponentInfo& info);
  ~CToneSelectorHintGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  SToneSelection GetToneSelection(const CStateManager& mgr, int index) const override;
};
CHECK_SIZEOF(CToneSelectorHintGOC, 0x40);
