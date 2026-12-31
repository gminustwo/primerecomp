#include "MetroidPrime/ScriptObjects/CScriptDebrisMP1.hpp"

#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CCollisionInfoMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"

static constexpr CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

CScriptDebrisParticleMP1::CScriptDebrisParticleMP1() : mType(kT_None) {}

bool CScriptDebrisParticleMP1::Initialize(CStateManager& mgr, const CObjectId& id, CGameArea& area,
                                          const CEntityMP1* owner, const CEntityInfoMP1& info,
                                          const rstl::intrusive_ptr< CParticleExternalData >& data) {
  if (id == CObjectId::Invalid()) {
    return false;
  }
  const CObjectId areaId = area.GetAssetId();
  const rstl::ncrc_ptr< CSceneProxy >& scene = owner->GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy();
  switch (gpResourceFactory->GetTypeById(id)) {
  case 'GENP': {
    TToken< CGenDescription > desc = NParticleUtilsMP1::build_gen_description(id, areaId);
    mElementGen.reset(NParticleUtilsMP1::elementgen_build(scene, TLockedToken< CGenDescription >(desc),
                                                          NParticleUtilsMP1::build_params(mgr, area, &info, data)));
    mType = kT_ElementGen;
    return true;
  }
  case 'SWSH': {
    TToken< CSwooshDescription > desc = NParticleUtilsMP1::build_swoosh_description(id, areaId);
    mSwoosh.reset(NParticleUtilsMP1::swoosh_build(TLockedToken< CSwooshDescription >(desc), scene,
                                                  NParticleUtilsMP1::build_params(mgr, area, &info, data)));
    mType = kT_Swoosh;
    return true;
  }
  default:
    return false;
  }
}

bool CScriptDebrisParticleMP1::IsNull() const {
  switch (mType) {
  case kT_ElementGen:
    return mElementGen.get() != nullptr;
  case kT_Swoosh:
    return mSwoosh.get() != nullptr;
  default:
    return true;
  }
}

CParticleGen* CScriptDebrisParticleMP1::ParticleGenBase() const {
  switch (mType) {
  case kT_ElementGen:
    return mElementGen.get();
  case kT_Swoosh:
    return mSwoosh.get();
  default:
    return nullptr;
  }
}

CElementGen* CScriptDebrisParticleMP1::ParticleElemGen() const {
  return mType == kT_ElementGen ? mElementGen.get() : nullptr;
}

CParticleSwoosh* CScriptDebrisParticleMP1::ParticleSwoosh() const {
  return mType == kT_Swoosh ? mSwoosh.get() : nullptr;
}

void CScriptDebrisParticleMP1::SetGlobalScale(const CVector3f& scale) {
  if (mType == kT_ElementGen) {
    NParticleUtilsMP1::elementgen_set_global_scale(*mElementGen, scale);
  } else if (mType == kT_Swoosh) {
    mSwoosh->MPT_SetGlobalScale(scale);
  }
}

void CScriptDebrisParticleMP1::SetGlobalTranslation(const CVector3f& translation) {
  if (mType == kT_ElementGen) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mElementGen, translation);
  } else if (mType == kT_Swoosh) {
    mSwoosh->MPT_SetGlobalTranslation(translation);
  }
}

void CScriptDebrisParticleMP1::SetTranslation(const CVector3f& translation) {
  if (mType == kT_ElementGen) {
    NParticleUtilsMP1::elementgen_set_translation(*mElementGen, translation);
  } else if (mType == kT_Swoosh) {
    mSwoosh->MPT_SetTranslation(translation);
  }
}

void CScriptDebrisParticleMP1::SetOrientation(const CTransform4f& xf) {
  if (mType == kT_ElementGen) {
    NParticleUtilsMP1::elementgen_set_orientation(*mElementGen, xf);
  } else if (mType == kT_Swoosh) {
    mSwoosh->MPT_SetOrientation(xf);
  }
}

CScriptDebrisMP1::CScriptDebrisMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                                   const CModelDataMP1& model, const CActorParametersMP1& actor, CObjectId particle,
                                   const CVector3f& particleScale, float upImpulse, const CVector3f& velocity,
                                   const CColor4f& endColor, float mass, float restitution, float duration,
                                   EScaleType scaleType, bool, bool randomSpin)
: CPhysicsActorMP1(info, xf, model, CMaterialListMP1(kMT_Solid, kMT_Debris), model.GetBounds(xf.GetRotation()),
                   SMoverData(mass), actor, 0.3f, 0.1f)
, mExternalData(mgr)
, mVelocity(velocity)
, mColor(1.f, 0.5f, 0.5f, 1.f)
, mEndColor(endColor)
, mUpImpulse(upImpulse)
, mCurTime(0.f)
, mDuration(duration >= 0.f ? duration : 0.5f)
, mOneOverDuration(1.f / mDuration)
, mRestitution(restitution)
, mScaleType(scaleType)
, mRandomSpin(randomSpin)
, mParticle0Global(false)
, mParticle0Finishes(false)
, mParticle1Global(false)
, mParticle1Finishes(false)
, mParticle2Active(false)
, mExtended(false)
, mDieOnProjectile(false)
, mNoBounce(false)
, mSplashes(false)
, mSolid(true)
, mNoProjectiles(true)
, mParticle0Orientation(kOT_NotOriented)
, mParticle1Orientation(kOT_NotOriented)
, mParticle2Orientation(kOT_NotOriented)
, mConeAngle(0.f)
, mMinSpeed(0.f)
, mMaxSpeed(0.f)
, mMinSpin(0.f)
, mMaxSpin(0.f)
, mMinDuration(0.f)
, mMaxDuration(0.f)
, mColorInEnd(0.f)
, mColorOutStart(0.f)
, mScaleOutStart(0.f)
, mScale(model.GetScale())
, mEndScale(scaleType == kST_NoScale      ? model.GetScale()
            : scaleType == kST_EndsToZero ? CVector3f(0.f, 0.f, 0.f)
                                          : CVector3f(5.f, 5.f, 5.f))
, mCollisionNormal(CVector3f::skZeroVector)
, mGravity(kGravityAccel)
, mSplashScale(0.3f)
, mAverageSpeed(2.f) {
  SetDoTargetDistanceTest(false);
  SetCallTouch(false);
  SetUseInSortedLists(false);
  if (gpResourceFactory->GetTypeById(particle) != '----') {
    CGameArea& area = *info.GetOwner()->EntityGOC()->GetArea();
    if (mParticle0.Initialize(mgr, particle, area, this, info, mExternalData.mData)) {
      mParticle0.SetGlobalScale(particleScale);
    }
  }
}

CScriptDebrisMP1::CScriptDebrisMP1(
    CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
    const CActorParametersMP1& actor, float coneAngle, float minSpeed, float maxSpeed, float minSpin, float maxSpin,
    float minDuration, float maxDuration, float colorInEnd, float colorOutStart, const CColor4f& color,
    const CColor4f& endColor, float scaleOutStart, const CVector3f& scale, const CVector3f& endScale,
    const CMayaSpline& scaleSpline, bool useScaleSpline, float restitution, float gravity, const CVector3f& localOffset,
    CObjectId particle0, const CVector3f& particle0Scale, bool particle0Global, bool particle0Finishes,
    EOrientationType particle0Orientation, CObjectId particle1, const CVector3f& particle1Scale, bool particle1Global,
    bool particle1Finishes, EOrientationType particle1Orientation, CObjectId particle2, const CVector3f& particle2Scale,
    EOrientationType particle2Orientation, bool solid, bool dieOnProjectile, bool noBounce, bool splashes,
    float splashScale)
: CPhysicsActorMP1(info, xf, model, CMaterialListMP1(kMT_Solid, kMT_Debris),
                   model.HasModel() ? model.GetBounds(xf.GetRotation())
                                    : CAABox(CVector3f(-0.5f, -0.5f, -0.5f), CVector3f(0.5f, 0.5f, 0.5f)),
                   SMoverData(1.f), actor, 0.3f, 0.1f)
, mExternalData(mgr)
, mVelocity(0.f, 0.f, 0.f)
, mColor(color)
, mEndColor(endColor)
, mUpImpulse(0.f)
, mCurTime(0.f)
, mDuration(0.f)
, mOneOverDuration(0.f)
, mRestitution(restitution)
, mScaleType(kST_NoScale)
, mRandomSpin(false)
, mParticle0Global(particle0Global)
, mParticle0Finishes(particle0Finishes)
, mParticle1Global(particle1Global)
, mParticle1Finishes(particle1Finishes)
, mParticle2Active(false)
, mExtended(true)
, mDieOnProjectile(dieOnProjectile)
, mNoBounce(noBounce)
, mSplashes(splashes)
, mSolid(solid)
, mNoProjectiles(false)
, mParticle0Orientation(particle0Orientation)
, mParticle1Orientation(particle1Orientation)
, mParticle2Orientation(particle2Orientation)
, mConeAngle(coneAngle)
, mMinSpeed(minSpeed)
, mMaxSpeed(maxSpeed)
, mMinSpin(minSpin)
, mMaxSpin(maxSpin)
, mMinDuration(minDuration)
, mMaxDuration(maxDuration)
, mColorInEnd(colorInEnd / 100.f)
, mColorOutStart(colorOutStart / 100.f)
, mScaleOutStart(scaleOutStart / 100.f)
, mScale(scale)
, mEndScale(CVector3f::ByElementMultiply(scale, endScale))
, mCollisionNormal(CVector3f::skZeroVector)
, mGravity(gravity)
, mSplashScale(splashScale)
, mAverageSpeed(2.f) {
  if (useScaleSpline) {
    mScaleSpline = scaleSpline;
  }
  CGameArea& area = *info.GetOwner()->EntityGOC()->GetArea();
  SetCallTouch(mDieOnProjectile || mSplashes);
  SetUseInSortedLists(mDieOnProjectile);
  SetTranslation(GetTranslation() + GetTransform().Rotate(localOffset));
  if (gpResourceFactory->GetTypeById(particle0) != '----') {
    if (mParticle0.Initialize(mgr, particle0, area, this, info, mExternalData.mData)) {
      mParticle0.SetGlobalScale(particle0Scale);
    }
  }
  if (gpResourceFactory->GetTypeById(particle1) != '----') {
    if (mParticle1.Initialize(mgr, particle1, area, this, info, mExternalData.mData)) {
      mParticle1.SetGlobalScale(particle1Scale);
    }
  }
  if (gpResourceFactory->GetTypeById(particle2) != '----') {
    if (mParticle2.Initialize(mgr, particle2, area, this, info, mExternalData.mData)) {
      mParticle2.SetGlobalScale(particle2Scale);
    }
  }
}

CScriptDebrisMP1::~CScriptDebrisMP1() {}

inline void CScriptDebrisMP1::SetModelScale(const CVector3f& scale) {
  CModelDataMP1& model = *ModelData();
  if (!close_enough(CScale3f(scale), model.GetScale3f(), 0.0001f)) {
    model.SetScale(scale);
  }
}

void CScriptDebrisMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  mCurTime = CMath::FastMin(mCurTime + dt, mDuration);
  const bool over = mCurTime >= mDuration;
  bool done = over;

  if (CParticleGen* const gen = mParticle0.ParticleGenBase()) {
    if (over) {
      gen->SetParticleEmission(false, CParticleGen::kR_Yes);
    } else {
      if (mParticle0Global) {
        mParticle0.SetGlobalTranslation(GetTranslation());
      } else {
        mParticle0.SetTranslation(GetTranslation());
      }
      SetParticleOrientation(mgr, mParticle0, EOrientationType(mParticle0Orientation));
    }
    if (mParticle0Finishes) {
      done = gen->IsSystemDeletable() && over;
    }
    if (mCurTime < mDuration || mParticle0Finishes) {
      gen->Update(dt, NParticle::TUpdateFlags(1));
    }
  }

  if (CParticleGen* const gen = mParticle1.ParticleGenBase()) {
    if (mCurTime >= mDuration) {
      gen->SetParticleEmission(false, CParticleGen::kR_Yes);
    } else {
      if (mParticle1Global) {
        mParticle1.SetGlobalTranslation(GetTranslation());
      } else {
        mParticle1.SetTranslation(GetTranslation());
      }
      SetParticleOrientation(mgr, mParticle1, EOrientationType(mParticle1Orientation));
    }
    if (mParticle1Finishes) {
      done &= gen->IsSystemDeletable();
    }
    if (mCurTime < mDuration || mParticle1Finishes) {
      gen->Update(dt, NParticle::TUpdateFlags(1));
    }
  }

  if (CParticleGen* const gen = mParticle2.ParticleGenBase()) {
    if (mCurTime >= mDuration && !mParticle2Active) {
      mParticle2.SetGlobalTranslation(GetTranslation());
      SetParticleOrientation(mgr, mParticle2, EOrientationType(mParticle2Orientation));
      mParticle2Active = true;
    }
    if (mParticle2Active) {
      gen->Update(dt, NParticle::TUpdateFlags(1));
      done &= gen->IsSystemDeletable();
    }
  }

  if (HasModelData()) {
    if (mScaleSpline.valid()) {
      const float scale = mScaleSpline->EvaluateAt(mCurTime, nullptr);
      if (scale >= 0.001f) {
        SetModelScale(mScale * scale);
      } else {
        ModelData()->SetScale(CVector3f(0.f, 0.f, 0.f));
      }
    } else {
      const float t = mCurTime / mDuration > mScaleOutStart
                          ? (mCurTime - mDuration * mScaleOutStart) / (mDuration * (1.f - mScaleOutStart))
                          : 0.f;
      SetModelScale(mScale * (1.f - t) + mEndScale * t);
    }
  }
  if (mCurTime >= mDuration) {
    SetConstantForceWR(mgr, CVector3f::skZeroVector);
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeExclude(
                               CMaterialListMP1(kMT_Debris, kMT_Character, kMT_Player, kMT_Projectile)));
    if (done) {
      GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
      return;
    }
  }
  if (GetPhysicsActive()) {
    mAverageSpeed.push_front(GetSpeed(mgr));
    if (*mAverageSpeed.GetAverage() < 0.1f) {
      SetPhysicsActive(mgr, false);
    }
  }
}

void CScriptDebrisMP1::SetParticleOrientation(const CStateManager& mgr, CScriptDebrisParticleMP1& particle,
                                              EOrientationType type) {
  switch (type) {
  case kOT_AlongVelocity:
    if (GetVelocityWR(mgr).IsNormalizable()) {
      const CVector3f front = GetVelocityWR(mgr).AsNormalized();
      const CVector3f up =
          __builtin_fabsf(front.GetY()) < 0.99f ? CVector3f::skUpVector : CVector3f::skForwardVector;
      particle.SetOrientation(CTransform4f::LookAt(CVector3f::skZeroVector, front, up, 1.9073486e-06f));
    }
    break;
  case kOT_ToObject:
    particle.SetOrientation(GetTransform().GetRotation());
    break;
  case kOT_AlongCollisionNormal: {
    const CVector3f front = mCollisionNormal.MagSquared() == 0.f ? CVector3f::skUpVector : mCollisionNormal;
    particle.SetOrientation(
        CTransform4f::LookAt(CVector3f::skZeroVector, front,
                             __builtin_fabsf(CVector3f::Dot(CVector3f::skUpVector, front)) > 0.99f
                                 ? CVector3f::skRightVector
                                 : CVector3f::skUpVector,
                             1.9073486e-06f));
    break;
  }
  case kOT_AlongVelocityObjectUp:
    if (GetVelocityWR(mgr).IsNormalizable()) {
      const CVector3f front = GetVelocityWR(mgr).AsNormalized();
      particle.SetOrientation(CTransform4f::LookAt(CVector3f::skZeroVector, front, GetTransform().GetColumn(2),
                                                   1.9073486e-06f));
    } else {
      particle.SetOrientation(GetTransform().GetRotation());
    }
    break;
  default:
    break;
  }
}

void CScriptDebrisMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (!mDieOnProjectile || TCastToPtr< CGameProjectileMP1 >(other) == nullptr) {
    return;
  }
  SendScriptMsgs(kSS_Dead, mgr, kSM_None);
  SetCallTouch(false);
  SetUseInSortedLists(false);
  mDieOnProjectile = false;
  if (mParticle2.IsNull()) {
    GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
    return;
  }
  if (!mParticle2Active) {
    mDuration = mCurTime;
    SetVelocityWR(mgr, CVector3f::skZeroVector);
  }
  RemoveMaterial(kMT_Scannable, mgr);
}

rstl::optional_object< CAABox > CScriptDebrisMP1::GetTouchBounds() const {
  if (mDieOnProjectile || mSplashes) {
    return GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

// -1 to 1
static inline float RandomSigned(CGameArea& area) { return float(short(area.Random().Next() % 32767)) * (2.f / 32767.f) - 1.f; }

// As long as from min to max, within the cone around the y axis.
static inline CVector3f RandomInCone(CEntityMP1& entity, float angle, float min, float max) {
  const float length = min + (max - min) * entity.Area()->Random().Float();
  const float front = 1.f - (1.f - CMath::FastCosR(angle * 0.008726646f)) * entity.Area()->Random().Float();
  const float side = length * FastSqrtF(CMath::FastMax(0.f, 1.f - front * front));
  const float turn = entity.Area()->Random().Float() * (2.f * CMath::skPi);
  const float cosine = CMath::FastCosR(turn);
  const float sine = CMath::FastSinR(turn);
  return CVector3f(side * -cosine, length * front, sine * side);
}

void CScriptDebrisMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    SetMovementType(mgr, kMT_Stepped);
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    if (!mSolid) {
      SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                 CMaterialListMP1(),
                                 CMaterialListMP1(kMT_Debris, kMT_Character, kMT_Player, kMT_Projectile, kMT_Solid)));
    } else if (mNoProjectiles) {
      SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                 CMaterialListMP1(kMT_Solid),
                                 CMaterialListMP1(kMT_Debris, kMT_Character, kMT_Player, kMT_Projectile)));
    } else {
      SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                 CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_Debris, kMT_Character, kMT_Player)));
    }
    break;

  case kSM_Activate:
    if (!mExtended) {
      const float mass = GetMass(mgr);
      const float x = mass * mVelocity.GetX() * RandomSigned(*Area());
      const float z = mass * mVelocity.GetZ() * RandomSigned(*Area());
      const float y = mUpImpulse + mass * mVelocity.GetY() * __builtin_fabsf(RandomSigned(*Area()));
      const CVector3f impulse = GetTransform().GetColumn(1) + CVector3f(x, y, z);
      CAxisAngle spin(CVector3f::skZeroVector);
      if (mRandomSpin) {
        if (Area()->Random().Next() % 100 < 50) {
          const float spinX = RandomSigned(*Area());
          const float spinZ = RandomSigned(*Area());
          const float spinY = RandomSigned(*Area());
          spin = CAxisAngle(CVector3f(spinX * -45.f, spinY * 35.f, spinZ * 15.f));
        } else {
          spin = CAxisAngle(CVector3f::skZeroVector);
        }
      }
      ApplyImpulseWR(mgr, impulse, spin);
    } else {
      const CVector3f impulse = RandomInCone(*this, mConeAngle, mMinSpeed, mMaxSpeed);
      const CAxisAngle spin(RandomInCone(*this, 360.f, mMinSpin, mMaxSpin));
      ApplyImpulseOR(mgr, impulse, spin);
      const float min = mMinDuration;
      const float max = mMaxDuration;
      mDuration = min + (max - min) * Area()->Random().Float();
    }
    if (CParticleGen* const gen = mParticle0.ParticleGenBase()) {
      gen->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
    if (CParticleGen* const gen = mParticle1.ParticleGenBase()) {
      gen->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
    if (HasModelData() && mScaleSpline.valid()) {
      const float scale = mScaleSpline->EvaluateAt(mCurTime, nullptr);
      if (scale >= 0.001f) {
        SetModelScale(mScale * scale);
      } else {
        ModelData()->SetScale(CVector3f(0.f, 0.f, 0.f));
      }
    }
    break;

  case kSM_OnFloor:
    if (!mNoBounce) {
      const CPhysicsObject* const object = GetPhysicsObject(mgr);
      if (object != nullptr && !object->GetState().GetLastCollisionInfo().GetImpacts().empty()) {
        const CUnitVector3f& normal = object->GetState()
                                          .GetLastCollisionInfo()
                                          .GetImpacts()[0]
                                          .GetOtherContact(GetOwnerGOC()->GetUniqueId())
                                          .GetNormal();
        const CVector3f before = normal * CVector3f::Dot(normal, GetPreviousMomentumWR(mgr));
        const CVector3f into = normal * CVector3f::Dot(normal, GetMomentumWR(mgr));
        const CVector3f along = GetMomentumWR(mgr) - into;
        const CVector3f impulse = before * -mRestitution - into - along * 0.2f;
        const CAxisAngle spin(GetAngularMomentumWR(mgr) * -mRestitution);
        ApplyImpulseWR(mgr, impulse, spin);
      }
    }
    break;

  default:
    break;
  }
  CPhysicsActorMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_InitializedInArea) {
    SetConstantForceWR(mgr, CVector3f(0.f, GetMass(mgr) * -mGravity, 0.f));
  }
}

void CScriptDebrisMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  CActorMP1::PreRender(mgr, planes);
  const float part = mCurTime / mDuration;
  float t = 0.f;
  if (part < mColorInEnd) {
    if (mColorInEnd > 0.f) {
      t = 1.f - mCurTime / (mDuration * mColorInEnd);
    }
  } else if (part > mColorOutStart) {
    t = (mCurTime - mDuration * mColorOutStart) / (mDuration * (1.f - mColorOutStart));
  }
  t = CMath::FastMin(CMath::FastMax(0.f, t), 1.f);
  const CColor4f color = CColor4f::Lerp(skWhite, mEndColor, t);
  if (color.GetAlpha() < 1.f) {
    SetModelFlags(CModelFlagsMPT::AlphaBlended(color).DepthCompareUpdate(true, false));
  } else {
    SetModelFlags(CModelFlagsMPT::ColorModulate(color).DepthCompareUpdate(true, true));
  }
}

void CScriptDebrisMP1::Render(const CStateManager& mgr) const { CActorMP1::Render(mgr); }

void CScriptDebrisMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CParticleGen* const gen = mParticle0.ParticleGenBase()) {
    if (mCurTime < mDuration || mParticle0Finishes) {
      logic.AddParticleGen(*gen, 0.f);
    }
  }
  if (const CParticleGen* const gen = mParticle1.ParticleGenBase()) {
    if (mCurTime < mDuration || mParticle1Finishes) {
      logic.AddParticleGen(*gen, 0.f);
    }
  }
  if (mParticle2Active && !mParticle2.IsNull()) {
    logic.AddParticleGen(*mParticle2.ParticleGenBase(), 0.f);
  }
  if (HasModelData() && mCurTime < mDuration) {
    CActorMP1::AddToRenderer(planes, mgr);
  }
}

void CScriptDebrisMP1::CollidedWith(const TUniqueId&, const CCollisionInfoListMP1& list, CStateManager& mgr) {
  if (list.GetCount() == 0) {
    return;
  }
  if (mNoBounce) {
    mDuration = mCurTime;
    SetVelocityWR(mgr, CVector3f::skZeroVector);
  }
  mCollisionNormal = list.GetItem(0).GetNormalLeft();
}

void CScriptDebrisMP1::FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) {
  if (state != kFS_EnteredFluid || !mSplashes) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float x = GetTransform().Get(0, 3);
  const float z = GetTransform().Get(2, 3);
  const CVector3f pos(x, water.GetTriggerBoundsWR().GetMaxPoint().GetY(), z);
  logic.GetFluidPlaneManager()->CreateSplash(GetUniqueId(), mgr, water, pos, mSplashScale, true, true);
  CFluidPlaneMP1& plane = water.FluidPlane();
  const TUniqueId id = GetUniqueId();
  const float mass = GetMass(mgr);
  const CVector3f& velocity = GetVelocityWR(mgr);
  plane.CreateRipple(id, pos, mass, velocity, water, mgr,
                     CPlane(static_cast< const CUnitVector3f& >(CVector3f::skUpVector),
                            water.GetTriggerBoundsWR().GetMaxPoint().GetY()));
}
