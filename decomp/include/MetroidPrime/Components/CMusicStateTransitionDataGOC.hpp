#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMusicStateTransitionData.hpp"
#include "types.h"

class CMusicStateTransitionDataGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMusicStateTransitionDataGOC);

  CMusicStateTransitionDataGOC(SGOComponentInfo& info);
  ~CMusicStateTransitionDataGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines it; the name is a guess.
  inline const TSLdrVector< SLdrMixStateTransitionData >& GetTransitions() const {
    return Properties< SLdrMusicStateTransitionData >().x8_;
  }
};
CHECK_SIZEOF(CMusicStateTransitionDataGOC, 0x40);
