#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

struct SLdrTwk_CameraBob_MP1Typedef;
class CEntityMP1;
class CInputStream;
class CStateManager;

// How the view, the gun and the helmet sway while the player walks, lands or stands still.
class CPlayerCameraBobMP1 : public TOneStatic< CPlayerCameraBobMP1 > {
public:
  enum ECameraBobType { kCBT_Zero, kCBT_One };
  enum ECameraBobState {
    kCBS_Walk,
    kCBS_Orbit,
    kCBS_InAir,
    kCBS_WalkNoBob,
    kCBS_GunFireNoBob,
    kCBS_TurningNoBob,
    kCBS_FreeLookNoBob,
    kCBS_GrappleNoBob,
    kCBS_Unspecified
  };

  CPlayerCameraBobMP1(ECameraBobType type,
                      const CVector2f& extent = CVector2f(kCameraBobExtentX, kCameraBobExtentY),
                      float bobPeriod = kCameraBobPeriod);

  static void ReadTweaks(CInputStream& in);
  static void ReadTweaks(const SLdrTwk_CameraBob_MP1Typedef& from);

  void Update(float dt, CStateManager& mgr, CEntityMP1& entity);
  void UpdateViewWander(float dt, CStateManager& mgr, CEntityMP1& entity);
  CTransform4f CalculateCameraBobTransformation() const;
  const CTransform4f& GetViewWanderTransform() const;
  void SetBobTimeScale(float scale);
  void SetBobMagnitude(float magnitude);
  void CalculateMovingTranslation(float& x, float& y) const;
  float CalculateLandingTranslation() const;
  CTransform4f GetCameraBobTransformation() const;
  CTransform4f GetGunBobTransformation(const CStateManager& mgr) const;
  CVector3f GetHelmetBobTranslation() const;
  void ResetBobStartTime();
  void SetState(ECameraBobState state, CStateManager& mgr, CEntityMP1& entity);
  void InitViewWander(CStateManager& mgr, CEntityMP1& entity);
  void SetPlayerVelocity(const CVector3f& velocity);
  CVector3f CalculateRandomViewWanderPosition(CStateManager& mgr, CEntityMP1& entity);
  float CalculateRandomViewWanderPitch(CStateManager& mgr, CEntityMP1& entity);

  inline CVector3f GetCameraBobTranslation() const { return mCameraBobTransform.GetTranslation(); }
  inline void SetCameraBobTransform(const CTransform4f& xf) { mCameraBobTransform = xf; }
  inline ECameraBobState GetState() const { return mCurState; }
  inline float GetLandingTranslation() const { return mLandingTranslation; }
  inline float GetLastLandingTranslation() const { return mLastLandingTranslation; }
  inline float GetViewWanderMagnitude() const { return mWanderMagnitude; }

  static inline float GetCameraBobExtentX() { return kCameraBobExtentX; }
  static inline float GetCameraBobExtentY() { return kCameraBobExtentY; }
  static inline float GetCameraBobPeriod() { return kCameraBobPeriod; }
  static inline float GetOrbitBobScale() { return kOrbitBobScale; }
  static inline float GetMaxOrbitBobScale() { return kMaxOrbitBobScale; }
  static inline float GetSlowSpeedPeriodScale() { return kSlowSpeedPeriodScale; }

private:
  static float kCameraBobExtentX;
  static float kCameraBobExtentY;
  static float kCameraBobPeriod;
  static float kOrbitBobScale;
  static float kMaxOrbitBobScale;
  static float kSlowSpeedPeriodScale;
  static float kTargetMagnitudeTrackingRate;
  static float kLandingBobSpringConstant;
  static float kPeakNegativeVerticalSpeedForHeavyLanding;
  static float kMaxNegativeVerticalSpeedConsidered;
  static float kHeavyLandingBobSpringConstant;
  static float kHeavyLandingHelmetBobSpringConstant;
  static float kViewWanderRadius;
  static float kViewWanderSpeedMin;
  static float kViewWanderSpeedMax;
  static float kViewWanderRollVariation;
  static float kGunBobMagnitude;
  static float kHelmetBobMagnitude;
  static float kHeavyLandingViewDip;
  static float kLandingBobDamping;
  static float kHeavyLandingBobDamping;
  static float kHeavyLandingHelmetBobDamping;

  ECameraBobType mType;
  CVector2f mExtent;
  float mBobPeriod;
  float mTargetBobMagnitude;
  float mBobMagnitude;
  float mBobTimeScale;
  float mBobTime;
  ECameraBobState mOldState;
  ECameraBobState mCurState;
  bool mApplyLandingTrans;
  bool mHardLand;
  CTransform4f mCameraBobTransform;
  CVector3f mPlayerVelocity;
  float mPlayerPeakFallVel;
  float mLandingVelocity;
  float mLandingTranslation;
  float mLastLandingTranslation;
  float mCamVelocity;
  float mCamTranslation;
  rstl::reserved_vector< CVector3f, 4 > mWanderPoints;
  rstl::reserved_vector< float, 4 > mWanderPitches;
  float mWanderTime;
  float mViewWanderSpeed;
  int mWanderIndex;
  CTransform4f mViewWanderXf;
  float mWanderMagnitude;
  float mTargetWanderMagnitude;
};
CHECK_SIZEOF(CPlayerCameraBobMP1, 0x10c);
