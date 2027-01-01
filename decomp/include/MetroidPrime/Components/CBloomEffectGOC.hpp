#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBloomEffect.hpp"
#include "types.h"

class CBloomEffectGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBloomEffectGOC);

  CBloomEffectGOC(SGOComponentInfo& info);
  ~CBloomEffectGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines these; the names are guesses.
  inline const SLdrBloomEffect& GetData() const { return Properties< SLdrBloomEffect >(); }
  inline float GetWeight() const { return mWeight; }
  inline void SetWeight(float weight) { mWeight = weight; }

private:
  float mWeight; // of all the effects that go over into each other
};
CHECK_SIZEOF(CBloomEffectGOC, 0x80);
