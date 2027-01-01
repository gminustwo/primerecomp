#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrSoundVolumeModifier;

class CSoundVolumeModifierGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSoundVolumeModifierGOC);

  CSoundVolumeModifierGOC(SGOComponentInfo& info);
  ~CSoundVolumeModifierGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToFinalVolume(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToInitialVolume(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  static NScriptMsg::EScriptAction GetResetAction();
  void ResetTimeMgr(const SLdrSoundVolumeModifier& properties);
  void UpdateModifyTargets(CStateManager& mgr);
  void SetVolumeForTime(CStateManager& mgr, float time);
  void UpdateThinkStatus();
  void Start();
  void Stop();
  void Reset(CStateManager& mgr);
  void SetNewTimeAndVolume(CStateManager& mgr, float time);
  void SetUseExternalTime(const CStateManager& mgr, bool use);
  void HandleNewVolume(CStateManager& mgr, float volume);
  float GetSplineValueAtCurrentTime() const;
  void SetPhase(CStateManager& mgr, float phase);

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< TUniqueId > mTargets;
  CTimePlaybackManager mTime;
  bool mUseExternalTime;
};
CHECK_SIZEOF(CSoundVolumeModifierGOC, 0xc0);
