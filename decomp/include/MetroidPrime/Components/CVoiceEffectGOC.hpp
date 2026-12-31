#pragma once

#include "Kyoto/Audio/CAxalVoiceEffect.hpp"
#include "Kyoto/Audio/CVoiceSpatialParameters.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CVoiceEffectGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CVoiceEffectGOC);

  CVoiceEffectGOC(SGOComponentInfo& info);
  ~CVoiceEffectGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SwitchToSettings6(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopEffect(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings9(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings5(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings8(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings4(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings0(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SwitchToSettings7(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartEffect(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool ShouldThink() const;
  void Init(const CStateManager& mgr);
  void StartEffect(CStateManager& mgr);
  void InstallEffect();
  void UninstallEffect();
  void StopEffect(CStateManager& mgr);
  void SwitchToSettings(int index);

private:
  TFrameSignal::slot mThinkSlot;
  NAxal::SAcousticBounds mBounds;
  NAxal::SVoiceEffectModulation mModulation;
  NAxal::SVoiceEffectSettings mSettings;
  int mSettingsIndex;
  bool mStarted;
  bool mInstalled; // not while it's inactive
};
CHECK_SIZEOF(CVoiceEffectGOC, 0x180);
