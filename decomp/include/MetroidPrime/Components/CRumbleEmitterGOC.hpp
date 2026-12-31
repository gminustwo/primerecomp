#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Input/NController.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
struct SLdrRealActionPayload;
struct SLdrRumbleActionPayload;
class CVibration;

// Makes the controllers rumble with one of the effects of the rumble effects definition.
class CRumbleEmitterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRumbleEmitterGOC);

  CRumbleEmitterGOC(SGOComponentInfo& info);
  ~CRumbleEmitterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ResumeRumble(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartRumbleLoop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartSpecifiedRumblePlayForeverWithoutLoop(CStateManager& mgr, const CScriptMsg& msg,
                                                           const SLdrDataEnumValueActionPayload& payload);
  void OnAction_StartSpecifiedRumbleOneShotAtOriginator(CStateManager& mgr, const CScriptMsg& msg,
                                                        const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetLeftLowAmplitudeModulation(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrRealActionPayload& payload);
  void OnAction_StartRumbleOneShot(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetLeftLowFrequencyModulation(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrRealActionPayload& payload);
  void OnAction_SetLeftHighFrequencyModulation(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrRealActionPayload& payload);
  void OnAction_StartSpecifiedRumbleLoop(CStateManager& mgr, const CScriptMsg& msg,
                                         const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetLeftHighAmplitudeModulation(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrRealActionPayload& payload);
  void OnAction_SetRightHighFrequencyModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrRealActionPayload& payload);
  void OnAction_StartSpecifiedRumbleOneShotWithIntensity(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrRumbleActionPayload& payload);
  void OnAction_StopRumble(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BreakLoop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetRightLowFrequencyModulation(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrRealActionPayload& payload);
  void OnAction_StartRumblePlayForeverWithoutLoop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetRightHighAmplitudeModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrRealActionPayload& payload);
  void OnAction_StartSpecifiedRumbleOneShot(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetRightLowAmplitudeModulation(CStateManager& mgr, const CScriptMsg& msg,
                                               const SLdrRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  static NScriptMsg::EScriptAction GetStartRumbleOneShotAction();

private:
  void StartRumble(CStateManager& mgr, const CDataEnumValue& effect);
  // The game inlines these; the names are guesses.
  inline void Prepare(bool loop, bool stopAtEnd, float strength);
  inline const CVector3f& GetPosition() const;

  // The names of the fields are guesses.
  TFrameSignal::slot mThinkSlot;
  CDataEnumValue mEffect;
  float mTime;
  bool mPlaying;
  bool mLoop;
  bool mStopAtEnd;
  float mStrength;
  rstl::optional_object< CVector3f > mPosition; // the object's own without one
  rstl::single_ptr< CVibration > mVibration;
  NController::SLRAState mLeft;
  NController::SLRAState mRight;
};
CHECK_SIZEOF(CRumbleEmitterGOC, 0x100);
