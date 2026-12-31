#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CAnimationPlaybackRateGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnimationPlaybackRateGOC);

  CAnimationPlaybackRateGOC(SGOComponentInfo& info);
  ~CAnimationPlaybackRateGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetPlaybackRate(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CAnimationPlaybackRateGOC, 0x40);
