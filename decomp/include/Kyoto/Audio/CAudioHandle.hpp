#pragma once

#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CTransform4f;
class CVector3f;
namespace NAxal {
struct SFilterSettings;
}
namespace NAudioManager {
enum EVolumeCategory : int;
enum EGameState : int;
} // namespace NAudioManager

typedef CValueVersionId< uint, ushort, uint, 7, 25 > TAudioInstanceId; // the name is a guess

// A playing sound, or none. The sound may be over: then the functions do nothing.
class CAudioHandle {
public:
  CAudioHandle();
  explicit CAudioHandle(TAudioInstanceId id);

  static const CAudioHandle& NullHandle();
  void SetNull();
  void Stop();
  void ForceStop();
  bool IsPlaying() const;
  bool IsAllocated() const;
  bool IsStreaming() const;
  void SetDistanceAttenuation(bool attenuated);
  void SetTransform(const CTransform4f& xf);
  void SetTransformWithTimeDelta(const CTransform4f& xf, float dt);
  void SetTransformAndVelocity(const CTransform4f& xf, const CVector3f& velocity);
  void SetPan(float pan);
  void SetPanBend(float bend);
  void SetPanTime(float time);
  void ClearPanTime();
  void SetSurroundSend(float send);
  void SetSurroundPan(float pan);
  void SetSurroundPanBend(float bend);
  void SetSurroundPanTime(float time);
  void ClearSurroundPanTime();
  void SetVolume(float volume);
  void SetPitchBend(float bend);
  void SetPitchShift(float shift);
  void Set3DMinMaxDistance(float min, float max);
  void Set3DMinMaxDistance(float min, float max, float curve);
  void SetFadeOutTime(float time, float curve);
  void SetFadeInTime(float time, float curve);
  void SetPositionInSeconds(float time);
  void SetObstructOnce(bool once);
  void SetSpatialUserFactor(uint factor, float value);
  bool GetMuted() const;
  void SetMuted(bool muted);
  bool IsPaused() const;
  void SetPaused(bool paused);
  bool IsLooped() const;
  const CTransform4f& GetTransform() const;
  bool IsVocal() const;
  float GetVocalPriority() const;
  void SetEmitterRadius(float radius);
  void SetVoiceFilter(const NAxal::SFilterSettings& filter);
  void SetVolumeCategory(NAudioManager::EVolumeCategory category);
  NAudioManager::EVolumeCategory GetVolumeCategory() const;
  void SetGameState(NAudioManager::EGameState state);
  void AdjustSurroundAngleMultiplier(float factor);
  void SetUserCenterChannelUsage(float usage);
  rstl::single_ptr< ISlot > ConnectToRetronome(FRetronomeCallback callback, float offset, ulong events);
  bool HasActiveMetaSamples() const;
  bool HasPendingActivations() const;
  float GetRetronomeTime() const;
  float GetRemainingTime() const;
  void MakeRetronomeMusicForChannel(int channel);
  void MarkAsMusic();
  void MarkAsContinuesThroughPlayerRespawn();
  void SetTransformAndFrameDelta(const CTransform4f& xf, const CVector3f& delta, float dt);

  // The game inlines these; the names are guesses.
  inline bool IsValid() const { return mId.GetRaw() != uint(-1); }
  inline TAudioInstanceId GetId() const { return mId; }
  inline int GetIndex() const { return mId.Value(); }

  // The game inlines it.
  inline bool operator==(const CAudioHandle& other) const { return mId.GetRaw() == other.mId.GetRaw(); }

private:
  TAudioInstanceId mId;
};
CHECK_SIZEOF(CAudioHandle, 4);
