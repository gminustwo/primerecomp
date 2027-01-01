#pragma once

#include "Kyoto/Audio/CAxalAudioBusCommands.hpp"
#include "Kyoto/Audio/CAxalAudioBusOverrides.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/SGameAreaSignals.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class COBBox;
struct SLdrIntActionPayload;

// A chain of sound effects for audio busses, everywhere or for a listener in a region. The names of the fields are guesses.
class CAudioPluginEffectGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioPluginEffectGOC);

  CAudioPluginEffectGOC(SGOComponentInfo& info);
  ~CAudioPluginEffectGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_MuteEffect(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnMuteEffect(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_StopEffects(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartEffects(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void Process(CStateManager& mgr, float dt);
  void TransformChanged(const CEntityGOC& entity);

  void ConvertScriptData();
  bool ShouldThink() const;
  bool ShouldProcess() const;
  void ComputeBounds();
  void StartEffect(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void StopEffect(CStateManager& mgr, const NScriptMsg::SOriginator& originator);
  void InstallEffect();
  void RemoveEffect();
  // Counted: the first one adds it, the last one to go removes it.
  void RegisterOverride(uint priority, NAxal::EAudioBusDriverPolicy policy);
  void RemoveOverride();
  // In dB; false when there is nothing to change.
  bool UpdateOverrideSendLevel(uint priority, float level) const;
  bool UpdateOverrideDryLevel(uint priority, float level) const;
  bool UpdateReturnLevel(float level) const; // on top of its own
  void SetFadeInShape(const COBBox& box);
  void RemoveFadeInShape();
  void SetFadeInCurve(const CMayaSpline& curve);
  bool HasSoundLevelMeter() const;
  float GetSoundLevel() const;

private:
  inline uint EffectId() const { return GetUniqueId().Value(); }
  inline void UpdateSlots() {
    mThinkSlot.SetActive(ShouldThink());
    mProcessSlot.SetActive(ShouldProcess());
  }

  TFrameSignal::slot mThinkSlot;
  TFrameSignal::slot mProcessSlot;
  TTransformSignal::slot mTransformSlot;
  NAxal::EEffectProcessor mProcessor;
  NAxal::SAcousticBounds mBounds;
  NAxal::SChannelContribution mContribution;
  bool mHasEffect;
  bool mHasBusCommand;
  bool mStarted;
  bool mWantsToStart;
  bool mListenerInside;
  int mOverrides;
  NAxal::SAudioBusCommand mBusCommand;
  rstl::vector< NAxal::SAcousticEffectsProperties > mEffects;
  rstl::vector< NAxal::EEffectType > mEffectTypes;
  NAxal::SAcousticShape mFadeInShape;
  CMayaSpline mFadeInCurve;
  int mReverbField; // which of the effects, counted from 1
};
CHECK_SIZEOF(CAudioPluginEffectGOC, 0x300);
