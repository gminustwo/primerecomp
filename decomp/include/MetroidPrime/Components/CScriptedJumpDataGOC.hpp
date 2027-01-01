#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedJumpData.hpp"
#include "types.h"

class CScriptedJumpDataGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScriptedJumpDataGOC);

  CScriptedJumpDataGOC(SGOComponentInfo& info);
  ~CScriptedJumpDataGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline const SLdrScriptedJumpData& GetProperties() const {
    return *static_cast< const SLdrScriptedJumpData* >(mProperties.get());
  }
};
CHECK_SIZEOF(CScriptedJumpDataGOC, 0x40);
