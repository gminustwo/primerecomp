#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CTimeKeyframeGOC : public CGameObjectComponent {
public:
  enum EUpdateLinkedObjects { kULO_No, kULO_Yes }; // the names are guesses

  COMPONENT_CASTS(CTimeKeyframeGOC);

  CTimeKeyframeGOC(SGOComponentInfo& info);
  ~CTimeKeyframeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetTimeAndUpdate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTimePayload(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetTimePayloadAndUpdate(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SaveTimeValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);

  void SetTimeOnLinkedObjects(CStateManager& mgr, float time, EUpdateLinkedObjects update);

  // The game inlines these; the names are guesses.
  inline float GetTime() const { return mTime; }
  inline void SetTime(float time) { mTime = time; }

private:
  float mTime;
};
CHECK_SIZEOF(CTimeKeyframeGOC, 0x80);
