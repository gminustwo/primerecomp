#pragma once

#include "Kyoto/Audio/CAxalAcousticEffect.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAxalSystem;
struct CAxalAcousticFade;

// One acoustic effect of the world: where it is heard, and what computes it.
class CAxalAcousticsData {
public:
  CAxalAcousticsData(uint id, float returnLevel, const NAxal::SAcousticBounds& bounds,
                     NAxal::EAudioEffectSplineType splineType,
                     const NAxal::SChannelContribution& contribution, NAxal::EEffectProcessor processor);
  ~CAxalAcousticsData();

  bool IsEffectInstalled(NAxal::EEffectType type) const;
  void InstallEffect(CAxalSystem& system, NAxal::EEffectType type, NAxal::EEffectProcessor processor);
  // Those that return bool say whether it worked.
  bool InitEffect(CAxalSystem& system, const NAxal::SAcousticEffectsProperties& properties);
  bool InitChainHead(CAxalSystem& system);
  uint AppendEffect(CAxalSystem& system, const NAxal::SAcousticEffectsProperties& properties); // or how many effects
  void SetEffectMuted(uint index, bool muted);
  void UpdateI3DL2Reverb(uint index, const NAxal::SReverbI3DL2Properties& properties);
  float ReadSoundLevelMeter(uint index);
  void Begin(CAxalSystem& system, float progress);
  void BeginInternal(CAxalSystem& system);
  void FadeOut(CAxalSystem& system);
  void ProcessFadeAndShutdown(CAxalSystem& system, float dt, bool* finished);
  void Update(CAxalSystem& system, bool audible, float level, float progress);
  void SetReturnVolume_dB(CAxalSystem& system, float volume);
  void SetChannelContributions(CAxalSystem& system, const NAxal::SChannelContribution& contribution);
  void ResetReturnLevel(CAxalSystem& system);
  void AuxUpdate();
  void Cancel();
  void End(CAxalSystem& system);
  void Kill(CAxalSystem& system);
  void ShutdownInternal(CAxalSystem& system);
  // False when a voice at that place doesn't get the effect.
  bool AdjustFadeForBounds(const rstl::optional_object< CVector3f >& position, const CTransform4f& listener,
                           CAxalAcousticFade& fade) const;
  // For the curves of the effect: how far the listener is inside.
  float DistanceInside(const CVector3f& listener) const;

  inline uint GetId() const { return mId; }
  inline const NAxal::SChannelContribution& GetChannelContribution() const { return mContribution; }
  inline bool IsFadingIn() const { return mFadeState == kFS_In; }
  inline NAxal::SAcousticBounds& Bounds() { return mBounds; }
  inline void SetCrossfadeShape(const NAxal::SAcousticShape& shape) { mCrossfadeShape = shape; }
  inline void SetCrossfadeSpline(const CMayaSpline& spline) { mCrossfadeSpline = spline; }

private:
  // The names are guesses.
  enum EFadeState : int {
    kFS_In,
    kFS_Out,
    kFS_Ending,
    kFS_Ended,
  };

  NAxal::EEffectType mType;
  NAxal::EEffectProcessor mProcessor; // the one asked for
  float mReturnLevel;
  uint mId;
  NAxal::SAcousticBounds mBounds;
  NAxal::SAcousticShape mCrossfadeShape; // from one side of it to the other the effect comes in
  CMayaSpline mCrossfadeSpline;
  NAxal::SChannelContribution mContribution;
  rstl::single_ptr< IAxalSubMixEffect > mEffect;
  NAxal::EAudioEffectSplineType mSplineType;
  NAxal::EEffectProcessor mInstalledProcessor;
  float mFade;
  float mLastLevel;
  float mProgress;
  EFadeState mFadeState;
};
CHECK_SIZEOF(CAxalAcousticsData, 0x158);
