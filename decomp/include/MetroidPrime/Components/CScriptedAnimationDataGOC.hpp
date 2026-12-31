#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedAnimationData.hpp"
#include "types.h"

class CScriptedAnimationDataGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScriptedAnimationDataGOC);

  CScriptedAnimationDataGOC(SGOComponentInfo& info);
  ~CScriptedAnimationDataGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline const SLdrScriptedAnimationData& GetProperties() const {
    return *static_cast< const SLdrScriptedAnimationData* >(mProperties.get());
  }
};
CHECK_SIZEOF(CScriptedAnimationDataGOC, 0x40);
