#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "rstl/pair.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputStream;

// What every creature has of its own.
class CPatternedInfoMP1 {
public:
  CPatternedInfoMP1(CInputStream& in, uint pcount);
  CPatternedInfoMP1(float mass, float speed, float turnSpeed, float detectionRange,
                    float detectionHeightRange, float detectionAngle, float minAttackRange,
                    float maxAttackRange, float averageAttackTime, float attackTimeVariation,
                    float leashRadius, float playerLeashRadius, float playerLeashTime,
                    const CDamageInfoMP1& contactDamage, float damageWaitTime,
                    const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                    float halfExtent, float height, const CVector3f& bodyOrigin, bool x151,
                    float stepUpHeight, float xDamage, float frozenXDamage, float xDamageDelay,
                    const CObjectId& deathSfx, const CObjectId& acs, const rstl::string& character,
                    const rstl::string& defaultAnim, bool active, const CObjectId& stateMachine,
                    float intoFreezeDur, float outOfFreezeDur, float freezeDur, int pathfindingIndex,
                    const CVector3f& particle1Scale, const CObjectId& particle1,
                    const CObjectId& electric, const CVector3f& particle2Scale,
                    const CObjectId& particle2, const CObjectId& iceShatterSfx,
                    const rstl::string& x1d0, bool x1e8, bool x1e9, float shadowStrength, bool x152,
                    bool x153, bool x154);
  CPatternedInfoMP1(const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                    CObjectId stateMachine);

  static rstl::pair< bool, uint > HasCorrectParameterCount(CInputStream& in, const char* name);

  inline float GetTurnSpeed() const { return mTurnSpeed; }
  inline float GetDetectionHeightRange() const { return mDetectionHeightRange; }
  inline const CHealthInfoMP1& GetHealthInfo() const { return mHealthInfo; }
  inline const CDamageVulnerabilityMP1& GetDamageVulnerability() const {
    return mDamageVulnerability;
  }
  inline const float& GetHalfExtent() const { return mHalfExtent; }
  inline const float& GetHeight() const { return mHeight; }
  inline CVector3f GetBodyOrigin() const { return mBodyOrigin; }
  inline CAnimationParametersMP1& GetAnimationParameters() { return mAnimParams; }
  inline const CAnimationParametersMP1& GetAnimationParameters() const { return mAnimParams; }
  inline int GetPathfindingIndex() const { return mPathfindingIndex; }
  inline bool GetActive() const { return mActive; }
  inline bool AllowsOffMeshPathEndpoints() const { return x1e8_; } // for flyers
  inline void SetActive(bool active) { mActive = active; }

private:
  static const uint kMinCorrectParameterCount;
  static const uint kMaxCorrectParameterCount;

  float mMass;
  float mSpeed;
  float mTurnSpeed;
  float mDetectionRange;
  float mDetectionHeightRange;
  float mDetectionAngle;
  float mMinAttackRange;
  float mMaxAttackRange;
  float mAverageAttackTime;
  float mAttackTimeVariation;
  float mLeashRadius;
  float mPlayerLeashRadius;
  float mPlayerLeashTime;
  CDamageInfoMP1 mContactDamageInfo;
  float mDamageWaitTime;
  CHealthInfoMP1 mHealthInfo;
  CDamageVulnerabilityMP1 mDamageVulnerability;
  float mHalfExtent;
  float mHeight;
  CVector3f mBodyOrigin;
  float mStepUpHeight;
  float mXDamage;
  float mFrozenXDamage;
  float mXDamageDelay;
  CObjectId mDeathSfx;
  CAnimationParametersMP1 mAnimParams;
  bool mActive;
  bool x151_; // the bools without a name, the text and the shadow's strength are new in Remastered
  bool x152_;
  bool x153_;
  bool x154_;
  CObjectId mStateMachineId;
  float mIntoFreezeDur;
  float mOutOfFreezeDur;
  float mFreezeDur;
  int mPathfindingIndex;
  CVector3f mParticle1Scale;
  CObjectId mParticle1;
  CObjectId mElectric;
  CVector3f mParticle2Scale;
  CObjectId mParticle2;
  CObjectId mIceShatterSfx;
  rstl::string x1d0_;
  bool x1e8_;
  bool x1e9_;
  float mShadowStrength; // NSimpleShadow's by default

  friend class CPatternedMP1;
  friend struct SPatternedInfoLayout;
};

struct SPatternedInfoLayout {
  CHECK_OFFSETOF(CPatternedInfoMP1, mContactDamageInfo, 0x34);
  CHECK_OFFSETOF(CPatternedInfoMP1, mHealthInfo, 0x68);
  CHECK_OFFSETOF(CPatternedInfoMP1, mHalfExtent, 0xdc);
  CHECK_OFFSETOF(CPatternedInfoMP1, mAnimParams, 0x110);
  CHECK_OFFSETOF(CPatternedInfoMP1, mStateMachineId, 0x158);
  CHECK_OFFSETOF(CPatternedInfoMP1, mParticle1, 0x184);
  CHECK_OFFSETOF(CPatternedInfoMP1, x1d0_, 0x1d0);
  CHECK_OFFSETOF(CPatternedInfoMP1, mShadowStrength, 0x1ec);
};
CHECK_SIZEOF(CPatternedInfoMP1, 0x1f0);
