#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/CTimePlaybackManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericSplineControl.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrConvergenceActionPayload;
struct SLdrRealActionPayload;

class CGenericSplineControlGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CGenericSplineControlGOC);

  CGenericSplineControlGOC(SGOComponentInfo& info);
  ~CGenericSplineControlGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  // It has more virtual functions, not declared yet: SetPhaseER, SetExternallyDrivenER, ResetPhaseER.

  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialTimeAndStop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDeltaTimeScalar(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionBackwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTimeAndUpdate(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_ResetToInitialTime(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDirectionForwards(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UpdatePhase(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetToInitialTimeAndStart(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDeltaTimeScalarConvergence(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrConvergenceActionPayload& payload);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);

  void Think(CStateManager& mgr, float dt);
  void Start();
  void SetDirection(CTimePlaybackManager::EDirection direction);
  void SetTime(CStateManager& mgr, float time);
  void SetDeltaTimeScalar(float scalar);
  float GetSplineValueAtCurrentTime() const;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;

  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;

  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

private:
  // Where on the spline it is. A convergence makes it lag behind.
  class CTimeManager {
  public:
    CTimeManager(const SLdrConvergence& convergence, const CTimePlaybackManager& time);

    CTimePlaybackManager::EResult Update(float dt);
    CTimePlaybackManager::EResult SetTime(float time);
    CTimePlaybackManager::EResult SetPhase(float phase);
    void ResetTimeMgr(const SLdrGenericSplineControl& properties);
    void SetPlaying(bool playing);
    bool GetPlaying() const;
    void SetPlaybackDirection(CTimePlaybackManager::EDirection direction);
    void TogglePlaybackDirection();
    CTimePlaybackManager::EDirection GetPlaybackDirection() const;
    float GetTime() const;
    float GetMinTime() const;
    float GetMaxTime() const;

    // The game inlines these; the names are guesses.
    inline bool HasConvergence() const { return mConvergence.get() != nullptr; }
    inline bool IsExternallyDriven() const { return mExternallyDriven; }
    inline void SetExternallyDriven() { mExternallyDriven = true; }

  private:
    rstl::single_ptr< CConvergence > mConvergence;
    CTimePlaybackManager mTime;
    bool mExternallyDriven;
  };
  enum EWasPlaying { kWP_No, kWP_Yes };

  void ResetTimeMgr();
  void ResetDeltaTimeScalarConvergence();
  void SetDeltaTimeScalarConvergence(const SLdrConvergence& convergence);
  void UpdateThinkStatus();
  void CachePhaseDrivenObjects(CStateManager& mgr);
  void UpdatePhaseResponders(CStateManager& mgr);
  void UpdatePhaseRespondersIfNeeded(CStateManager& mgr);
  void CheckTimeRangeEvents(CStateManager& mgr, float from, float to, CTimePlaybackManager::EResult result);
  void CheckExactTimeEvents(CStateManager& mgr, EWasPlaying wasPlaying, float from,
                            CTimePlaybackManager::EResult result);
  inline bool ShouldThink() const;

  TFrameSignal::slot mThinkSlot;
  CTimeManager mTimeManager;
  float mDeltaTimeScalar;
  rstl::single_ptr< CConvergence > mDeltaTimeScalarConvergence;
  CPhaseDriverUtil mPhaseDriver;
};
CHECK_SIZEOF(CGenericSplineControlGOC, 0x100);
