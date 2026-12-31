#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraShakerEnvelope.hpp"
#include "types.h"

struct SLdrCameraShakerData;

// How to shake a camera. The names of the flags and members are guesses.
class CCameraShakerData {
public:
  enum EFlags : uint {
    kF_Positional = 1 << 0, // weaker farther away
    kF_KeepDuration = 1 << 2, // or else as long as the longest curve
    kF_ScaleVolume = 1 << 3,
    kF_SoundEverywhere = 1 << 4,
    kF_InCinematics = 1 << 5,
    kF_AddAttenuation = 1 << 6,
    kF_AtOriginator = 1 << 7,
    kF_AmplitudeOnly = 1 << 8, // the curves are the shake itself
    kF_NoRumble = 1 << 9,
    kF_SoundWhileStrong = 1 << 10,
    kF_OnUserEvent = 1 << 11,
    kF_Rotation = 1 << 12,
  };
  // What a camera gets at one moment.
  struct SShake {
    CVector3f mMotion;
    float mRumble;
  };

  // What an animation's events for shakes are counted from.
  static const int kFirstUserEvent = 1100;

  inline CCameraShakerData()
  : mOwnerId(uint(-1))
  , mFlags(0)
  , mDuration(0.f)
  , mRadius(0.f)
  , mPosition(0.f, 0.f, 0.f)
  , mUserEvent(kFirstUserEvent)
  , mRumbleEmitterId(uint(-1))
  , mSFXId(CObjectId::Invalid())
  , mAreaAssetId(CObjectId::Invalid())
  , mMaxShake(0.f)
  , mSFXFadeTime(0.f)
  , mSFXStartTime(0.f) {}
  CCameraShakerData(const SLdrCameraShakerData& data, const SLdrCameraShakerEnvelope& rumble,
                    const CObjectId& area, TUniqueId owner, TUniqueId rumbleEmitter, const CVector3f& position);
  CCameraShakerData(CCameraShakerData&& other) = default;
  CCameraShakerData& operator=(CCameraShakerData&& other) = default;

  static CCameraShakerData MakeCopy(const CCameraShakerData& from);
  float CalculateMaxShake() const;
  void CalculateSFXTimes();
  float CalculateSFXStartTime(float amplitude) const;
  float CalculateSFXFadeTime(float amplitude) const;
  float EvaluateEnvelope(const SLdrCameraShakerEnvelope& envelope, float time) const;
  SShake EvaluateShake(float time) const;

  // The game inlines these.
  inline bool Is(EFlags flag) const { return (mFlags & flag) != 0; }
  inline TUniqueId GetOwnerId() const { return mOwnerId; }
  inline float GetDuration() const { return mDuration; }
  inline float GetRadius() const { return mRadius; }
  inline const CVector3f& GetPosition() const { return mPosition; }
  inline void SetPosition(const CVector3f& position) { mPosition = position; }
  inline int GetUserEvent() const { return mUserEvent; }
  inline TUniqueId GetRumbleEmitterId() const { return mRumbleEmitterId; }
  inline const CObjectId& GetSFXId() const { return mSFXId; }
  inline const CObjectId& GetAreaAssetId() const { return mAreaAssetId; }
  inline float GetMaxShake() const { return mMaxShake; }
  inline float GetSFXStartTime() const { return mSFXStartTime; }

  static const float skMinimumShakerAmplitudeForAudio;

private:
  TUniqueId mOwnerId;
  uint mFlags;
  float mDuration;
  float mRadius;
  CVector3f mPosition;
  int mUserEvent;
  SLdrCameraShakerEnvelope mShakeX;
  SLdrCameraShakerEnvelope mShakeZ;
  SLdrCameraShakerEnvelope mShakeY;
  SLdrCameraShakerEnvelope mRumble;
  TUniqueId mRumbleEmitterId;
  CObjectId mSFXId;
  CObjectId mAreaAssetId;
  float mMaxShake;
  float mSFXFadeTime;
  float mSFXStartTime;

  friend struct SCameraShakerDataLayout;
};
CHECK_SIZEOF(CCameraShakerData, 0x230);

struct SCameraShakerDataLayout {
  CHECK_OFFSETOF(CCameraShakerData, mUserEvent, 0x1c);
  CHECK_OFFSETOF(CCameraShakerData, mRumbleEmitterId, 0x200);
  CHECK_OFFSETOF(CCameraShakerData, mAreaAssetId, 0x214);
  CHECK_OFFSETOF(CCameraShakerData, mSFXStartTime, 0x22c);
};
