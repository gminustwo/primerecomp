#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CInputStream;
class CStateManager;

namespace NCameraShakeDataMP1 {
// The names are guesses: along which axis the whole camera moves instead of the three shakes.
enum ECameraShakerOverrideType {
  kOT_Invalid = -1,
  kOT_None,
  kOT_Vertical,
  kOT_Horizontal,
  kOT_Forward,
};
enum ECameraShakerRotationOverrideDirection {
  kROD_FromPosition,
  kROD_Forward,
  kROD_Backward,
  kROD_Left,
  kROD_Right,
};
} // namespace NCameraShakeDataMP1

// How strong something is over time: it rises, stays, and falls.
class CCameraShakeEnvelope {
public:
  CCameraShakeEnvelope(uint flags, float attackTime, float sustainTime, float duration,
                       float magnitude);

  static CCameraShakeEnvelope NoMotion();
  void Update(float curTime);
  float GetValue() const;

  inline float GetMagnitude() const { return mMagnitude; }

private:
  uint mFlags; // 1: always the full magnitude
  float mValue;
  float mMagnitude;
  float mAttackTime;
  float mSustainTime;
  float mDuration;
};
CHECK_SIZEOF(CCameraShakeEnvelope, 0x18);

class CCameraShakeAxisData {
public:
  CCameraShakeAxisData(uint flags, const CCameraShakeEnvelope& am, const CCameraShakeEnvelope& fm);
  virtual ~CCameraShakeAxisData() {}

  static CCameraShakeAxisData NoMotion();
  void UpdateMotion(float curTime, float duration, float distAtt);

  inline float GetValue() const { return mValue; }
  inline bool IsModulated() const { return (mUseModulation & 1) != 0; }
  inline float GetAmplitude() const { return mAM.GetValue(); }
  inline float GetSeverity() const { return mFM.GetValue(); }
  inline float GetMagnitude() const { return mAM.GetMagnitude(); }

private:
  uint mUseModulation;
  CCameraShakeEnvelope mAM;
  CCameraShakeEnvelope mFM;
  float mValue;
};
CHECK_SIZEOF(CCameraShakeAxisData, 0x40);

class CCameraShakeDataMP1 {
public:
  // The overrides are new in Remastered; below zero they are not used.
  CCameraShakeDataMP1(uint flags, float duration, const CVector3f& sfxPos, float sfxDist,
                      const CCameraShakeAxisData& shakerX, const CCameraShakeAxisData& shakerY,
                      const CCameraShakeAxisData& shakerZ,
                      NCameraShakeDataMP1::ECameraShakerOverrideType overrideType,
                      NCameraShakeDataMP1::ECameraShakerRotationOverrideDirection rotationDirection,
                      float overrideDuration, float overrideDistance, float overrideMagnitude,
                      float oscillationMagnitude, float oscillationPeriod, float x100, float x104,
                      float x108);
  ~CCameraShakeDataMP1();

  static CCameraShakeDataMP1 CreateNoOverrideShakeData(uint flags, float duration,
                                                       const CVector3f& sfxPos, float sfxDist,
                                                       const CCameraShakeAxisData& shakerX,
                                                       const CCameraShakeAxisData& shakerY,
                                                       const CCameraShakeAxisData& shakerZ);
  static CCameraShakeDataMP1
  CreateFromData(const CCameraShakeAxisData& shakerX, const CCameraShakeAxisData& shakerY,
                 const CCameraShakeAxisData& shakerZ, float duration, bool useDistance,
                 float sfxDist, float overrideDuration, float overrideDistance, bool useOverride,
                 NCameraShakeDataMP1::ECameraShakerOverrideType overrideType,
                 float overrideMagnitude, float oscillationMagnitude, float oscillationPeriod,
                 bool useRotation, float x100, float x104, float x108,
                 NCameraShakeDataMP1::ECameraShakerRotationOverrideDirection rotationDirection);
  static CCameraShakeDataMP1 UseOldCameraShakeScriptData(CInputStream& in);
  static CCameraShakeDataMP1 EatOldCameraShakerData(CInputStream& in);

  static CCameraShakeDataMP1 SoftHorizShake(float duration, float magnitude);
  static CCameraShakeDataMP1 SoftVertShake(float duration, float magnitude);
  static CCameraShakeDataMP1 SoftBothAxesShake(float duration, float magnitude);
  static CCameraShakeDataMP1 HardHorizShake(float duration, float magnitude);
  static CCameraShakeDataMP1 HardVertShake(float duration, float magnitude);
  static CCameraShakeDataMP1 HardBothAxesShake(float duration, float magnitude);
  static CCameraShakeDataMP1 SoftHorizShakeDistance(float duration, float magnitude, float distance,
                                                    CVector3f pos);
  static CCameraShakeDataMP1 SoftVertShakeDistance(float duration, float magnitude, float distance,
                                                   CVector3f pos);
  static CCameraShakeDataMP1 HardHorizShakeDistance(float duration, float magnitude, float distance,
                                                    CVector3f pos);
  static CCameraShakeDataMP1 HardVertShakeDistance(float duration, float magnitude, float distance,
                                                   CVector3f pos);
  static CCameraShakeDataMP1 VerticalOverrideShake(float duration);

  void SetAttenuation(float distance, CVector3f pos);
  void SetTranslation(const CVector3f& pos);
  void Update(float dt, CStateManager& mgr);
  void ResetTime();
  bool Finished() const;
  float GetDuration() const;
  CVector3f GeneratePoint() const;
  float GetAttenuatedMagnitude() const;
  bool IsSingleDirection() const;
  float GetMaxAmplitude() const;
  float GetMaxSeverity() const;

  inline void SetId(int id) { mShakerId = id; }
  inline int GetId() const { return mShakerId; }
  inline float GetCurTime() const { return mCurTime; }
  inline uint GetFlags() const { return mFlags; }
  inline const CVector3f& GetSfxPos() const { return mSfxPos; }
  inline bool HasOverride() const { return (mFlags & kF_UseOverride) != 0; }
  inline bool HasRotation() const { return (mFlags & kF_UseRotation) != 0; }
  inline NCameraShakeDataMP1::ECameraShakerRotationOverrideDirection GetRotationDirection() const {
    return mRotationDirection;
  }
  inline float Get_x100() const { return x100_; }
  inline float Get_x104() const { return x104_; }
  inline float Get_x108() const { return x108_; }
  inline void SetSfx(const CAudioHandle& sfx) { mSfx = sfx; }

  static CCameraShakeDataMP1 skSoftRecoil;
  static CCameraShakeDataMP1 skHardRecoil;

private:
  enum {
    kF_UseDistance = 1,         // weaker away from the place
    kF_UseOverrideDistance = 2, // the same, measured from the camera in cinematics
    kF_UseOverride = 4,
    kF_UseRotation = 8,
  };

  float mDuration;
  float mCurTime;
  CCameraShakeAxisData mShakerX;
  CCameraShakeAxisData mShakerY;
  CCameraShakeAxisData mShakerZ;
  int mShakerId;
  uint mFlags;
  CVector3f mSfxPos;
  float mSfxDist;
  // From here on new in Remastered; the names are guesses.
  float mDistanceScale;
  NCameraShakeDataMP1::ECameraShakerOverrideType mOverrideType;
  NCameraShakeDataMP1::ECameraShakerRotationOverrideDirection mRotationDirection;
  float mOverrideDuration;
  float mOverrideDistance;
  float mOverrideMagnitude;
  float mOscillationMagnitude;
  float mOscillationPeriod;
  float x100_;
  float x104_;
  float x108_;
  CAudioHandle mSfx;

  friend struct SCameraShakeDataLayout;
};

struct SCameraShakeDataLayout {
  CHECK_OFFSETOF(CCameraShakeDataMP1, mShakerId, 0xc8);
  CHECK_OFFSETOF(CCameraShakeDataMP1, mDistanceScale, 0xe0);
  CHECK_OFFSETOF(CCameraShakeDataMP1, mSfx, 0x10c);
};
CHECK_SIZEOF(CCameraShakeDataMP1, 0x110);
