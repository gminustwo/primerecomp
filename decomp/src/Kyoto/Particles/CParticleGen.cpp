#include "Kyoto/Particles/CParticleGen.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CAudioEventInstanceData.hpp"
#include "Kyoto/Particles/CComponentInstance.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleEventKeyframeData.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CParticleTransform.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "Kyoto/Particles/NParticleUtils.hpp"

// By the number of the state manager.
static CTransform4f sCameraTransforms[7] = {CTransform4f::skIdentity, CTransform4f::skIdentity,
                                            CTransform4f::skIdentity, CTransform4f::skIdentity,
                                            CTransform4f::skIdentity, CTransform4f::skIdentity,
                                            CTransform4f::skIdentity};
static CVector3f sDominantLightDirections[7] = {CVector3f::skDownVector, CVector3f::skDownVector,
                                                CVector3f::skDownVector, CVector3f::skDownVector,
                                                CVector3f::skDownVector, CVector3f::skDownVector,
                                                CVector3f::skDownVector};
static float sInverseExposures[2] = {1.f, 1.f};
static float sGPUAvailability = 1.f;
static int sAliveCount;
static uint sDrawFlags;
static uint sDrawMask;
static CParticleGen::TConstructElectric2 sConstructElectric2;
static NHardwareContext::EMode sHardwareMode = NHardwareContext::EMode(-1);

CParticleGen::CParticleGen(const rstl::ncrc_ptr< CSceneProxy >& scene,
                           const TLockedToken< CParticleDescription >& description, uint resType,
                           const CParticleSystemParms& parms)
: mDescription(description)
, mResType(resType)
, mSeed(parms.mSeed)
, mRandom(parms.mSeed)
, mTime(0)
, mTimeLeft(0.0)
, mVarCount(0)
, mExternalData(parms.mExternalData)
, mParent(parms.mParent)
, mVarContext(nullptr)
, mModulationColor(reinterpret_cast< const CColor4i& >(parms.mModulationColor))
, mUpdateTimeOffset(description->mUpdateTimeOffset)
, mShutdownMode(parms.mShutdownMode != NParticle::kSM_Default ? parms.mShutdownMode : description->mShutdownMode)
, mShutdownTimer(-1)
, xa0_0_(false)
, xa0_1_(false)
, mDeletable(false)
, mEmit(parms.mEmit)
, mEnabled(parms.mEnabled)
, mMirrored(parms.x0_3_)
, mUsesGroupNode(false)
, mNoGroupNode(parms.mNoGroupNode)
, mFogMode(mDescription->mFogMode)
, xa1_1_(true)
, mHasParticleVars(false)
, mHasParticleVarUpdates(false)
, mNeedsInit(true)
, mDrawFlags(0)
, mOwnerId(parms.mOwnerId)
, mAreaAssetId(parms.mAreaAssetId)
, mRenderNode(nullptr)
, mLighting(parms.mLighting) {
  __atomic_fetch_add(&sAliveCount, 1, __ATOMIC_ACQ_REL);

  if (mDescription->mSystemVars.get() != nullptr) {
    mVarCount = mDescription->mSystemVars->GetVarCount();
    if (mVarCount * int(sizeof(float)) > 0) {
      mVars.set(TParticlePooledPtr< float >::Alloc(mVarCount * int(sizeof(float))));
    }
    GetVar< CQuaternion >(mDescription->mExternalRotation) = parms.mCoords.GetRotation();
    GetVar< CVector3f >(mDescription->mExternalScale) = parms.mCoords.GetScale();
    GetVar< CVector3f >(mDescription->mExternalTranslation) = parms.mCoords.GetTranslation();
    GetVar< CColor4f16 >(mDescription->mExternalColor) = parms.mColor;
  }
  if (mDescription->mVariables.get() != nullptr) {
    rstl::memory_array< float > vars(mVars.get(), mVarCount);
    mParticleVariables.Init(mDescription->mVariables.get(), vars);
  }

  if (mDescription->mType == NParticle::kPT_Element) {
    if (static_cast< const CGenDescription* >(*mDescription)->mParticle.mPrimitiveType == NParticle::kPrT_Light) {
      return;
    }
  } else if (mDescription->mType == NParticle::kPT_Transform) {
    return;
  }
  SetupRenderProxies(scene, parms);
}

void CParticleGen::SetExternalCoords(const CCoords& coords) {
  GetVar< CQuaternion >(mDescription->mExternalRotation) = coords.GetRotation();
  GetVar< CVector3f >(mDescription->mExternalScale) = coords.GetScale();
  GetVar< CVector3f >(mDescription->mExternalTranslation) = coords.GetTranslation();
}

void CParticleGen::SetupRenderProxies(const rstl::ncrc_ptr< CSceneProxy >& scene, const CParticleSystemParms& parms) {
  if (parms.mParent != nullptr) {
    mGroupNode = parms.mParent->GetGroupNodeProxy();
  }
  const CParticleDescription* const description = *mDescription;
  if (description->x6b_1_) {
    mGroupNode = rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >();
  }

  const CRenderSceneNodeCreateData base;
  CParticleSceneNodeCreateData data(base, mDescription, parms.mLighting, NParticleSceneNode::TCreateFlags());
  if (description->mHasVisibilityQuery) {
    const NParticleSceneNode::CVisibilityQueryDesc query(description->mVisibilityQueryDesc[0],
                                                         description->mVisibilityQueryDesc[1]);
    data.mVisibilityQuery = query;
  }
  if (!mNoGroupNode && description->mUsesGroupNode) {
    mUsesGroupNode = true;
    CParticleGroupSceneNodeProxy* const group = parms.mNodeBuilder->BuildGroupNode(
        CParticleGroupSceneNodeCreateData(base, TLockedToken< IParticleDescription >(mDescription)), scene, true);
    mGroupNode = NSceneNodeProxy::make_scene_node_proxy_ptr(group);
  }

  const bool isEmpty = description->mType == NParticle::kPT_Element
                           ? static_cast< const CGenDescription* >(description)->mParticle.mHasNoParticles
                           : description->mType == NParticle::kPT_Electric;
  if (mGroupNode.get() != nullptr) {
    if (!isEmpty) {
      data.mFlags.Set(NParticleSceneNode::kCF_Grouped, true);
      mNode = NSceneNodeProxy::make_scene_node_proxy_ptr(parms.mNodeBuilder->BuildNode(data, scene, true));
    }
    mRenderNode = mGroupNode.get();
    mGroupNode->mHasOwnNode = true;
  } else if (!isEmpty) {
    mNode = NSceneNodeProxy::make_scene_node_proxy_ptr(parms.mNodeBuilder->BuildNode(data, scene, true));
    mRenderNode = mNode.get();
  }
  if (mRenderNode != nullptr) {
    mRenderNode->SetActive(mEnabled);
  }
}

CParticleGen::~CParticleGen() {
  DestroyEffect();
  mExternalData = rstl::intrusive_ptr< CParticleExternalData >();
  __atomic_fetch_sub(&sAliveCount, 1, __ATOMIC_ACQ_REL);
  ReleaseNodeProxies();
}

void CParticleGen::ReleaseNodeProxies() {
  if (mGroupNode.get() != nullptr && mNode.get() != nullptr && mNode->GetNode().get() != nullptr) {
    mGroupNode->mNodes.RemoveNodeHandle(mNode->GetNode());
  }
  mGroupNode = rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >();
  mNode = rstl::ncrc_ptr< CParticleSceneNodeProxy >();
}

void CParticleGen::OnDelete() { ReleaseNodeProxies(); }

void CParticleGen::InitAdditionalEval() {
  mHasParticleVars = false;
  mHasParticleVarUpdates = false;
  if (mDescription->mParticleVars.get() != nullptr) {
    mHasParticleVars = true;
    if (mDescription->mParticleVars->GetVarCount() != 0) {
      mHasParticleVarUpdates = true;
    }
  }
}

void CParticleGen::Initialize() { __atomic_store_n(&sAliveCount, 0, __ATOMIC_RELEASE); }

void CParticleGen::DestroyEffect() {
  while (mChildren.size() != 0) {
    delete mChildren.pop_back();
  }
  while (mComponents.size() != 0) {
    delete mComponents.pop_back();
  }
  while (mAudioEvents.size() != 0) {
    delete mAudioEvents.pop_back();
  }
}

void CParticleGen::DestroyParticles(ERecursive recursive) {
  const int count = mChildren.size();
  for (int i = 0; i < count; ++i) {
    mChildren[i]->DestroyParticles(kR_Yes);
  }
}

void CParticleGen::SetHardwareMode(NHardwareContext::EMode mode) { sHardwareMode = mode; }
NHardwareContext::EMode CParticleGen::GetHardwareMode() { return sHardwareMode; }

const CObjectId& CParticleGen::GetAssetId() const { return mDescription.GetObjectTag().GetId(); }
const CObjectId& CParticleGen::GetRequesterId() const { return mDescription.GetObjectTag().GetRequester(); }

bool CParticleGen::IsSystemDeletable() const {
  const int count = mChildren.size();
  for (int i = 0; i < count; ++i) {
    if (!mChildren[i]->IsSystemDeletable()) {
      return false;
    }
  }
  return true;
}

bool CParticleGen::ShouldRender() const {
  for (int i = 0; i < mChildren.size(); ++i) {
    if (mChildren[i]->ShouldRender()) {
      return true;
    }
  }
  return false;
}

bool CParticleGen::SetParticleEmission(bool emit, ERecursive recursive) {
  mEmit = emit;
  if (recursive == kR_Yes) {
    const int count = mChildren.size();
    for (int i = 0; i < count; ++i) {
      mChildren[i]->SetParticleEmission(emit, kR_Yes);
    }
  }
  return true;
}

bool CParticleGen::ShutdownEffect() {
  if (!mDescription->mShutdownTime.mHasId) {
    DoShutdownBehavior(NParticle::kSM_Default);
  } else if (mShutdownTimer == -1) {
    mShutdownTimer = GetVar< int >(mDescription->mShutdownTime);
  }
  return true;
}

bool CParticleGen::ResumeEffect() {
  if (mDescription->mShutDownInstantly) {
    mShutdownTimer = -1;
    return SetParticleEmission(true, kR_Yes);
  }
  DoResumeBehavior();
  return true;
}

void CParticleGen::ShutdownEffectInstantlyWithRecursiveOverride(NParticle::EShutdownMode mode) {
  DoShutdownBehavior(mode);
}

void CParticleGen::ResetSystemTimeRecursive() {
  mTime = 0;
  mTimeLeft = 0.0;
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    (*it)->ResetSystemTimeRecursive();
  }
}

bool CParticleGen::SetModulationColor(const CColor4i& color, bool recursive) {
  mModulationColor = color;
  const int count = mChildren.size();
  if (count > 0 && recursive) {
    for (int i = 0; i < count; ++i) {
      mChildren[i]->SetModulationColor(color, true);
    }
  }
  return true;
}

bool CParticleGen::HasAnyParticlesRecursive() const {
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    if ((*it)->HasAnyParticlesRecursive()) {
      return true;
    }
  }
  return false;
}

int CParticleGen::GetSystemCount() const {
  int total = 1;
  const int count = mChildren.size();
  for (int i = 0; i < count; ++i) {
    total += mChildren[i]->GetSystemCount();
  }
  return total;
}

bool CParticleGen::ForceParticleCreation(int count, bool recursive) {
  if (!recursive) {
    return false;
  }
  int created = 0;
  const int children = mChildren.size();
  for (int i = 0; i < children; ++i) {
    created += mChildren[i]->ForceParticleCreation(count, true);
  }
  return created != 0;
}

bool CParticleGen::EnableSystem(bool enable) {
  if (mRenderNode != nullptr) {
    mRenderNode->SetActive(GetSystemEnabled());
  }
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    (*it)->EnableSystem(enable);
  }
  return true;
}

void CParticleGen::UpdateEnabledStateForRenderComponents() {
  if (mRenderNode != nullptr) {
    mRenderNode->SetActive(GetSystemEnabled());
  }
}

void CParticleGen::EnableSystemDueToSleepDistance(bool enable) {
  if (mRenderNode != nullptr) {
    mRenderNode->SetActive(GetSystemEnabled());
  }
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    (*it)->EnableSystemDueToSleepDistance(enable);
  }
}

bool CParticleGen::EnableSystemLights(bool enable) {
  bool changed = false;
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    changed |= (*it)->EnableSystemLights(enable);
  }
  return changed;
}

CAABoxOptional CParticleGen::GetLightInfluenceBounds() const { return CAABoxOptional(); }

void CParticleGen::EnableSystemNonParticleRenderComponents(bool enable) {
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    (*it)->EnableSystemNonParticleRenderComponents(enable);
  }
}

CParticleGen* CParticleGen::ConstructNewParticleSystem(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                       const TLockedToken< CParticleDescription >& description,
                                                       const CParticleSystemParms& parms) {
  switch (description->mType) {
  case NParticle::kPT_Element: {
    const TLockedToken< CGenDescription > element(description);
    return new CElementGen(scene, element, parms);
  }
  case NParticle::kPT_Swoosh: {
    const TLockedToken< CSwooshDescription > swoosh(description);
    return new CParticleSwoosh(scene, swoosh, parms, 0);
  }
  case NParticle::kPT_Electric: {
    const TLockedToken< CElectricDescription > electric(description);
    return NEW CParticleElectric(scene, electric, parms);
  }
  case NParticle::kPT_Electric2:
    return sConstructElectric2(scene, description, parms);
  case NParticle::kPT_Transform: {
    const TLockedToken< CParticleTransformDesc > transform(description);
    return new CParticleTransform(scene, transform, parms);
  }
  default:
    return nullptr;
  }
}

void CParticleGen::SetConstructElectric2Func(TConstructElectric2 func) { sConstructElectric2 = func; }

uint CParticleGen::GetGlobalDrawFlags() { return sDrawFlags; }
uint CParticleGen::GetGlobalDrawMask() { return sDrawMask; }
bool CParticleGen::PassDrawFlags() const { return (GetDrawFlags() & sDrawMask) == sDrawFlags; }

void CParticleGen::ConstructChildSystemCoords(CParticleSystemParms& parms, NEvaluator::CVarContext& ctx) const {
  parms.mCoords.mRotation = GetVar< CQuaternion >(mDescription->mChildRotation);
  parms.mCoords.mTranslation = GetVar< CVector3f >(mDescription->mChildTranslation);
  parms.mCoords.mScale = GetVar< CVector3f >(mDescription->mChildScale);
  parms.mColor = GetVar< CColor4f16 >(mDescription->mExternalColor);
}

void CParticleGen::AddChildSystem(CParticleGen* child) {
  mChildren.reserve_one(4);
  mChildren.push_back(child);
}

void CParticleGen::AddChildSystemWithEventData(CParticleGen* child, CComponentInstance* component) {
  AddChildSystem(child);
  mComponents.reserve_one(4);
  mComponents.push_back(component);
}

CParticleGen* CParticleGen::ConstructChildParticleSystem(const TLockedToken< CParticleDescription >& description,
                                                         const CComponentDescription* component,
                                                         NEvaluator::CVarContext& ctx) {
  CComponentInstance* const instance = component != nullptr ? new CComponentInstance(*component, ctx) : nullptr;

  CParticleSystemParms parms(CParticleSystemParms::kSI_Default);
  parms.mEmit = mEmit;
  parms.mEnabled = mEnabled;
  parms.mLightsEnabled = GetSystemLightsEnabledFlag();
  parms.x50_ = instance;
  ConstructChildSystemCoords(parms, ctx);
  // The two kinds of transforms don't go together.
  if (mDescription->mTransformMode == NParticle::kTM_Separate &&
      (description->mType == NParticle::kPT_Electric ||
       description->mTransformMode != NParticle::kTM_Separate)) {
    parms.mCoords.mRotation = CQuaternion::sNoRotation;
    parms.mCoords.mScale = CVector3f::skOneVector;
    parms.mCoords.mTranslation = CVector3f::skZeroVector;
  }
  parms.mModulationColor = reinterpret_cast< const int& >(mModulationColor);
  parms.mExternalData = mExternalData;
  parms.mLighting = mLighting;
  parms.mParent = this;
  parms.mNoGroupNode = true;
  parms.mAreaAssetId = mAreaAssetId;
  parms.mOwnerId = mOwnerId;
  if (mDescription->mType == NParticle::kPT_Element) {
    const CElementGen* const element = static_cast< const CElementGen* >(this);
    parms.x0_6_ = element->x209_2_;
    parms.x0_7_ =
        static_cast< const CGenDescription* >(*mDescription)->mSystem.xc0_6_ ? true : element->x209_3_;
  }
  parms.mShutdownMode = mDescription->mPassOnShutdownMode ? mShutdownMode : NParticle::kSM_Default;
  parms.mSeed = NParticle::generate_random_seed_for_child_system(mSeed, description.GetObjectTag().GetId(), mTime, mChildren.size());

  CParticleGen* const child = ConstructNewParticleSystem(mRenderNode->GetScene(), description, parms);
  if (child != nullptr) {
    child->SetGeneratorRateScalar(GetGeneratorRateScalar());
    AddChildSystemWithEventData(child, instance);
  } else if (instance != nullptr) {
    CParticleResourceRef::AddParticleSpawnEventInstanceToGraveyard(instance);
  }
  return child;
}

bool CParticleGen::UpdateChildSystems(double dt, NParticle::TUpdateFlags flags, NEvaluator::CVarContext& ctx) {
  return false;
}

int CParticleGen::GetTotalParticleSystemsAliveCount() { return __atomic_load_n(&sAliveCount, __ATOMIC_ACQUIRE); }

void CParticleGen::SetCameraTransformById(const CTransform4f& xf, int id) { sCameraTransforms[id] = xf; }
const CTransform4f& CParticleGen::GetCameraTransformById(int id) { return sCameraTransforms[id]; }

// The game inlines this; the name is a guess.
static inline int GetStateManagerId(const NEvaluator::CVarContext& ctx) {
  const CActorInfoProxy* const proxy = ctx.GetActorInfoProxy();
  return proxy != nullptr ? proxy->GetStateManagerId(ctx) : 1;
}

const CTransform4f& CParticleGen::GetCameraTransform(const NEvaluator::CVarContext& ctx) {
  return sCameraTransforms[GetStateManagerId(ctx)];
}

void CParticleGen::SetInverseExposure(float exposure, float other) {
  sInverseExposures[0] = exposure;
  sInverseExposures[1] = other;
}
float CParticleGen::GetInverseExposure(EExposureUsage usage) { return sInverseExposures[(usage & 1) ? 0 : 1]; }

void CParticleGen::SetGPUAvailability(float availability) { sGPUAvailability = availability; }
float CParticleGen::GetGPUAvailability() { return sGPUAvailability; }

void CParticleGen::SetDominantLightDirectionById(const CVector3f& direction, int id) {
  sDominantLightDirections[id] = direction;
}
const CVector3f& CParticleGen::GetDominantLightDirectionById(int id) { return sDominantLightDirections[id]; }

void CParticleGen::SetExternalDataSet(const CVector3f& translation, const CQuaternion& rotation,
                                      const CVector3f& scale, const CColor4f16& color, float time) {
  GetVar< CQuaternion >(mDescription->mExternalRotation) = rotation;
  GetVar< CVector3f >(mDescription->mExternalScale) = scale;
  GetVar< CVector3f >(mDescription->mExternalTranslation) = translation;
  GetVar< CColor4f16 >(mDescription->mExternalColor) = color;
  mUpdateTimeOffset = mDescription->mUpdateTimeOffset + time;
}

void CParticleGen::SetExternalTranslation(const CVector3f& translation) {
  GetVar< CVector3f >(mDescription->mExternalTranslation) = translation;
}
void CParticleGen::SetExternalRotation(const CQuaternion& rotation) {
  GetVar< CQuaternion >(mDescription->mExternalRotation) = rotation;
}
void CParticleGen::SetExternalScale(const CVector3f& scale) {
  GetVar< CVector3f >(mDescription->mExternalScale) = scale;
}

CCoords CParticleGen::GetExternalCoords() const {
  CCoords coords = CCoords::sIdentity;
  coords.mRotation = GetVar< CQuaternion >(mDescription->mExternalRotation);
  coords.mScale = GetVar< CVector3f >(mDescription->mExternalScale);
  coords.mTranslation = GetVar< CVector3f >(mDescription->mExternalTranslation);
  return coords;
}

SVisorEffectDataResult CParticleGen::MPT_GetVisorEffectData() { return SVisorEffectDataResult(); }

void CParticleGen::AddChildSystemsToCollectionRecursive(
    const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& group) const {
  if (group.get() != mGroupNode.get()) {
    return;
  }
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    if (*it != nullptr) {
      (*it)->AddChildSystemsToCollectionRecursive(group);
    }
  }
  if (mNode.get() != nullptr && mNode->GetNode().get() != nullptr) {
    group->mNodes.AddNodeHandle(mNode->GetNode());
  }
}

void CParticleGen::CreateAudioEventsForCurrentTime(int lifetime) {
  if (mTime >= lifetime) {
    return;
  }
  const rstl::vector< rstl::single_ptr< CParticleEventKeyframeData > >& events = mDescription->mAudioEvents->mEvents;
  for (auto it = events.begin(); it != events.end(); ++it) {
    bool looped = false;
    if (const CParticleEventKeyframeData::TEvents* const now = (*it)->GetParticleEventsAtFrame(mTime, looped)) {
      for (auto event = now->begin(); event != now->end(); ++event) {
        CreateAudioEventInstance(event->GetToken());
      }
    }
    if (looped) { // the first frame's too
      if (const CParticleEventKeyframeData::TEvents* const first = (*it)->GetParticleEventsAtFrame(0, looped)) {
        for (auto event = first->begin(); event != first->end(); ++event) {
          CreateAudioEventInstance(event->GetToken());
        }
      }
    }
  }
}

void CParticleGen::CreateAudioEventInstance(const CToken& description) {
  CAudioEventInstanceData* const sound =
      new CAudioEventInstanceData(TLockedToken< CAudioSoundEffect >(description), mAreaAssetId, mOwnerId);
  mAudioEvents.reserve_one(1);
  mAudioEvents.push_back(sound);
}

void CParticleGen::UpdateCountdownTimerForShutdown() {
  if (mShutdownTimer > 0 && --mShutdownTimer == 0) {
    DoShutdownBehavior(NParticle::kSM_Default);
  }
}

void CParticleGen::DoShutdownBehavior(NParticle::EShutdownMode mode) {
  const NParticle::EShutdownMode own = mode == NParticle::kSM_Default ? mShutdownMode : mode;
  if (own <= NParticle::kSM_DestroyParticles) {
    SetParticleEmission(false, kR_No);
    if (own == NParticle::kSM_DestroyParticles) {
      DestroyParticles(kR_No);
    }
  }
  if (mDescription->mShutDownInstantly) {
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      (*it)->DoShutdownBehavior(mode);
    }
  } else {
    for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
      (*it)->ShutdownEffect();
    }
  }
}

void CParticleGen::DoResumeBehavior() {
  mShutdownTimer = -1;
  SetParticleEmission(true, kR_No);
  for (CParticleGen** it = mChildren.begin(); it != mChildren.end(); ++it) {
    (*it)->ResumeEffect();
  }
}

double CParticleGen::CalculateUpdateTicksRequired(NEvaluator::CVarContext& ctx, double dt,
                                                  const CElementTypeReal& scale) const {
  if (scale.get() != nullptr) {
    float value = 1.f;
    scale->GetValue(ctx, mTime, value);
    dt = double(0.f - value >= 0.f ? 0.f : value) * dt;
  }
  return CParticleValues::skTickTimePrecisionInv *
         __builtin_floor(CParticleValues::skSecondsToTickPrecision * dt + 0.5);
}

float CParticleGen::GetDistanceSquaredToCamera(const NEvaluator::CVarContext& ctx) const {
  const CVector3f camera = sCameraTransforms[GetStateManagerId(ctx)].GetTranslation();
  if (mBoundsEval->GetBounds().valid()) {
    return (*mBoundsEval->GetBounds()).DistanceSquaredToPoint(camera);
  }
  const CVector3f local = CVector3f::ByElementMultiply(GetVar< CVector3f >(mDescription->mSystemScaleVar),
                                                       GetVar< CVector3f >(mDescription->mEmitterTranslationVar));
  const CVector3f position = GetVar< CQuaternion >(mDescription->mSystemRotationVar).TransformLocal(local) +
                             GetVar< CVector3f >(mDescription->mSystemTranslationVar);
  return (position - camera).MagSquared();
}

CAABox CParticleGen::GetTransformedSleepBounds() const { return CAABox::skZeroBox; }

const CParticleGen* CParticleGen::GetTopMostParentGenericSystem() const {
  const CParticleGen* top = nullptr;
  for (const CParticleGen* parent = mParent; parent != nullptr && parent->GetResType() == 'GENP';
       parent = parent->GetParent()) {
    top = parent;
  }
  return top;
}

void CParticleGen::AddModifier(CWarp* warp) { mModifiers.push_back(warp); }

rstl::ncrc_ptr< CRenderSceneNodeProxy > CParticleGen::RenderProxy() {
  if (mRenderNode == mGroupNode.get()) {
    return mGroupNode;
  }
  if (mRenderNode == mNode.get()) {
    return mNode;
  }
  return rstl::ncrc_ptr< CRenderSceneNodeProxy >();
}

CTransform4f CParticleGen::BuildCombinedSystemEmitterTransform() const {
  const CVector3f& scale = GetVar< CVector3f >(mDescription->mSystemScaleVar);
  const CQuaternion& rotation = GetVar< CQuaternion >(mDescription->mSystemRotationVar);
  const CVector3f& translation = GetVar< CVector3f >(mDescription->mSystemTranslationVar);
  const CQuaternion& emitterRotation = GetVar< CQuaternion >(mDescription->mEmitterRotationVar);
  const CVector3f& emitterTranslation = GetVar< CVector3f >(mDescription->mEmitterTranslationVar);
  if (scale.GetX() == scale.GetY() && scale.GetY() == scale.GetZ()) {
    return CQuaternion::Multiply(rotation, emitterRotation)
        .BuildTransform4f(translation + rotation.Transform(CVector3f::ByElementMultiply(scale, emitterTranslation)),
                          scale);
  }
  return rotation.BuildTransform4f(translation, scale) * emitterRotation.BuildTransform4f(emitterTranslation);
}

int CParticleGen::GetTotalParticlesCreated() const { return 0; }
bool CParticleGen::SystemHasLight() const { return false; }
bool CParticleGen::GetSystemEnabled() const { return mEnabled; }
bool CParticleGen::GetParticleEmission() const { return mEmit; }
void CParticleGen::SetGeneratorRateScalar(float scale) {}
float CParticleGen::GetGeneratorRateScalar() const { return 1.f; }
NParticle::EBlendMode CParticleGen::GetBlendMode() const { return NParticle::kBM_Unknown0; }
void CParticleGen::SetMaxLifetime(int ticks) {}
rstl::optional_object< double > CParticleGen::GetSystemLifetime() const { return rstl::optional_object< double >(); }
double CParticleGen::GetEmitterTimeSeconds() const { return 0.0; }
bool CParticleGen::GetSystemLightsEnabledFlag() const { return true; }
const rstl::ncrc_ptr< CParticleGroupSceneNodeProxy >& CParticleGen::GetGroupNodeProxy() const { return mGroupNode; }
uint CParticleGen::GetResType() const { return mResType; }
CParticleGen* CParticleGen::GetParent() const { return mParent; }
bool CParticleGen::IsCParticleGen() const { return true; }
const CColor4i& CParticleGen::GetModulationColor() const { return mModulationColor; }
uint CParticleGen::GetDrawFlags() const { return mDrawFlags; }
