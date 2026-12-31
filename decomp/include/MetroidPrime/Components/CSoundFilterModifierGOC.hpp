#pragma once

#include "Kyoto/Audio/NAxal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDataEnumValue;
struct SLdrSoundFilterModifier;

class CSoundFilterModifierGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CSoundFilterModifierGOC);

  CSoundFilterModifierGOC(SGOComponentInfo& info);
  ~CSoundFilterModifierGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToInitialCutoff(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToFinalCutoff(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  static NScriptMsg::EScriptAction GetResetAction();
  void ResetTimeMgr(const SLdrSoundFilterModifier& properties);
  void UpdateModifyTargets(CStateManager& mgr);
  void SetCutoffForTime(CStateManager& mgr, float time);
  const CMayaSpline& GetSpline() const;
  void UpdateThinkStatus();
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag, int index,
                const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                const TTags& tags) override;
  void SetUseExternalTime(const CStateManager& mgr, bool use);
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;
  void Start();
  void Stop();
  void Reset(CStateManager& mgr);
  void SetNewTimeAndCutoff(CStateManager& mgr, float time);
  void HandleNewCutoff(CStateManager& mgr, float cutoff);

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< TUniqueId > mTargets;
  CTimePlaybackManager mTime;
  bool mUseExternalTime;
  NAxal::SFilterSettings mFilter;
};
CHECK_SIZEOF(CSoundFilterModifierGOC, 0xc0);
