#include "MetroidPrime/Weapons/CProjectileWeapon.hpp"

#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Particles/CCollisionResponseData.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGroupSceneNode.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "Kyoto/Particles/NParticleUtils.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "Reprimed.hpp"

static const double skFrameTime = 1.0 / 60.0;
static const double skTimeEpsilon = 1.0 / 65536.0;
static const int skForever = 0x1000000;

static const CUnitVector3f skAxisX(1.f, 0.f, 0.f);
static const CUnitVector3f skAxisY(0.f, 1.f, 0.f);
static const CUnitVector3f skAxisZ(0.f, 0.f, 1.f);

// Where its particle systems go. The names are Prime 3's, or guesses.
struct CProjectileWeapon::SChildTransform {
  inline SChildTransform()
  : mGlobal(false)
  , mValid(false)
  , mOrientation(CTransform4f::skIdentity)
  , mLocalOrientation(CTransform4f::skIdentity)
  , mGlobalOrientation(CTransform4f::skIdentity)
  , mUpdateAlways(false)
  , mDestroyParticles(false) {}

  bool mGlobal : 1;
  bool mValid : 1;
  CVector3f mTranslation;
  CTransform4f mOrientation;
  CVector3f mLocalTranslation;
  CTransform4f mLocalOrientation;
  CVector3f mGlobalTranslation;
  CTransform4f mGlobalOrientation;
  CVector3f mVelocity;
  bool mUpdateAlways : 1; // even when no frame went by
  bool mDestroyParticles : 1;
  double mDt;
};

static inline CQuaternion Conjugate(const CQuaternion& q) { return CQuaternion(q.GetScalar(), -q.GetVector()); }

static inline void SetTime(NEvaluator::CVarContext& ctx, int time, int lifetime) {
  NEvaluator::CVarContextTime& system = ctx.mTimes[0];
  system.mTime = time;
  system.mLifetime = lifetime;
  system.mLifetimeReal = lifetime;
  system.UpdateLifetimeTweenValues(time);
}

static inline void SetupParms(CParticleSystemParms& parms, IParticleParent* parent,
                              const rstl::intrusive_ptr< CParticleExternalData >& data, const CVector3f& translation,
                              const CTransform4f& orientation, const CVector3f& scale) {
  parms.mCoords.mTranslation = translation;
  parms.mCoords.mRotation = CQuaternion::FromMatrix(orientation.BuildMatrix3f());
  parms.mCoords.mScale = scale;
}

static rstl::single_ptr< CElementGen >
CreateElementGen(CProjectileWeapon& parent, const TToken< CGenDescription >& description,
                 const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::intrusive_ptr< CParticleExternalData >& data,
                 const CVector3f& translation, const CTransform4f& orientation, const CVector3f& scale, bool x0_6,
                 uint seed, const CObjectId& id) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupParms(parms, &parent, data, translation, orientation, scale);
  parms.x0_6_ = x0_6;
  parms.mExternalData = data;
  parms.mParent = reinterpret_cast< CParticleGen* >(static_cast< IParticleParent* >(&parent)); // whose table starts with these functions as well
  parms.mNoGroupNode = true;
  parms.mSeed = seed;
  parms.mAreaAssetId = id;
  return rstl::single_ptr< CElementGen >(static_cast< CElementGen* >(
      CParticleGen::ConstructNewParticleSystem(scene, TLockedToken< CParticleDescription >(description), parms)));
}

static rstl::single_ptr< CParticleSwoosh >
CreateSwoosh(CProjectileWeapon& parent, const TToken< CSwooshDescription >& description,
             const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::intrusive_ptr< CParticleExternalData >& data,
             const CVector3f& translation, const CTransform4f& orientation, const CVector3f& scale, uint seed,
             const CObjectId& id) {
  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  SetupParms(parms, &parent, data, translation, orientation, scale);
  parms.mExternalData = data;
  parms.mParent = reinterpret_cast< CParticleGen* >(static_cast< IParticleParent* >(&parent));
  parms.mNoGroupNode = true;
  parms.mSeed = seed;
  parms.mAreaAssetId = id;
  return rstl::single_ptr< CParticleSwoosh >(static_cast< CParticleSwoosh* >(
      CParticleGen::ConstructNewParticleSystem(scene, TLockedToken< CParticleDescription >(description), parms)));
}

CProjectileWeapon::CProjectileWeapon(const TToken< CWeaponDescription >& desc,
                                     const rstl::ncrc_ptr< CSceneProxy >& scene,
                                     const rstl::intrusive_ptr< CParticleExternalData >& data,
                                     const IParticleRenderNodeBuilder* builder, uint seed, const CObjectId& id,
                                     const CVector3f& origin, const CTransform4f& orientation,
                                     const CVector3f& worldVelocity, const CVector3f& scale, uint flags,
                                     EProjectileTurnRateEvaluationTime turnRateTime)
: mWeaponDesc(desc)
, mSeed(seed)
, mRandom(seed)
, mTurnRandom(mSeed)
, mInitialOrientation(CQuaternion::FromMatrix(orientation))
, mRelativeOrientation(1.f, CVector3f(0.f, 0.f, 0.f))
, mStartOffset(0.f, 0.f, 0.f)
, mWorldVelocity(worldVelocity)
, mWorldVelocityOffset(0.f, 0.f, 0.f)
, mWorldOffset(origin)
, mPreviousLocalOffset(0.f, 0.f, 0.f)
, mLocalOffset(0.f, 0.f, 0.f)
, mTweenOffset(0.f, 0.f, 0.f)
, mParticleOffset(0.f, 0.f, 0.f)
, mParticleScale(1.f, 1.f, 1.f)
, xc0_(0.f, 0.f, 0.f)
, mScale(scale)
, mVelocity(0.f, 0.f, 0.f)
, mGravity(0.f, 0.f, 0.f)
, mColor(CColor4f16::White())
, mCurTime(0.0)
, mRemainderTime(0.0)
, mMaxTurnRate(0.f)
, mFlags(flags)
, mLifetime(0)
, mFramesThisUpdate(0)
, mCurFrame(0)
, mLastParticleFrame(-1)
, x128_(0)
, mTurnRateTime(turnRateTime)
, x181_1_(false)
, mSREL(false)
, mActive(true)
, mAPSO(false)
, mAP11(false)
, mAP21(false)
, mAS11(false)
, mAS12(false)
, mAS13(false)
, mTCND(false)
, mVMD2(false) {
  SetupRenderProxy(scene, data, builder);
  mSREL = mWeaponDesc->mSREL;
  mVMD2 = mWeaponDesc->mVMD2;
  mAPSO = mWeaponDesc->mAPSO;
  const bool x0_6 = mFlags & 1;

  if (mWeaponDesc->mAPSM.valid()) {
    const TToken< CGenDescription >& child = *mWeaponDesc->mAPSM;
    mAPSMGen = CreateElementGen(*this, child, scene, data, mWorldOffset, mInitialOrientation.BuildTransform4f(), scale,
                                x0_6, GenerateRandomSeedForChildSystem(child.GetObjectTag().GetId()), id);
  }
  if (mWeaponDesc->mAPS2.valid()) {
    const TToken< CGenDescription >& child = *mWeaponDesc->mAPS2;
    mAPS2Gen = CreateElementGen(*this, child, scene, data, mWorldOffset, mInitialOrientation.BuildTransform4f(), scale,
                                x0_6, GenerateRandomSeedForChildSystem(child.GetObjectTag().GetId()), id);
  }
  if (mWeaponDesc->mASW1.valid()) {
    const TToken< CSwooshDescription >& child = *mWeaponDesc->mASW1;
    mSwoosh1 = CreateSwoosh(*this, child, scene, data, mWorldOffset, mInitialOrientation.BuildTransform4f(), scale,
                            GenerateRandomSeedForChildSystem(child.GetObjectTag().GetId()), id);
  }
  if (mWeaponDesc->mASW2.valid()) {
    const TToken< CSwooshDescription >& child = *mWeaponDesc->mASW2;
    mSwoosh2 = CreateSwoosh(*this, child, scene, data, mWorldOffset, mInitialOrientation.BuildTransform4f(), scale,
                            GenerateRandomSeedForChildSystem(child.GetObjectTag().GetId()), id);
  }
  if (mWeaponDesc->mASW3.valid()) {
    const TToken< CSwooshDescription >& child = *mWeaponDesc->mASW3;
    mSwoosh3 = CreateSwoosh(*this, child, scene, data, mWorldOffset, mInitialOrientation.BuildTransform4f(), scale,
                            GenerateRandomSeedForChildSystem(child.GetObjectTag().GetId()), id);
  }

  NEvaluator::CVarContext ctx(nullptr, nullptr, nullptr, mRandom);
  if (mWeaponDesc->mPSLT.get() != nullptr) {
    mWeaponDesc->mPSLT->GetValue(ctx, 0, mLifetime);
  } else {
    mLifetime = skForever;
  }
  SetTime(ctx, 0, mLifetime);
  if (mWeaponDesc->mIVEC.get() != nullptr) {
    mWeaponDesc->mIVEC->GetValue(ctx, 0, mStartOffset);
    mVelocity += mStartOffset;
  }
  if (mWeaponDesc->mIORN.get() != nullptr) {
    CTransform4f turned = CTransform4f::skIdentity;
    CVector3f angles(0.f, 0.f, 0.f);
    mWeaponDesc->mIORN->GetValue(ctx, 0, angles);
    turned.RotateLocalX(CRelAngle::FromDegrees(angles.GetX()));
    turned.RotateLocalY(CRelAngle::FromDegrees(angles.GetY()));
    turned.RotateLocalZ(CRelAngle::FromDegrees(angles.GetZ()));
    SetRelativeOrientation(turned);
  } else if (mWeaponDesc->mINRT.get() != nullptr) {
    CQuaternion turned(1.f, CVector3f(0.f, 0.f, 0.f));
    mWeaponDesc->mINRT->GetValue(ctx, 0, turned);
    SetRelativeOrientation(turned);
  } else {
    SetRelativeOrientation(CTransform4f::skIdentity);
  }
  if (mWeaponDesc->mOHEF.valid()) {
    mModel = *mWeaponDesc->mOHEF;
    mModel->Lock();
  }
  mAP11 = mWeaponDesc->mAP11;
  mAP21 = mWeaponDesc->mAP21;
  mAS11 = mWeaponDesc->mAS11;
  mAS12 = mWeaponDesc->mAS12;
  mAS13 = mWeaponDesc->mAS13;
  mTCND = mWeaponDesc->mTCND;
}

void CProjectileWeapon::SetupRenderProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                         const rstl::intrusive_ptr< CParticleExternalData >& data,
                                         const IParticleRenderNodeBuilder* builder) {
  const CRenderSceneNodeCreateData base;
  mGroupNodeProxy.reset(builder->BuildGroupNode(
      CParticleGroupSceneNodeCreateData(base, TLockedToken< IParticleDescription >(mWeaponDesc)), scene, true));
  mGroupNodeProxy->mHasOwnNode = true;
}

uint CProjectileWeapon::GenerateRandomSeedForChildSystem(const CObjectId& id) const {
  return NParticle::generate_random_seed_for_child_system(mSeed, id, mCurFrame, GetDirectChildSystemCount());
}

void CProjectileWeapon::SetRelativeOrientation(const CTransform4f& xf) {
  SetRelativeOrientation(CQuaternion::FromMatrix(xf));
}

void CProjectileWeapon::SetRelativeOrientation(const CQuaternion& orientation) { mRelativeOrientation = orientation; }

CProjectileWeapon::~CProjectileWeapon() {}

void CProjectileWeapon::InitialUpdate() {
  SChildTransform xf;
  UpdateChildSystems(xf);
}

[[gnu::always_inline]] inline void CProjectileWeapon::UpdateChild(rstl::single_ptr< CElementGen >& gen, const SChildTransform& xf) {
  CElementGen& child = *gen;
  if (xf.mUpdateAlways || mLastParticleFrame != mCurFrame) {
    if (mCurFrame > mLifetime) {
      child.ShutdownEffect();
      child.MPT_EndLifetime();
      if (xf.mDestroyParticles) {
        child.DestroyParticles(CParticleGen::kR_Yes);
      }
    } else {
      SetChildTransform(child, xf);
    }
  }
  child.Update(xf.mDt, NParticle::TUpdateFlags(1));
  if (gen->IsSystemDeletable()) {
    gen.reset();
  }
}

[[gnu::always_inline]] inline void CProjectileWeapon::UpdateChild(rstl::single_ptr< CParticleSwoosh >& swoosh, const SChildTransform& xf) {
  CParticleSwoosh& child = *swoosh;
  if (mLastParticleFrame != mCurFrame) {
    if (mCurFrame > mLifetime) {
      child.SetParticleEmission(false, CParticleGen::kR_Yes);
    } else {
      SetChildTransform(child, xf);
    }
  }
  child.Update(xf.mDt, NParticle::TUpdateFlags(1));
  if (swoosh->IsSystemDeletable()) {
    swoosh.reset();
  }
}

// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] inline void CProjectileWeapon::UpdateChildSystems(SChildTransform& xf) {
  if (mAPSMGen.get() != nullptr || mAPS2Gen.get() != nullptr || mSwoosh1.get() != nullptr ||
      mSwoosh2.get() != nullptr || mSwoosh3.get() != nullptr) {
    if (!xf.mValid) {
      GetChildTransform(xf);
    }
    xf.mDt = skFrameTime;
    if (mAPSMGen.get() != nullptr && !mWeaponDesc->mSPS1) {
      xf.mGlobal = mAP11;
      xf.mDestroyParticles = mWeaponDesc->mDP1C;
      xf.mUpdateAlways = mWeaponDesc->mSPS1;
      UpdateChild(mAPSMGen, xf);
    }
    if (mAPS2Gen.get() != nullptr && !mWeaponDesc->mSPS2) {
      xf.mGlobal = mAP21;
      xf.mDestroyParticles = mWeaponDesc->mDP2C;
      xf.mUpdateAlways = mWeaponDesc->mSPS2;
      UpdateChild(mAPS2Gen, xf);
    }
    if (mSwoosh1.get() != nullptr) {
      xf.mGlobal = mAS11;
      UpdateChild(mSwoosh1, xf);
    }
    if (mSwoosh2.get() != nullptr) {
      xf.mGlobal = mAS12;
      UpdateChild(mSwoosh2, xf);
    }
    if (mSwoosh3.get() != nullptr) {
      xf.mGlobal = mAS13;
      UpdateChild(mSwoosh3, xf);
    }
  }
  mLastParticleFrame = mCurFrame;
  mTransformSet = false;
}

bool CProjectileWeapon::Update(double dt) {
  NEvaluator::CVarContext ctx(nullptr, nullptr, nullptr, mRandom);
  mFramesThisUpdate = 0;
  double actualTime = mCurFrame * skFrameTime;
  const double frames = dt / skFrameTime;
  const double wholeFrames = __builtin_floor(frames + 0.5);
  double useDt = dt;
  if (__builtin_fabs(frames - wholeFrames) < 1.0 / 1024.0) {
    useDt = wholeFrames * skFrameTime;
  }
  if (useDt < 0.0) {
    useDt = 0.0;
  }
  mCurTime += useDt;

  while (actualTime < mCurTime && !(__builtin_fabs(actualTime - mCurTime) < skTimeEpsilon)) {
    if (mCurFrame < mLifetime) {
      SetTime(ctx, mCurFrame, mLifetime);
      UpdatePSTranslationAndOrientation(skFrameTime, ctx);
    }
    ++mCurFrame;
    ++mFramesThisUpdate;
    actualTime += skFrameTime;
  }
  if (__builtin_fabs(actualTime - mCurTime) < skTimeEpsilon) {
    mCurTime = actualTime;
  }
  mWorldVelocityOffset += mWorldVelocity * static_cast< float >(dt);
  const float remainder = static_cast< float >((actualTime - mCurTime) / skFrameTime);
  mRemainderTime = remainder;
  mTweenOffset = (mPreviousLocalOffset - mLocalOffset) * remainder;
  if (mCurFrame < mLifetime) {
    mMaxTurnRate = 0.f;
    if (mWeaponDesc->mTRAT.get() != nullptr) {
      SetTime(ctx, mCurFrame, mLifetime);
      mWeaponDesc->mTRAT->GetValue(ctx, mTurnRateTime == kTR_Start ? 0 : mCurFrame, mMaxTurnRate);
    }
  }
  return false;
}

void CProjectileWeapon::UpdatePSTranslationAndOrientation(double dt, NEvaluator::CVarContext& ctx) {
  if (mLifetime < mCurFrame || !mActive) {
    return;
  }

  mPreviousLocalOffset = mLocalOffset;
  if (mWeaponDesc->mPSVM.get() != nullptr) {
    // The element works on the velocity in the world, unless VMD2 is set.
    CVector3f velocity = mVelocity;
    if (!mVMD2) {
      velocity = mInitialOrientation.Transform(mRelativeOrientation.Transform(velocity));
    }
    mWeaponDesc->mPSVM->GetValue(ctx, mCurFrame, velocity, mLocalOffset);
    if (!mVMD2) {
      velocity = mRelativeOrientation.TransformInv(mInitialOrientation.TransformInv(velocity));
    }
    mVelocity = velocity;
  }
  mLocalOffset += mRelativeOrientation.Transform(mVelocity);
  mVelocity += mGravity * static_cast< float >(dt);

  if (mWeaponDesc->mPSOV.get() != nullptr) {
    CVector3f angles(0.f, 0.f, 0.f);
    mWeaponDesc->mPSOV->GetValue(ctx, mCurFrame, angles);
    CQuaternion orientation = mRelativeOrientation;
    if (angles.GetX() != 0.f) {
      orientation = CQuaternion::Multiply(orientation,
                                          CQuaternion::AxisAngle(skAxisX, CRelAngle::FromDegrees(angles.GetX())));
    }
    if (angles.GetY() != 0.f) {
      orientation = CQuaternion::Multiply(orientation,
                                          CQuaternion::AxisAngle(skAxisY, CRelAngle::FromDegrees(angles.GetY())));
    }
    if (angles.GetZ() != 0.f) {
      orientation = CQuaternion::Multiply(orientation,
                                          CQuaternion::AxisAngle(skAxisZ, CRelAngle::FromDegrees(angles.GetZ())));
    }
    SetRelativeOrientation(orientation);
  } else if (mWeaponDesc->mPSRV.get() != nullptr) {
    CQuaternion turned(1.f, CVector3f(0.f, 0.f, 0.f));
    mWeaponDesc->mPSRV->GetValue(ctx, mCurFrame, turned);
    SetRelativeOrientation(CQuaternion::Multiply(mRelativeOrientation, turned));
  }
  if (mWeaponDesc->mPSCL.get() != nullptr) {
    mWeaponDesc->mPSCL->GetValue(ctx, mCurFrame, mParticleScale);
  }
  if (mWeaponDesc->mPCOL.get() != nullptr) {
    mWeaponDesc->mPCOL->GetValue(ctx, mCurFrame, mColor);
  }
  if (mWeaponDesc->mPOFS.get() != nullptr) {
    mWeaponDesc->mPOFS->GetValue(ctx, mCurFrame, xc0_);
  }
  if (mWeaponDesc->mOFST.get() != nullptr) {
    mWeaponDesc->mOFST->GetValue(ctx, mCurFrame, mParticleOffset);
  }
}

void CProjectileWeapon::UpdateParticleFX() {
  SChildTransform xf;
  xf.mDt = skFrameTime;
  if (mAPSMGen.get() != nullptr && mWeaponDesc->mSPS1) {
    GetChildTransform(xf);
    xf.mGlobal = mAP11;
    xf.mDestroyParticles = mWeaponDesc->mDP1C;
    xf.mUpdateAlways = mWeaponDesc->mSPS1;
    UpdateChild(mAPSMGen, xf);
  }
  if (mAPS2Gen.get() != nullptr && mWeaponDesc->mSPS2) {
    if (!xf.mValid) {
      GetChildTransform(xf);
    }
    xf.mGlobal = mAP21;
    xf.mDestroyParticles = mWeaponDesc->mDP2C;
    xf.mUpdateAlways = mWeaponDesc->mSPS2;
    UpdateChild(mAPS2Gen, xf);
  }
  for (int i = 0; i < mFramesThisUpdate; ++i) {
    UpdateChildSystems(xf);
  }
  if (mGroupNodeProxy->mHasOwnNode) {
    mGroupNodeProxy->mNodes.Clear();
    AddChildSystemsToCollectionRecursive(mGroupNodeProxy);
    mGroupNodeProxy->mHasOwnNode = false;
  }
  const CAABoxOptional bounds = GetBounds();
  mGroupNodeProxy->mBounds = bounds.valid() ? *bounds : CAABox::skZeroBox;
}

[[gnu::noinline, gnu::used]] inline void CProjectileWeapon::GetChildTransform(SChildTransform& xf) const {
  xf.mLocalTranslation = mLocalOffset + mTweenOffset + mRelativeOrientation.Transform(mParticleOffset);
  xf.mLocalOrientation = mRelativeOrientation.BuildTransform4f();
  xf.mGlobalOrientation = mInitialOrientation.BuildTransform4f();
  xf.mGlobalTranslation = mWorldOffset + mWorldVelocityOffset;
  xf.mOrientation = CQuaternion::Multiply(mInitialOrientation, mRelativeOrientation).BuildTransform4f();
  xf.mTranslation = xf.mGlobalTranslation + mInitialOrientation.Transform(xf.mLocalTranslation);
  xf.mVelocity = mVelocity;
  xf.mValid = true;
}

typedef rstl::pair< CParticleGen*, int > SChildDrawOrder;

static inline bool operator<(const SChildDrawOrder& a, const SChildDrawOrder& b) { return a.second < b.second; }

struct SDrawsEarlier {
  inline bool operator()(const SChildDrawOrder& a, const SChildDrawOrder& b) const { return a.second < b.second; }
};

void CProjectileWeapon::AddChildSystemsToCollectionRecursive(
    const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const {
  rstl::reserved_vector< SChildDrawOrder, 5 > children;
  if (mAPSMGen.get() != nullptr) {
    children.push_back(SChildDrawOrder(mAPSMGen.get(), mWeaponDesc->mDOP1));
  }
  if (mAPS2Gen.get() != nullptr) {
    children.push_back(SChildDrawOrder(mAPS2Gen.get(), mWeaponDesc->mDOP2));
  }
  if (mSwoosh1.get() != nullptr) {
    children.push_back(SChildDrawOrder(mSwoosh1.get(), mWeaponDesc->mDOS1));
  }
  if (mSwoosh2.get() != nullptr) {
    children.push_back(SChildDrawOrder(mSwoosh2.get(), mWeaponDesc->mDOS2));
  }
  if (mSwoosh3.get() != nullptr) {
    children.push_back(SChildDrawOrder(mSwoosh3.get(), mWeaponDesc->mDOS3));
  }
  if (!children.empty()) {
    rstl::sort(children.begin(), children.end(), SDrawsEarlier());
    for (const SChildDrawOrder& child : children) {
      child.first->AddChildSystemsToCollectionRecursive(group);
    }
  }
}

static inline bool AccumulateBounds(CAABox& box, const CParticleGen* child) {
  if (child == nullptr) {
    return false;
  }
  const CAABoxOptional bounds = child->GetRenderBounds();
  if (!bounds.valid()) {
    return false;
  }
  box.AccumulateBounds((*bounds).GetMinPoint());
  box.AccumulateBounds((*bounds).GetMaxPoint());
  return true;
}

CAABoxOptional CProjectileWeapon::GetBounds() const {
  CAABox box = CAABox::skInvertedBox;
  bool valid = AccumulateBounds(box, mAPSMGen.get());
  valid |= AccumulateBounds(box, mAPS2Gen.get());
  valid |= AccumulateBounds(box, mSwoosh1.get());
  valid |= AccumulateBounds(box, mSwoosh2.get());
  valid |= AccumulateBounds(box, mSwoosh3.get());
  if (mWeaponDesc->mRWPE) {
    const CVector3f position = GetTranslation();
    const CAABox around(position - CVector3f(2.f, 2.f, 2.f), position + CVector3f(2.f, 2.f, 2.f));
    box.AccumulateBounds(around.GetMinPoint());
    box.AccumulateBounds(around.GetMaxPoint());
    valid = true;
  }
  CAABoxOptional result;
  if (valid) {
    result.Set(box);
  }
  return result;
}

CTransform4f CProjectileWeapon::GetTransformNoTranslation() const {
  return CQuaternion::Multiply(mInitialOrientation, mRelativeOrientation).BuildTransform4f();
}

CVector3f CProjectileWeapon::GetTranslation() const {
  const CVector3f local = mLocalOffset + mTweenOffset + mRelativeOrientation.Transform(mParticleOffset);
  return mInitialOrientation.Transform(local) + mWorldOffset + mWorldVelocityOffset;
}

void CProjectileWeapon::SetOrientation(const CTransform4f& xf) { mInitialOrientation = CQuaternion::FromMatrix(xf); }

void CProjectileWeapon::SetWorldSpaceOrientation(const CTransform4f& xf) {
  mRelativeOrientation = CQuaternion::Multiply(Conjugate(mInitialOrientation), CQuaternion::FromMatrix(xf));
}

void CProjectileWeapon::SetInitialOrientation(const CTransform4f& xf) {
  mInitialOrientation = CQuaternion::FromMatrix(xf);
  mTransformSet = true;
}

void CProjectileWeapon::SetInitialTranslation(const CVector3f& pos) {
  mWorldOffset = pos;
  mTransformSet = true;
}

inline void CProjectileWeapon::SetChildTransform(CElementGen& gen, const SChildTransform& xf) const {
  if (mSREL) {
    gen.MPT_SetGlobalOrientation(xf.mGlobalOrientation);
    if (xf.mGlobal) {
      gen.MPT_SetGlobalTranslation(xf.mTranslation);
    } else {
      gen.MPT_SetGlobalTranslation(xf.mGlobalTranslation);
      gen.MPT_SetTranslation(xf.mLocalTranslation);
    }
    gen.MPT_SetOrientation(xf.mLocalOrientation);
  } else {
    if (xf.mGlobal) {
      gen.MPT_SetGlobalTranslation(xf.mTranslation);
    } else {
      gen.MPT_SetTranslation(xf.mTranslation);
    }
    if (mAPSO) {
      gen.MPT_SetOrientation(xf.mOrientation);
    }
  }
}

[[gnu::noinline, gnu::used]] inline void CProjectileWeapon::SetChildTransform(CParticleSwoosh& swoosh, const SChildTransform& xf) const {
  if (mSREL) {
    swoosh.MPT_SetGlobalOrientation(xf.mGlobalOrientation);
    swoosh.MPT_SetGlobalTranslation(xf.mGlobalTranslation);
    swoosh.MPT_SetSwooshTranslation(xf.mLocalTranslation, mTCND);
    swoosh.MPT_SetSwooshOrientation(xf.mLocalOrientation, mTCND);
  } else {
    if (xf.mGlobal) {
      swoosh.MPT_SetGlobalTranslation(xf.mTranslation);
    } else {
      swoosh.MPT_SetSwooshTranslation(xf.mTranslation, mTCND);
    }
    swoosh.MPT_SetSwooshOrientation(xf.mOrientation, mTCND);
  }
}

void CProjectileWeapon::UpdateChildTransforms() {
  if (!mTransformSet) {
    return;
  }
  SChildTransform xf;
  GetChildTransform(xf);
  if (mAPSMGen.get() != nullptr) {
    xf.mGlobal = mAP11;
    SetChildTransform(*mAPSMGen, xf);
  }
  if (mAPS2Gen.get() != nullptr) {
    xf.mGlobal = mAP21;
    SetChildTransform(*mAPS2Gen, xf);
  }
  if (mSwoosh1.get() != nullptr) {
    xf.mGlobal = mAS11;
    SetChildTransform(*mSwoosh1, xf);
  }
  if (mSwoosh2.get() != nullptr) {
    xf.mGlobal = mAS12;
    SetChildTransform(*mSwoosh2, xf);
  }
  if (mSwoosh3.get() != nullptr) {
    xf.mGlobal = mAS12; // the game's own mistake
    SetChildTransform(*mSwoosh3, xf);
  }
  mTransformSet = false;
}

bool CProjectileWeapon::IsSystemDeletable() const {
  if (mAPSMGen.get() != nullptr && !mAPSMGen->IsSystemDeletable()) {
    return false;
  }
  if (mAPS2Gen.get() != nullptr && !mAPS2Gen->IsSystemDeletable()) {
    return false;
  }
  if (mSwoosh1.get() != nullptr && !mSwoosh1->IsSystemDeletable()) {
    return false;
  }
  if (mSwoosh2.get() != nullptr && !mSwoosh2->IsSystemDeletable()) {
    return false;
  }
  if (mSwoosh3.get() != nullptr && !mSwoosh3->IsSystemDeletable()) {
    return false;
  }
  if (mWeaponDesc->mRWPE && mCurTime < 1.0) {
    return false;
  }
  return !mActive || mCurFrame >= mLifetime;
}

void CProjectileWeapon::Render() const {}

void CProjectileWeapon::RenderParticles(const CStateManager& mgr) const {}

void CProjectileWeapon::DeactivateProjectile() {
  mActive = false;
  if (mAPSMGen.get() != nullptr) {
    mAPSMGen->ShutdownEffect();
    if (mWeaponDesc->mDP1C) {
      mAPSMGen->DestroyParticles(CParticleGen::kR_Yes);
    }
  }
  if (mAPS2Gen.get() != nullptr) {
    mAPS2Gen->ShutdownEffect();
    if (mWeaponDesc->mDP2C) {
      mAPS2Gen->DestroyParticles(CParticleGen::kR_Yes);
    }
  }
  if (mSwoosh1.get() != nullptr) {
    mSwoosh1->ShutdownEffect();
  }
  if (mSwoosh2.get() != nullptr) {
    mSwoosh2->ShutdownEffect();
  }
  if (mSwoosh3.get() != nullptr) {
    mSwoosh3->ShutdownEffect();
  }
}

rstl::optional_object< TLockedToken< CGenDescription > >
CProjectileWeapon::CollisionOccured(EWeaponCollisionResponseTypes type, bool deflected, bool useTarget, bool b,
                                    const CVector3f& pos, const CVector3f& normal, const CVector3f& target, bool x) {
  if (!x) {
    mLocalOffset = mInitialOrientation.TransformInv(pos - mWorldOffset) - mParticleOffset;
    mTweenOffset = CVector3f(0.f, 0.f, 0.f);
    if (deflected) {
      const CVector3f toTarget = target - GetTranslation();
      CTransform4f xf;
      if (useTarget && toTarget.IsNormalizable()) {
        xf = CTransform4f::LookAt(CVector3f::skZeroVector, toTarget.AsNormalized(), CVector3f::skUpVector, 1.9073486e-06f);
      } else {
        const CVector3f forward = GetTransformNoTranslation().GetColumn(2);
        const float along = CVector3f::Dot(forward, normal);
        xf = CTransform4f::LookAt(CVector3f::skZeroVector, forward - normal * (2.f * along), normal, 1.9073486e-06f);
      }
      SetWorldSpaceOrientation(xf);
      return rstl::optional_object< TLockedToken< CGenDescription > >();
    }
    if (!b) {
      DeactivateProjectile();
    }
  }
  if (mWeaponDesc->mCOLR.valid() && mCurFrame >= x128_) {
    return TLockedToken< CCollisionResponseData >(*mWeaponDesc->mCOLR)->GetParticleDescription(type);
  }
  return rstl::optional_object< TLockedToken< CGenDescription > >();
}

rstl::optional_object< TLockedToken< CAudioSoundEffect > >
CProjectileWeapon::GetSoundIdForCollision(EWeaponCollisionResponseTypes type) const {
  if (mWeaponDesc->mCOLR.valid()) {
    return TLockedToken< CCollisionResponseData >(*mWeaponDesc->mCOLR)->GetSoundEffect(type);
  }
  return rstl::optional_object< TLockedToken< CAudioSoundEffect > >();
}

rstl::optional_object< TLockedToken< CDecalDescription > >
CProjectileWeapon::GetDecalForCollision(EWeaponCollisionResponseTypes type) const {
  if (mWeaponDesc->mCOLR.valid()) {
    return TLockedToken< CCollisionResponseData >(*mWeaponDesc->mCOLR)->GetDecalDescription(type);
  }
  return rstl::optional_object< TLockedToken< CDecalDescription > >();
}

float CProjectileWeapon::GetAudibleRangeFromCollisionResponse() const {
  if (mWeaponDesc->mCOLR.valid()) {
    return TLockedToken< CCollisionResponseData >(*mWeaponDesc->mCOLR)->GetAudibleRange();
  }
  return 0.f;
}

float CProjectileWeapon::GetAudibleFallOffFromCollisionResponse() const {
  if (mWeaponDesc->mCOLR.valid()) {
    return TLockedToken< CCollisionResponseData >(*mWeaponDesc->mCOLR)->GetAudibleFallOff();
  }
  return 0.f;
}

float CProjectileWeapon::GetMaxTurnRate() const { return mMaxTurnRate; }

int CProjectileWeapon::GetDirectChildSystemCount() const {
  int count = 0;
  if (mAPSMGen.get() != nullptr) {
    ++count;
  }
  if (mAPS2Gen.get() != nullptr) {
    ++count;
  }
  if (mSwoosh1.get() != nullptr) {
    ++count;
  }
  if (mSwoosh2.get() != nullptr) {
    ++count;
  }
  if (mSwoosh3.get() != nullptr) {
    ++count;
  }
  return count;
}

void CProjectileWeapon::SetVelocity(const CVector3f& velocity) { mVelocity = velocity; }

const CVector3f& CProjectileWeapon::GetVelocity() const { return mVelocity; }

void CProjectileWeapon::SetGravity(const CVector3f& gravity) { mGravity = gravity; }

const CVector3f& CProjectileWeapon::GetGravity() const { return mGravity; }

bool CProjectileWeapon::IsMissileHoming() const { return mWeaponDesc->mHOMG; }

uint CProjectileWeapon::ResType() { return 'WPSM'; }

void CProjectileWeapon::SetWorldTranslationOffset(const CVector3f& offset) {}

float CProjectileWeapon::GetTickTime() { return PORT_TIME_STEP; }

void CProjectileWeapon::SetParticleFxScale(const CVector3f& scale) {
  mScale = scale;
  if (mAPSMGen.get() != nullptr) {
    mAPSMGen->MPT_SetGlobalScale(mScale);
  }
  if (mAPS2Gen.get() != nullptr) {
    mAPS2Gen->MPT_SetGlobalScale(mScale);
  }
  if (mSwoosh1.get() != nullptr) {
    mSwoosh1->MPT_SetGlobalScale(mScale);
  }
  if (mSwoosh2.get() != nullptr) {
    mSwoosh2->MPT_SetGlobalScale(mScale);
  }
  if (mSwoosh3.get() != nullptr) {
    mSwoosh3->MPT_SetGlobalScale(mScale);
  }
}

void CProjectileWeapon::SetMaxLifetime(int frames) {
  if (frames < mLifetime) {
    mLifetime = frames;
  }
  if (mAPSMGen.get() != nullptr) {
    mAPSMGen->SetMaxLifetime(frames);
  }
  if (mAPS2Gen.get() != nullptr) {
    mAPS2Gen->SetMaxLifetime(frames);
  }
  if (mSwoosh1.get() != nullptr) {
    mSwoosh1->SetMaxLifetime(frames);
  }
  if (mSwoosh2.get() != nullptr) {
    mSwoosh2->SetMaxLifetime(frames);
  }
  if (mSwoosh3.get() != nullptr) {
    mSwoosh3->SetMaxLifetime(frames);
  }
}

void CProjectileWeapon::SetParticleEmission(bool emit) {
  CParticleGen* const children[] = {mAPSMGen.get(), mAPS2Gen.get(), mSwoosh1.get(), mSwoosh2.get(), mSwoosh3.get()};
  for (CParticleGen* child : children) {
    if (child != nullptr) {
      child->SetParticleEmission(emit, CParticleGen::kR_Yes);
    }
  }
}

bool CProjectileWeapon::IsCParticleGen() const { return false; }

const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& CProjectileWeapon::GetGroupNodeProxy() const {
  return mGroupNodeProxy;
}

uint CProjectileWeapon::GetResType() const { return 'WPSM'; }

void CProjectileWeapon::RenderParticlesImmediate(const CStateManager& mgr) const {}

IParticleParent* CProjectileWeapon::GetParent() const { return nullptr; }

namespace NQuaternion_Weapon_Stub {
CQuaternion XRotation(const CRelAngle& angle);
CQuaternion YRotation(const CRelAngle& angle);
CQuaternion ZRotation(const CRelAngle& angle);

CQuaternion XRotation(const CRelAngle& angle) { return CQuaternion::AxisAngle(skAxisX, angle); }
CQuaternion YRotation(const CRelAngle& angle) { return CQuaternion::AxisAngle(skAxisY, angle); }
CQuaternion ZRotation(const CRelAngle& angle) { return CQuaternion::AxisAngle(skAxisZ, angle); }
} // namespace NQuaternion_Weapon_Stub
