#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/TReservedAverage.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameArea;

// One of the three effects of a piece of debris: particles or a swoosh, whatever its asset is.
class CScriptDebrisParticleMP1 {
public:
  CScriptDebrisParticleMP1();

  bool Initialize(CStateManager& mgr, const CObjectId& id, CGameArea& area, const CEntityMP1* owner,
                  const CEntityInfoMP1& info, const rstl::intrusive_ptr< CParticleExternalData >& data);
  // True when there IS one, whatever its name says, or when there never was any.
  bool IsNull() const;
  CParticleGen* ParticleGenBase() const;
  CElementGen* ParticleElemGen() const;
  CParticleSwoosh* ParticleSwoosh() const;
  void SetGlobalScale(const CVector3f& scale);
  void SetGlobalTranslation(const CVector3f& translation);
  void SetTranslation(const CVector3f& translation);
  void SetOrientation(const CTransform4f& xf);

private:
  // The names are guesses.
  enum EType { kT_None = -1, kT_ElementGen, kT_Swoosh };

  EType mType;
  rstl::single_ptr< CElementGen > mElementGen;
  rstl::single_ptr< CParticleSwoosh > mSwoosh;
};
CHECK_SIZEOF(CScriptDebrisParticleMP1, 0x18);

class CScriptDebrisMP1 : public CPhysicsActorMP1 {
public:
  enum EOrientationType {
    kOT_NotOriented,
    kOT_AlongVelocity,
    kOT_ToObject,
    kOT_AlongCollisionNormal,
    kOT_AlongVelocityObjectUp // name is a guess
  };
  enum EScaleType : int { kST_NoScale, kST_EndsToZero };

  CScriptDebrisMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                   const CActorParametersMP1& actor, CObjectId particle, const CVector3f& particleScale, float upImpulse,
                   const CVector3f& velocity, const CColor4f& endColor, float mass, float restitution, float duration,
                   EScaleType scaleType, bool unused, bool randomSpin);
  CScriptDebrisMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                   const CActorParametersMP1& actor, float coneAngle, float minSpeed, float maxSpeed, float minSpin,
                   float maxSpin, float minDuration, float maxDuration, float colorInEnd, float colorOutStart,
                   const CColor4f& color, const CColor4f& endColor, float scaleOutStart, const CVector3f& scale,
                   const CVector3f& endScale, const CMayaSpline& scaleSpline, bool useScaleSpline, float restitution,
                   float gravity, const CVector3f& localOffset, CObjectId particle0, const CVector3f& particle0Scale,
                   bool particle0Global, bool particle0Finishes, EOrientationType particle0Orientation,
                   CObjectId particle1, const CVector3f& particle1Scale, bool particle1Global, bool particle1Finishes,
                   EOrientationType particle1Orientation, CObjectId particle2, const CVector3f& particle2Scale,
                   EOrientationType particle2Orientation, bool solid, bool dieOnProjectile, bool noBounce,
                   bool splashes, float splashScale);
  ~CScriptDebrisMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  void FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) override;
  void CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list, CStateManager& mgr) override;

  void SetParticleOrientation(const CStateManager& mgr, CScriptDebrisParticleMP1& particle, EOrientationType type);

private:
  inline void SetModelScale(const CVector3f& scale);

  NEffectUtils::SExternalDataHelper mExternalData;
  CVector3f mVelocity;
  CColor4f mColor;
  CColor4f mEndColor;
  float mUpImpulse;
  float mCurTime;
  float mDuration;
  float mOneOverDuration;
  float mRestitution;
  uchar mScaleType;
  bool mRandomSpin : 1;
  bool mParticle0Global : 1;
  bool mParticle0Finishes : 1; // the debris stays until it has
  bool mParticle1Global : 1;
  bool mParticle1Finishes : 1;
  bool mParticle2Active : 1; // it starts when the time is over
  bool mExtended : 1;
  bool mDieOnProjectile : 1;
  bool mNoBounce : 1;
  bool mSplashes : 1;
  bool mSolid;
  bool mNoProjectiles; // guess: projectiles go through what is solid
  signed char mParticle0Orientation;
  signed char mParticle1Orientation;
  signed char mParticle2Orientation;
  float mConeAngle;
  float mMinSpeed;
  float mMaxSpeed;
  float mMinSpin;
  float mMaxSpin;
  float mMinDuration;
  float mMaxDuration;
  float mColorInEnd; // parts of the duration, 0 to 1
  float mColorOutStart;
  float mScaleOutStart;
  CVector3f mScale;
  CVector3f mEndScale;
  rstl::optional_object< CMayaSpline > mScaleSpline;
  CVector3f mCollisionNormal;
  float mGravity;
  float mSplashScale;
  CScriptDebrisParticleMP1 mParticle0;
  CScriptDebrisParticleMP1 mParticle1;
  CScriptDebrisParticleMP1 mParticle2;
  TReservedAverage< float, 8 > mAverageSpeed;

  friend struct SScriptDebrisMP1Layout;
};
struct SScriptDebrisMP1Layout {
  CHECK_OFFSETOF(CScriptDebrisMP1, mExternalData, 0x3b8);
  CHECK_OFFSETOF(CScriptDebrisMP1, mCurTime, 0x420);
  CHECK_OFFSETOF(CScriptDebrisMP1, mSolid, 0x433);
  CHECK_OFFSETOF(CScriptDebrisMP1, mConeAngle, 0x438);
  CHECK_OFFSETOF(CScriptDebrisMP1, mScaleSpline, 0x478);
  CHECK_OFFSETOF(CScriptDebrisMP1, mParticle0, 0x4c8);
  CHECK_OFFSETOF(CScriptDebrisMP1, mAverageSpeed, 0x510);
};
CHECK_SIZEOF(CScriptDebrisMP1, 0x580);
