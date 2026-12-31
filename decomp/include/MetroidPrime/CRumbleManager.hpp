#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Input/IController.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "rstl/TSignal.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "MetroidPrime/Player/EPlayerIndex.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;
class CVector3f;
class CVibration;

// Makes one controller rumble. The names of the fields are guesses.
class CRumbleManager {
public:
  enum ERumbleEventType : int { kRET_Default, kRET_Stopped, kRET_Changed }; // names are guesses

  // How strong each kind of rumble feels. The names of the fields aren't known.
  struct SSensoryDefinition {
    SSensoryDefinition(const CMayaSpline& a, const CMayaSpline& b, const CMayaSpline& c, const CMayaSpline& d, float e,
                       float f);

    CMayaSpline x0_;
    CMayaSpline x38_;
    CMayaSpline x70_;
    CMayaSpline xa8_;
    float xe0_;
    float xe4_;
  };
  CHECK_SIZEOF(SSensoryDefinition, 0xe8);
  enum ERumbleDefinitionType : int { kRDT_BinaryVibration, kRDT_GlobalBinaryVibration, kRDT_Effect, kRDT_GlobalEffect };
  // The global ones are as strong everywhere, the others weaker with the distance. The names of the fields are guesses.
  struct SAttenuatedBinaryVibrationDefinition {
    inline SAttenuatedBinaryVibrationDefinition(const CObjectId& vibration, const CMayaSpline& highAttenuation,
                                                const CMayaSpline& lowAttenuation)
    : mVibration(vibration), mHighAttenuation(highAttenuation), mLowAttenuation(lowAttenuation) {}

    CObjectId mVibration;
    CMayaSpline mHighAttenuation;
    CMayaSpline mLowAttenuation;
  };
  CHECK_SIZEOF(SAttenuatedBinaryVibrationDefinition, 0x80);
  struct SGlobalBinaryVibrationDefinition { // the name is a guess
    CObjectId mVibration;
  };
  struct SAttenuatedEffectDefinition {
    inline SAttenuatedEffectDefinition(const CMayaSpline& highFrequency, const CMayaSpline& highAmplitude,
                                       const CMayaSpline& lowFrequency, const CMayaSpline& lowAmplitude,
                                       const CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation,
                                       float loopStart, float loopEnd)
    : x0_(highFrequency)
    , x38_(highAmplitude)
    , x70_(lowFrequency)
    , xa8_(lowAmplitude)
    , mHighAttenuation(highAttenuation)
    , mLowAttenuation(lowAttenuation)
    , mLoopStart(loopStart)
    , mLoopEnd(loopEnd) {}
    SAttenuatedEffectDefinition(const SAttenuatedEffectDefinition& other) = default;
    SAttenuatedEffectDefinition(SAttenuatedEffectDefinition&& other);

    CMayaSpline x0_;
    CMayaSpline x38_;
    CMayaSpline x70_;
    CMayaSpline xa8_;
    CMayaSpline mHighAttenuation;
    CMayaSpline mLowAttenuation;
    float mLoopStart;
    float mLoopEnd; // at the end of the longest curve when negative
  };
  CHECK_SIZEOF(SAttenuatedEffectDefinition, 0x158);
  struct SGlobalEffectDefinition {
    // By value, as the game has it.
    inline SGlobalEffectDefinition(CMayaSpline a, CMayaSpline b, CMayaSpline c, CMayaSpline d, CMayaSpline e,
                                   CMayaSpline f, CMayaSpline g, CMayaSpline h, float loopStart, float loopEnd)
    : x0_(a), x38_(b), x70_(c), xa8_(d), xe0_(e), x118_(f), x150_(g), x188_(h), mLoopStart(loopStart), mLoopEnd(loopEnd) {}

    CMayaSpline x0_;
    CMayaSpline x38_;
    CMayaSpline x70_;
    CMayaSpline xa8_;
    CMayaSpline xe0_;
    CMayaSpline x118_;
    CMayaSpline x150_;
    CMayaSpline x188_;
    float mLoopStart;
    float mLoopEnd;
  };
  CHECK_SIZEOF(SGlobalEffectDefinition, 0x1c8);
  // The effects of a level. The names of the fields are guesses.
  struct SRumbleEffectsDefinition {
    rstl::key_value_vector< CDataEnumValue, rstl::pair< ERumbleDefinitionType, int > > mEffects; // where each one is
    rstl::vector< SAttenuatedBinaryVibrationDefinition > mVibrations;
    rstl::vector< SGlobalBinaryVibrationDefinition > mGlobalVibrations;
    rstl::vector< SAttenuatedEffectDefinition > mCurves;
    rstl::vector< SGlobalEffectDefinition > mGlobalCurves;
  };
  CHECK_SIZEOF(SRumbleEffectsDefinition, 0x68);
  enum ERumbleLocationTarget : int { kRLT_Player, kRLT_Camera }; // names are guesses

  explicit CRumbleManager(int controller);
  ~CRumbleManager();

  void HardStop();
  // The Global functions are as strong everywhere, the others weaker with the distance.
  void VibrateGlobal(CStateManager& mgr, CVibration& vibration, IController::EVibrationType type,
                     const NController::SLRAState& left, const NController::SLRAState& right);
  void UpdateGlobalVibration(CStateManager& mgr, CVibration& vibration, const NController::SLRAState& left,
                             const NController::SLRAState& right);
  void Vibrate(CStateManager& mgr, CVibration& vibration, IController::EVibrationType type,
               const CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation, const NController::SLRAState& left,
               const NController::SLRAState& right, const CVector3f& position, ERumbleLocationTarget target);
  void UpdateVibration(CStateManager& mgr, CVibration& vibration, const CMayaSpline& highAttenuation,
                       const CMayaSpline& lowAttenuation, const NController::SLRAState& left,
                       const NController::SLRAState& right, const CVector3f& position, ERumbleLocationTarget target);
  float GetControllerTypeAmplitudeMultiplier() const;
  // False when there is nothing to feel.
  bool CalculateAttenuations(const CStateManager& mgr, const CMayaSpline& highAttenuation,
                             const CMayaSpline& lowAttenuation, const CVector3f& position, ERumbleLocationTarget target,
                             float& leftLow, float& leftHigh, float& rightLow, float& rightHigh);
  void GlobalRumbleSingleFrame(CStateManager& mgr, const NController::SLRAState& left,
                               const NController::SLRAState& right, float strength);
  void RumbleSingleFrame(CStateManager& mgr, float highFrequency, float highAmplitude, float lowFrequency,
                         float lowAmplitude, const CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation,
                         const NController::SLRAState& left, const NController::SLRAState& right,
                         const CVector3f& position, ERumbleLocationTarget target);
  void SetMixModes(IController::EVibrationMixMode first, IController::EVibrationMixMode second);
  void UpdateRumbleState(CStateManager& mgr, float dt);
  void EnterPause();
  void ExitPause();
  void AddSensoryDefinition(float priority, const rstl::rc_ptr< SSensoryDefinition >& definition);
  void RemoveSensoryDefinition(const rstl::rc_ptr< SSensoryDefinition >& definition);
  inline bool IsRumbling() const { return mWasRumbling; }

private:
  inline const SSensoryDefinition* GetSensoryDefinition() const {
    return mSensoryDefinitions.size() != 0 ? mSensoryDefinitions.values().back().get() : nullptr;
  }
  inline void NoteStrength(const NController::SLRAState& left, const NController::SLRAState& right);

  IController* mController;
  int mControllerIndex; // -1 without one
  int xc_;
  int x10_;
  TSignalR< void, const bool > mPauseSignal;
  rstl::key_value_vector< float, rstl::rc_ptr< SSensoryDefinition > > mSensoryDefinitions; // the last one counts
  bool mIsRumbling;
  bool mWasRumbling;
};
CHECK_SIZEOF(CRumbleManager, 0x70);

// The players' rumble managers; without a player (kPI_Invalid) a function is for all of them.
class CRumbleManagerList {
public:
  CRumbleManagerList(CStateManager& mgr);
  ~CRumbleManagerList();

  void GameFlowEventCallback(CStateManager& mgr, NGameFlow::EGameFlowEvents event);
  CRumbleManager* RumbleManager(NPlayerState::EPlayerIndex player);
  const CRumbleManager* GetRumbleManager(NPlayerState::EPlayerIndex player) const;
  void Update(CStateManager& mgr, float dt);
  void HardStop();
  bool IsRumbling(NPlayerState::EPlayerIndex player) const;
  void RemoveSensoryDefinition(NPlayerState::EPlayerIndex player,
                               const rstl::rc_ptr< CRumbleManager::SSensoryDefinition >& definition);
  void AddSensoryDefinition(NPlayerState::EPlayerIndex player, float priority,
                            const rstl::rc_ptr< CRumbleManager::SSensoryDefinition >& definition);
  rstl::single_ptr< ISlot > ConnectRumbleEventCallback(
      TFunctorR< void, CStateManager&, const CRumbleManager::ERumbleEventType, const CDataEnumValue&, const float >
          callback);
  void QueueRumbleEvent(CStateManager& mgr, CRumbleManager::ERumbleEventType type,
                        const CDataEnumValue& effect, float strength);

  rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition > GetRumbleEffectsDefinition() const;
  void AddEffectsDefinition(float priority, const rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition >& definition);
  void RemoveEffectsDefinition(const rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition >& definition);
  void VibrateGlobal(CStateManager& mgr, CVibration& vibration, NPlayerState::EPlayerIndex player,
                     IController::EVibrationType type, const NController::SLRAState& left,
                     const NController::SLRAState& right);
  void Vibrate(CStateManager& mgr, CVibration& vibration, NPlayerState::EPlayerIndex player,
               IController::EVibrationType type, const CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation,
               const NController::SLRAState& left, const NController::SLRAState& right, const CVector3f& position,
               CRumbleManager::ERumbleLocationTarget target);
  void UpdateGlobalVibration(CStateManager& mgr, CVibration& vibration, NPlayerState::EPlayerIndex player,
                             const NController::SLRAState& left, const NController::SLRAState& right);
  void UpdateVibration(CStateManager& mgr, CVibration& vibration, NPlayerState::EPlayerIndex player,
                       const CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation,
                       const NController::SLRAState& left, const NController::SLRAState& right,
                       const CVector3f& position, CRumbleManager::ERumbleLocationTarget target);
  void GlobalRumbleSingleFrame(CStateManager& mgr, NPlayerState::EPlayerIndex player,
                               const NController::SLRAState& left, const NController::SLRAState& right);
  void RumbleSingleFrame(CStateManager& mgr, NPlayerState::EPlayerIndex player, float highFrequency,
                         float highAmplitude, float lowFrequency, float lowAmplitude,
                         const CMayaSpline& highAttenuation, const CMayaSpline& lowAttenuation,
                         const NController::SLRAState& left, const NController::SLRAState& right,
                         const CVector3f& position, CRumbleManager::ERumbleLocationTarget target);

private:
  rstl::reserved_vector< rstl::single_ptr< CRumbleManager >, 1 > mManagers; // by player
  rstl::single_ptr< ISlot > mGameFlowSlot;
  TSignalR< void, CStateManager&, const CRumbleManager::ERumbleEventType, const CDataEnumValue&, const float >
      mRumbleEvent;
  rstl::key_value_vector< float, rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition > >
      mEffectsDefinitions; // the last one counts
};
CHECK_SIZEOF(CRumbleManagerList, 0x68);
