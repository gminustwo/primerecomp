#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrRealActionPayload;
class CAnimatedMeterGOC;

class CUISliderGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CUISliderGOC);

  CUISliderGOC(SGOComponentInfo& info);
  ~CUISliderGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_PrevTick(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NextTick(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_GotoTick(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg);

  void SetTickCount(CStateManager& mgr, float count, bool sendEvent);
  void SendCurrentValueEvent(CStateManager& mgr);
  float GetCurrentValue();
  CAnimatedMeterGOC* AnimatedMeter(CStateManager& mgr, TUniqueId id);

private:
  TUniqueId mMeterId;
  float mTickCount;
};
CHECK_SIZEOF(CUISliderGOC, 0x80);
