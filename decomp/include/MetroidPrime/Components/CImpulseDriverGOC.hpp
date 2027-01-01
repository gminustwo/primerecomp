#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrRealActionPayload;

// A charge between 0 and 100 that impulses drive up and down, and with it phases, animations and sounds.
class CImpulseDriverGOC : public CGameObjectComponent {
  struct SImpulse;

public:
  COMPONENT_CASTS(CImpulseDriverGOC);

  CImpulseDriverGOC(SGOComponentInfo& info);
  ~CImpulseDriverGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryReachedMinCharge(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NegativeImpulse(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearTemporaryMaxCapValue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceMinCharge(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceMaxCharge(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceCharge(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_PositiveImpulse(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryReachedMaxCharge(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTemporaryMaxCapValue(CStateManager& mgr, const CScriptMsg& msg,
                                        const SLdrRealActionPayload& payload);
  void OnAction_KillNegativeImpulse(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisablePassive(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_KillPositiveImpulse(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UnstickFromMax(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PositiveImpulseWithDuration(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrRealActionPayload& payload);
  void OnAction_KillAllImpulses(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NegativeImpulseWithDuration(CStateManager& mgr, const CScriptMsg& msg,
                                            const SLdrRealActionPayload& payload);
  void OnAction_EnablePassive(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  static NScriptMsg::EScriptAction GetPositiveImpulseWithDurationAction();
  static NScriptMsg::EScriptAction GetNegativeImpulseWithDurationAction();
  void ActivatePhaseDrivenObjects(CStateManager& mgr);
  void RebuildScriptDataCache(CStateManager& mgr);
  void ApplyPhase(CStateManager& mgr, float phase);
  void ApplyAnimationRate(CStateManager& mgr, float rate);
  void ApplyAnimationGrid(CStateManager& mgr, float value);
  void UpdateChargeRate(CStateManager& mgr, float dt);
  void UpdateChargeValue(CStateManager& mgr, float dt);
  void SetChargeValueAndNotify(CStateManager& mgr, float charge);
  void SetChargeValue(float charge);
  void CheckConditionThresholds(CStateManager& mgr, float charge);
  void PlaySound(CStateManager& mgr);
  void StopSound(CStateManager& mgr);
  void Reset(CStateManager& mgr);
  void KillImpulse(CStateManager& mgr, SImpulse& impulse, NScriptMsg::EScriptEvent event);
  void KillPositiveImpulse(CStateManager& mgr);
  void KillNegativeImpulse(CStateManager& mgr);
  void SetPositiveImpulseVelocity(float velocity);
  void SetNegativeImpulseVelocity(float velocity);
  void SetPositivePassiveDeceleration(float deceleration);
  void SetNegativePassiveDeceleration(float deceleration);
  void UpdateSound(CStateManager& mgr, float dt);

private:
  struct SImpulse {
    inline SImpulse()
    : mTime(0.f)
    , mVelocity(0.f) {}

    float mTime; // how long it still lasts
    float mVelocity;
  };

  TFrameSignal::slot mThinkSlot;
  float mCharge;
  float mChargeRate;
  float mPhase; // the charge, 0 to 1
  SImpulse mPositiveImpulse;
  SImpulse mNegativeImpulse;
  CPhaseDriverUtil mPhaseDriver;
  rstl::vector< TUniqueId > mRateObjects; // their animations play at the phase's rate
  rstl::vector< TUniqueId > mGridObjects;
  rstl::vector< TUniqueId > mGridKeyframes;
  TUniqueId mSoundPosition;
  bool mPositivePassive; // nothing drives it that way now
  bool mNegativePassive;
  bool mWasActive;
  bool mStuckAtMax;
  bool mDrivingPhases;
  bool mPassiveEnabled;
  float mPositivePassiveDeceleration;
  float mNegativePassiveDeceleration;
  float mSoundTime;
  float mPositiveSoundTime;
  float mNegativeSoundTime;
  rstl::optional_object< float > mTemporaryMax;
  CVector3f mLastSoundPosition;
};
CHECK_SIZEOF(CImpulseDriverGOC, 0x180);
