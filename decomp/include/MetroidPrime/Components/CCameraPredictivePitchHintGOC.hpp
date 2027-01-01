#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraPredictivePitchHint.hpp"
#include "types.h"

class CCameraPredictivePitchHintGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraPredictivePitchHintGOC);

  CCameraPredictivePitchHintGOC(SGOComponentInfo& info);
  ~CCameraPredictivePitchHintGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines this; the name is a guess.
  inline const SLdrCameraPredictivePitchHint& GetData() const { return Properties< SLdrCameraPredictivePitchHint >(); }
};
CHECK_SIZEOF(CCameraPredictivePitchHintGOC, 0x40);
