#pragma once

#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CScannableGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScannableGOC);

  CScannableGOC(SGOComponentInfo& info);
  ~CScannableGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ResetScanningTime(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ResetForGeneration_SharedWithAreaEntitiesLoaded(CStateManager& mgr);
  void SetPhaseResponderValue(CStateManager& mgr, float phase);
  void CompleteScanning(CStateManager& mgr);
  void AllowRenderScanningVisuals(const CStateManager& mgr, bool allow);
  void StartScanning(CStateManager& mgr);
  void InterruptScanning(CStateManager& mgr);
  void AdvanceScanning(CStateManager& mgr, float dt);
  bool IsResetting() const;
  bool IsAttemptingScan() const;
  bool IsScanning() const;
  bool IsScanningCompleted() const;

private:
  // The names of the values are guesses.
  enum EScanState {
    kSS_Resetting,
    kSS_Idle,
    kSS_Scanning,
    kSS_Interrupted,
    kSS_Completed,
    kSS_CompletedInterrupted,
    kSS_ScanningAgain
  };

  inline void SetPhase(CStateManager& mgr, float phase);
  inline void SetRenderVisuals(bool on) { mRenderVisuals = mRenderCompletedVisuals = on; }

  CPhaseDriverUtil mPhaseUtil;
  EScanState mState;
  float mTimeLeft;
  float mPhase;
  bool mRenderVisuals;
  bool mRenderCompletedVisuals;
};
CHECK_SIZEOF(CScannableGOC, 0xc0);
