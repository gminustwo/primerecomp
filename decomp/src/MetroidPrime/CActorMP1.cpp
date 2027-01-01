#include "MetroidPrime/CActorMP1.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/SModelThermalParams.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CActorModelParticlesMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

using NMP1AudioUtils::CSfxManager;

static inline bool IsValid(const CObjectId& id) { return id != CObjectId::Invalid(); }

static inline bool AreValid(const CActorParametersMP1::TModelIds& ids) {
  return IsValid(ids.first) || IsValid(ids.second);
}

static inline CModelDataMP1* MakeModelData(const CModelDataMP1& model,
                                           const CActorParametersMP1& params) {
  if (model.HasModel() || AreValid(params.GetXRay()) || AreValid(params.GetInfra())) {
    return NEW CModelDataMP1(model);
  }
  return nullptr;
}

static inline CMaterialListMP1 MakeActorMaterialList(const CMaterialListMP1& material,
                                                     const CActorParametersMP1& params) {
  CMaterialListMP1 result(material);
  if (params.GetVisorParameters().GetBool1()) {
    result.Add(kMT_Unknown46);
  }
  if (params.GetVisorParameters().GetScanPassthrough()) {
    result.Add(kMT_ScanPassthrough);
  }
  return result;
}

template < typename T, int N >
static inline rstl::reserved_vector< T, N > Filled(const T& item) {
  rstl::reserved_vector< T, N > result;
  for (int i = 0; i < N; ++i) {
    result.push_back(item);
  }
  return result;
}

static inline bool IsOpaque(const CModelFlagsMPT& flags) { return flags.GetTrans() <= 4; }

inline CParticleFxManager* CActorMP1::ParticleFx() const {
  const CChar* character = mModelData->GetAnimationData()->GetChar();
  return character != nullptr ? character->ParticleFx() : nullptr;
}

[[gnu::always_inline]] inline void CActorMP1::LoadScannableObjectInfo() {
  if (mScanObjectInfoId != gkInvalidAssetId) {
    mScanObjectInfo = rstl::single_ptr< TCachedToken< CScannableObjectInfoMP1 > >(
        NEW TCachedToken< CScannableObjectInfoMP1 >(gpResourceStore->GetObj(
            CObjectTag('LSCN', mScanObjectInfoId, EntityGOC()->GetAreaAssetId(), nullptr))));
    mScanObjectInfo->Lock();
  }
}

inline void CActorMP1::MaterialsChanged(CStateManager& mgr) {
  GameLogicMP1(mgr).UpdateObjectInLists(*this);
  MaterialListChanged(mgr);
}

inline void CActorMP1::ConnectUserEvents(CStateManager& mgr) {
  mUserEventConnection = mModelData->AnimationData()->ConnectUserEventCallback(
      CAnimDataMP1::TUserEventCallback(this, &CActorMP1::DoUserAnimEvent), mgr);
}

inline void CActorMP1::EnableCharacterEvents(bool enable) {
  if (HasAnimation()) {
    if (CChar* character = mModelData->AnimationData()->GetChar()) {
      character->EnableAudioEvents(enable);
      character->EnableParticleEvents(enable);
    }
  }
}

CActorMP1::CActorMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                     const CModelDataMP1& model, const CMaterialListMP1& material,
                     const CActorParametersMP1& params, TUniqueId drawParent)
: CEntityMP1(info)
, mModelData(MakeModelData(model, params))
, mMaterial(MakeActorMaterialList(material, params))
, mMaterialFilter(
      CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), CMaterialListMP1()))
, mTrackedSfxId(CObjectId::Invalid())
, mTrackedSfxHandle(CAudioHandle::NullHandle())
, mRenderBounds(CAABox::skInvertedBox)
, mDrawFlags(CModelFlagsMPT::Normal())
, mAnimRotationScale(1.f)
, mTime(0.f)
, mPitchBend(0x2000)
, mFluidId(kInvalidUniqueId)
, mDrawParent(drawParent)
, mDrawnToken(-1)
, mAddedToken(-1)
, mThermalHeat(params.GetThermalHeat())
, mParticleThermalHeat(params.GetParticleThermalHeat())
, mMaxVolume(NMP1AudioUtils::CAudioSys::kMaxVolume)
, mFluidIds(Filled< TUniqueId, 4 >(kInvalidUniqueId))
, mTransformChanged(info.GetOwner(), &IMP1EntityBaseGOC::TransformChanged)
, mScanObjectInfoId(params.GetScannable().GetScannableObject0())
, mPreventRenderRequests(0)
, mNonLoopingSfxHandles(Filled< CAudioHandle, 2 >(CAudioHandle::NullHandle()))
, mNextNonLoopingSfxHandle(0)
, mNotInSortedLists(true)
, mTransformDirty(true)
, mPreRenderClipped(false)
, mShadowEnabled(false)
, mShadowDirty(false)
, mMuted(false)
, mUseInSortedLists(true)
, mCallTouch(true)
, mGlobalTimeProvider(params.UseGlobalRenderTime())
, mRenderUnsorted(params.ForceRenderUnsorted())
, x1a9_5_(params.GetFlag3())
, x1a9_6_(params.GetFlag4())
, mPointGeneratorParticles(false)
, mFluidCounter(0)
, mThermalVisorFlags(params.IsHotInThermal() ? kTF_Hot : kTF_Cold)
, mEnablePitchBend(false)
, mTargetableVisorFlags(params.GetVisorParameters().GetMask())
, mEnableRender(true)
, mDoTargetDistanceTest(true)
, mTargetable(true)
, x1ab_5_(false)
, mLoopedSoundsPaused(false)
, mPreRenderViaVisorEffectsManager(false)
, mParticlesDrawnApart(false)
, x1af_(params.GetFlag6())
, mSortBias(params.GetSortBias())
, mWaterSortType(params.GetWaterSortType())
, x1b8_(0.f, 0.f, 0.f)
, x1c4_(0.f, -1.f, 0.f)
, mIceDarkeningFactor(1.f)
, mRequestedSfxId(CObjectId::Invalid())
, mRequestedSfxLoop(kTL_Yes) {
  if (info.GetOwner() != nullptr) {
    SetRenderActive(mActive);
    CEntityGOC* entity = EntityGOC();
    entity->SetTransform(xf);
    entity->TransformSignal().Connect(mTransformChanged);
    LoadScannableObjectInfo();
    UpdateOwnerCanTouch();
    UpdateOwnerInSortedLists();
  }
  if (mModelData.get() != nullptr) {
    if (AreValid(params.GetXRay())) {
      mModelData->SetXRayModel(*mOwner, params.GetXRay());
    }
    if (AreValid(params.GetInfra())) {
      mModelData->SetInfraModel(*mOwner, params.GetInfra());
    }
    if (IsValid(params.GetFrozen())) {
      mModelData->SetFrozenModel(*mOwner, params.GetFrozen());
    }
    mModelData->SetSortThermal(!params.NoSortThermal());
  }
  if (params.GetLighting().GetFlag13()) {
    mDrawFlags = mDrawFlags.WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_Unknown12));
  }
  if (params.GetLighting().GetFlag12()) {
    mDrawFlags = mDrawFlags.WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_Unknown13));
  }
  if (x1a9_5_) {
    mDrawFlags = mDrawFlags.SetWriteZBufferBeforeRender(true, true);
  } else if (x1a9_6_) {
    mDrawFlags = mDrawFlags.SetWriteZBufferBeforeRender(false, true);
  }
}

void* CActorMP1::TypesMatch(int type) const {
  return type == kTI_CActorMP1 ? const_cast< CActorMP1* >(this) : CEntityMP1::TypesMatch(type);
}

void CActorMP1::SetRenderActive(bool active) {
  mOwner->mRenderActive = active;
  if (mModelData.get() != nullptr) {
    mModelData->SetActive(active);
  }
}

bool CActorMP1::GetParticipatesInTouch() const { return mActive && mCallTouch; }

bool CActorMP1::GetUseInSortedLists() const { return mUseInSortedLists; }

CActorMP1::~CActorMP1() { mTransformChanged.Clear(); }

void CActorMP1::SetOwnerGOC(IMP1EntityBaseGOC& owner) {
  CEntityMP1::SetOwnerGOC(owner);
  mTransformChanged.SetObject(mOwner);
  EntityGOC()->TransformSignal().Connect(mTransformChanged);
  if (mScanObjectInfo.get() == nullptr) {
    LoadScannableObjectInfo();
  }
  UpdateOwnerCanTouch();
  UpdateOwnerInSortedLists();
}

CAdvancementDeltas CActorMP1::UpdateAnimation(float dt, CStateManager& mgr, bool advTree) {
  UpdateSoundEmitterPositions();
  if (mModelData.get() != nullptr) {
    CAnimDataMP1* anim = mModelData->AnimationData();
    if (CChar* character = anim->GetChar()) {
      CGameArea* area = EntityGOC()->GetArea();
      character->SetChannelRate(*character->GetChannelIdxByName(CAnimValues::skPrimaryChannelName),
                                advTree ? 1.f : 0.f);
      CAdvancementDeltas deltas = mModelData->AdvanceAnimation(dt, mgr, *area);
      if (!(__builtin_fabsf(mAnimRotationScale - 1.f) < 1e-5f)) {
        const CAxisAngle rotation = CAxisAngle::FromQuaternion(deltas.mRotDelta);
        deltas.mRotDelta = CAxisAngle::ToQuaternion(CAxisAngle(CVector3f(
            mAnimRotationScale * rotation.GetX(), mAnimRotationScale * rotation.GetY(),
            mAnimRotationScale * rotation.GetZ())));
      }
      if (anim->DelaysEffects()) {
        anim->AdvanceEffectsWithDelay(dt);
      } else {
        character->AdvanceEffects(dt, NParticle::DefaultUpdateFlags());
      }
      return CAdvancementDeltas(deltas);
    }
  }
  return CAdvancementDeltas();
}

void CActorMP1::UpdateSoundEmitterPositions() {
  const CTransform4f xf = GetAudioEmitterTransform();
  CAudioManager::UpdateLeafEmitter(CSfxManager::GetEmitterId(*mOwner),
                                   EntityGOC()->GetAreaAssetId(), xf);
  for (CAudioHandle& handle : mNonLoopingSfxHandles) {
    if (handle.IsValid()) {
      handle.SetTransform(xf);
      handle.SetVolume(NAxal::ConvertMIDICCToScale(mMaxVolume));
    }
  }
  CAudioHandle tracked = mTrackedSfxHandle;
  if (tracked.IsValid()) {
    tracked.SetTransformAndVelocity(xf, CVector3f::skZeroVector);
    tracked.SetVolume(NAxal::ConvertMIDICCToScale(mMaxVolume));
  }
}

CChar* CActorMP1::Character() {
  return mModelData.get() != nullptr ? mModelData->AnimationData()->GetChar() : nullptr;
}

CAnimDataMP1* CActorMP1::AnimationData() const { return mModelData->AnimationData(); }

void CActorMP1::StopLoopedSounds() {
  if (mTrackedSfxHandle.IsValid() && mTrackedSfxHandle.IsLooped()) {
    StopTrackedEmitterSound();
  }
  if (mModelData.get() != nullptr) {
    mModelData->StopLoopedSounds();
  }
}

void CActorMP1::StopTrackedEmitterSound() {
  if (mTrackedSfxHandle.IsValid()) {
    mTrackedSfxHandle.Stop();
    mTrackedSfxHandle.SetNull();
    mTrackedSfxId = CObjectId::Invalid();
  }
}

CObjectId CActorMP1::GetTrackedEmitterSoundId() const { return mTrackedSfxId; }

void CActorMP1::PlayTrackedEmitterSound(CStateManager& mgr, CObjectId id,
                                        ETrackedEmitterShouldLoop loop) {
  if (mTrackedSfxId == id) {
    return;
  }
  const int soundFlags = loop == kTL_Yes ? 1u << 31 : 0;
  const int flags = mTrackedSfxHandle.IsValid() ? 4 : 0;
  const uchar maxVolume = mMaxVolume;
  const CVector3f toListener = CVector3f::skZeroVector;
  const CVector3f position = GetAudioEmitterTransform().GetColumn(3);
  ProcessSoundEvent(id, soundFlags, 1.f, flags, 0.1f, 1000.f, 20, maxVolume, toListener, position,
                    GameLogicMP1(mgr).GetCurrentAreaId().Value(), mgr, kTU_Yes);
}

// Some bits of soundFlags are known: 31 loops, 30 plays without a position, 29 has the actor move
// it. Of flags, 4 replaces the tracked sound, 0x80 turns the room's acoustics off.
void CActorMP1::ProcessSoundEvent(CObjectId id, int soundFlags, float weight, int flags,
                                  float fallOff, float maxDist, uchar minVol, uchar maxVol,
                                  const CVector3f& toListener, const CVector3f& position,
                                  int area, CStateManager& mgr, ETrackUnloopedEmitter track) {
  if (!(toListener.MagSquared() < maxDist * maxDist)) {
    return;
  }
  NMP1AudioUtils::C3DEmitterParmData parms(maxDist, fallOff, (flags & 8) | 1, maxVol, minVol);
  parms.mTransform.SetTranslation(position);
  parms.mVelocity = CVector3f::skZeroVector;
  parms.mSfxId = id;
  parms.mAreaAssetId = EntityGOC()->GetAreaAssetId();
  parms.mEntityId = mOwner->GetEntityUniqueId();
  if (!(Area()->Random().Float() <= weight)) {
    return;
  }

  const bool looped = soundFlags < 0;
  const bool tracked = looped || track == kTU_Yes;
  bool replace = false;
  if (tracked && mTrackedSfxHandle.IsValid()) {
    const bool same = mTrackedSfxId == id;
    if ((flags & 4) != 0 && !same) {
      replace = true;
    } else {
      if (same) {
        mTrackedSfxHandle.SetTransformAndVelocity(parms.mTransform, parms.mVelocity);
        mTrackedSfxHandle.SetVolume(NAxal::ConvertMIDICCToScale(maxVol));
      }
      return;
    }
  }

  const bool acoustics = (flags & 0x80) == 0;
  CAudioHandle handle = CAudioHandle::NullHandle();
  if ((soundFlags & (1 << 30)) != 0) {
    handle = CSfxManager::SfxStart(id, *mOwner, 127, 64, looped || acoustics, 127, looped, area);
  } else {
    handle = CSfxManager::AddEmitter(parms, acoustics, looped, 127, area);
  }
  if (!handle.IsValid()) {
    return;
  }
  if (replace) {
    mTrackedSfxHandle.Stop();
    mTrackedSfxHandle.SetNull();
  }
  if (tracked) {
    mTrackedSfxId = id;
    mTrackedSfxHandle = handle;
  } else if ((soundFlags & (1 << 29)) != 0) {
    mNonLoopingSfxHandles[mNextNonLoopingSfxHandle] = handle;
    mNextNonLoopingSfxHandle = (mNextNonLoopingSfxHandle + 1) % mNonLoopingSfxHandles.size();
  }
  if (mEnablePitchBend) {
    handle.SetPitchBend(NAxal::ConvertMIDIBendToNormalized(mPitchBend));
  }
}

void CActorMP1::RequestPlayTrackedEmitterSound(CStateManager& mgr, CObjectId id,
                                               ETrackedEmitterShouldLoop loop, const char* why) {
  if (IsValid(mTrackedSfxId)) {
    mRequestedSfxId = id;
    mRequestedSfxLoop = loop;
  } else {
    PlayTrackedEmitterSound(mgr, id, loop);
  }
}

void CActorMP1::RequestStopTrackedEmitterSound(CStateManager& mgr, CObjectId id, const char* why) {
  const bool playing = mTrackedSfxId == id;
  const bool requested = mRequestedSfxId == id;
  const bool noneRequested = mRequestedSfxId == CObjectId::Invalid();
  if (playing) {
    if (noneRequested) {
      StopTrackedEmitterSound();
      return;
    }
    PlayTrackedEmitterSound(mgr, mRequestedSfxId, mRequestedSfxLoop);
  } else if (!requested) {
    return;
  }
  mRequestedSfxId = CObjectId::Invalid();
  mRequestedSfxLoop = kTL_Yes;
}

void CActorMP1::PauseLoopedSounds() {
  if (mLoopedSoundsPaused) {
    return;
  }
  mLoopedSoundsPaused = true;
  if (CChar* character = Character()) {
    character->PauseLoopedSounds();
  }
  if (mTrackedSfxHandle.IsValid() && mTrackedSfxHandle.IsLooped()) {
    mTrackedSfxHandle.SetPaused(true);
  }
}

void CActorMP1::UnpauseLoopedSounds() {
  if (!mLoopedSoundsPaused) {
    return;
  }
  mLoopedSoundsPaused = false;
  if (CChar* character = Character()) {
    character->UnpauseLoopedSounds();
  }
  if (mTrackedSfxHandle.IsValid() && mTrackedSfxHandle.IsLooped()) {
    mTrackedSfxHandle.SetPaused(false);
  }
}

void CActorMP1::SetPreRenderViaVisorEffectsManager(bool via) {
  mPreRenderViaVisorEffectsManager = via;
}

bool CActorMP1::GetPreRenderViaVisorEffectsManager() const {
  return mPreRenderViaVisorEffectsManager;
}

void CActorMP1::DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node,
                                EUserEventType type, float dt) {
  switch (type) {
  case kUE_LoopedSoundStop:
    StopLoopedSounds();
    break;
  case kUE_Shadow:
    switch (node.GetValue()) {
    case 1:
      SetDrawShadow(false);
      break;
    case 2:
      SetDrawShadow(true);
      break;
    }
    break;
  default:
    break;
  }
}

void CActorMP1::SetDrawShadow(bool draw) {
  if (draw) {
    CreateShadowIfNeeded();
    if (!mShadowEnabled && mShadow.get() != nullptr) {
      mShadowDirty = true;
    }
  }
  mShadowEnabled = draw;
}

float CActorMP1::GetAverageAnimVelocity(int anim) const {
  return HasAnimation() ? mModelData->GetAnimationData()->GetAverageVelocity(anim) : 0.f;
}

bool CActorMP1::HasAnimation() const {
  return mModelData.get() != nullptr && mModelData->HasAnimation();
}

const CAnimDataMP1* CActorMP1::GetAnimationData() const { return mModelData->GetAnimationData(); }

void CActorMP1::CalculateRenderBounds() {
  CAABoxOptional bounds = CalculateParticleRenderBounds();
  if (mModelData.get() != nullptr && mModelData->HasAnimation()) {
    bounds.Accumulate(mModelData->GetAnimationData()->GetBoundsWS());
  } else if (mModelData.get() != nullptr && mModelData->HasStaticModel()) {
    bounds.Accumulate(mModelData->GetBounds(GetTransform()));
  } else {
    bounds.Accumulate(GetTranslation());
  }
  if (bounds.valid()) {
    mRenderBounds = *bounds;
  }
}

CAABoxOptional CActorMP1::CalculateParticleRenderBounds() {
  CAABoxOptional bounds;
  if (HasAnimation()) {
    if (const CParticleFxManager* particles = ParticleFx()) {
      for (int i = 0; i < particles->GetCount(); ++i) {
        const CParticleFxInst* inst = particles->GetInst(i);
        if (inst->IsActive()) {
          const CAABoxOptional own = inst->GetGen()->GetRenderBounds();
          if (own.valid()) {
            bounds.Accumulate(*own);
          }
        }
      }
    }
  }
  return bounds;
}

bool CActorMP1::HasModelData() const {
  return mModelData.get() != nullptr && mModelData->HasModel();
}

const CTransform4f& CActorMP1::GetTransform() const { return EntityGOC()->Placement().mTransform; }

void CActorMP1::SetModelData(const CModelDataMP1& data, CStateManager& mgr) {
  if (!data.HasModel()) {
    mModelData.reset();
    return;
  }
  mModelData.reset(NEW CModelDataMP1(data));
  if (mModelData->HasAnimation()) {
    ConnectUserEvents(mgr);
    if (mPreventRenderRequests > 0) {
      if (CChar* character = mModelData->AnimationData()->GetChar()) {
        character->EnableAudioEvents(false);
        character->EnableParticleEvents(false);
      }
    }
  }
}

void CActorMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  if (!HasModelData()) {
    return;
  }
  mPreRenderClipped = !planes.BoxInFrustumPlanes(mRenderBounds);
  if (mModelData->HasAnimation() && mModelData->GetAnimationData()->DelaysEffects()) {
    mModelData->AnimationData()->AdvanceDelayedEffects();
  }
  if (PreRenderShadow(mgr, planes) || !mPreRenderClipped) {
    if (mModelData->HasAnimation()) {
      mModelData->AnimationData()->PreRender(mgr);
    }
  }
}

void CActorMP1::SetPreRenderClipped(bool clipped) { mPreRenderClipped = clipped; }

// Whether it draws a new one.
bool CActorMP1::PreRenderShadow(CStateManager& mgr, const CFrustumPlanes& planes) {
  const TShadowSources sources = ResolveShadowSources();
  if (sources.empty()) {
    return false;
  }
  const bool moved = UpdateBoundsUsedForShadow(sources);
  if (!mShadowDirty && !moved) {
    return false;
  }
  if (mPreRenderClipped && !planes.BoxInFrustumPlanes(mShadow->GetBounds()) &&
      !planes.BoxInFrustumPlanes(
          mShadow->GetMaxShadowBox(mModelData->GetBounds(GetTransform())))) {
    return false;
  }
  mShadow->Calculate(
      *mOwner,
      rstl::memory_array< const NSimpleShadow::SModelInfo >(sources.data(), sources.size()), mgr,
      true, false);
  mShadowDirty = false;
  return true;
}

void CActorMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (mPreventRenderRequests > 0 || !HasModelData()) {
    return;
  }
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const CPlayerStateMP1::EPlayerVisorMP1 visor = gameLogic.GetPlayerState()->GetActiveVisor(mgr);
  if (visor != CPlayerStateMP1::kPV_Thermal && mParticlesDrawnApart) {
    AddParticleEffectsToRenderer(mgr);
  }
  if (!mPreRenderClipped) {
    if (CanRenderUnsorted(mgr) && mWaterSortType == 0) {
      Render(mgr);
    } else {
      EnsureRendered(mgr);
    }
  }
  if (visor != CPlayerStateMP1::kPV_XRay && visor != CPlayerStateMP1::kPV_Thermal &&
      mShadowEnabled && mPreventRenderRequests <= 0 && mShadow->Valid() &&
      planes.BoxInFrustumPlanes(mShadow->GetBounds())) {
    mShadow->AddToRenderer(*gameLogic.RenderCommandState());
  }
}

void CActorMP1::AddParticleEffectsToRenderer(const CStateManager& mgr) const {
  if (!mModelData->HasAnimation()) {
    return;
  }
  if (const CParticleFxManager* particles = ParticleFx()) {
    const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
    for (int i = 0; i < particles->GetCount(); ++i) {
      const CParticleFxInst* inst = particles->GetInst(i);
      if (inst->GetGen()->GetSystemEnabled()) {
        gameLogic.AddParticleGen(*inst->GetGen(), 0.f);
      }
    }
  }
}

void CActorMP1::EnsureRendered(const CStateManager& mgr) const {
  const CAABox bounds = GetSortingBounds(mgr);
  const CTransform4f camera =
      GameLogicMP1(mgr).GetCameraManager()->GetCurrentCameraTransform(mgr);
  EnsureRendered(mgr, bounds.ClosestPointAlongVector(camera.GetColumn(2)), bounds);
}

CActorMP1::TShadowSources CActorMP1::ResolveShadowSources() {
  TShadowSources sources;
  if (mShadowEnabled && mPreventRenderRequests <= 0 && mShadow.get() != nullptr && mActive) {
    sources.push_back(NSimpleShadow::SModelInfo(mModelData.get(), GetTransform()));
  }
  return sources;
}

void CActorMP1::EnsureRendered(const CStateManager& mgr, const CVector3f& pos,
                               const CAABox& bounds) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  if (mModelData.get() != nullptr) {
    const NModelDataMP1::EWhichModel which = CModelDataMP1::GetRenderingModel(mgr);
    mModelData->RenderUnsortedParts(*gameLogic.RenderCommandState(), which, GetTransform(),
                                    mDrawFlags);
  }
  gameLogic.AddDrawableActor(*this, pos, bounds, mSortBias, mWaterSortType);
}

bool CActorMP1::CanRenderUnsorted(const CStateManager& mgr) const {
  if (HasAnimation() && !mModelData->GetAnimationData()->CanRenderUnsorted()) {
    return false;
  }
  return mRenderUnsorted || IsModelOpaque(mgr);
}

bool CActorMP1::IsModelOpaque(const CStateManager& mgr) const {
  if (mPointGeneratorParticles) {
    return false;
  }
  if (!HasModelData()) {
    return true;
  }
  if (!IsOpaque(mDrawFlags)) {
    return false;
  }
  return mModelData->IsDefinitelyOpaque(CModelDataMP1::GetRenderingModel(mgr));
}

void CActorMP1::Render(const CStateManager& mgr) const {
  if (mPreventRenderRequests > 0 || !HasModelData()) {
    return;
  }
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  if (mEnableRender) {
    RenderModelData(mgr);
    if (mPointGeneratorParticles) {
      gameLogic.GetActorModelParticles()->Render(mgr, *this);
    }
  }
  if (!mParticlesDrawnApart ||
      gameLogic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
    RenderParticleEffects(mgr);
  }
}

void CActorMP1::RenderModelData(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  NModelDataMP1::EWhichModel which = CModelDataMP1::GetRenderingModel(mgr);
  if (mModelData->HasCustomModel(NModelDataMP1::kWM_Frozen) && IsFrozen() &&
      (which == NModelDataMP1::kWM_Normal || which == NModelDataMP1::kWM_Thermal)) {
    which = NModelDataMP1::kWM_Frozen;
  } else if (which == NModelDataMP1::kWM_ThermalHot) {
    if (mModelData->GetSortThermal()) {
      const SModelThermalParams params = SModelThermalParams::OverrideWithThermalHeat(
          mDrawFlags.GetColor().GetAlpha(), mThermalHeat);
      mModelData->RenderThermal(*gameLogic.RenderCommandState(), GetTransform(), params,
                                mDrawFlags);
      return;
    }
    if (gameLogic.mThermalColdScale2 > 0.0001f &&
        mDrawFlags.GetTrans() == CModelFlagsMPT::kT_Opaque) {
      const float scale = gameLogic.mThermalColdScale2;
      const float both = scale * (scale + gameLogic.mThermalColdScale1);
      const float add = scale < both ? both : scale;
      const CModelFlagsMPT flags = mDrawFlags.WithColorAdd(CColor4f(add, add, add, 1.f));
      mModelData->Render(*gameLogic.RenderCommandState(), which, GetTransform(), flags, nullptr);
      return;
    }
  }
  if (mAlpha.valid()) {
    const CModelFlagsMPT flags =
        CModelFlagsMPT::AlphaBlended(CColor4f(1.f, 1.f, 1.f, *mAlpha))
            .SetWriteZBufferBeforeRender(true, false)
            .DepthCompareUpdate(true, true)
            .WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_Unknown12));
    mModelData->Render(*gameLogic.RenderCommandState(), which, GetTransform(), flags, nullptr);
  } else {
    mModelData->Render(*gameLogic.RenderCommandState(), which, GetTransform(), mDrawFlags,
                       nullptr);
  }
}

void CActorMP1::RenderParticleEffects(const CStateManager& mgr) const {
  if (!mModelData->HasAnimation()) {
    return;
  }
  if (const CParticleFxManager* particles = ParticleFx()) {
    const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
    for (int i = 0; i < particles->GetCount(); ++i) {
      const CParticleFxInst* inst = particles->GetInst(i);
      if (inst->GetGen()->GetSystemEnabled()) {
        NParticleUtilsMP1::render_particle(mgr, *gameLogic.RenderCommandState(), *inst->GetGen(),
                                           mParticleThermalHeat);
      }
    }
  }
}

float CActorMP1::GetYaw() const { return NEntityUtils::GetYaw(*EntityGOC()); }

float CActorMP1::GetPitch() const { return NEntityUtils::GetPitch(*EntityGOC()); }

float CActorMP1::GetRoll() const { return NEntityUtils::GetRoll(*EntityGOC()); }

CHealthInfoMP1* CActorMP1::HealthInfo(CStateManager& mgr) { return nullptr; }

const CDamageVulnerabilityMP1* CActorMP1::GetDamageVulnerability() const {
  return &CDamageVulnerabilityMP1::sNormalVulnerability;
}

const CDamageVulnerabilityMP1*
CActorMP1::GetDamageVulnerability(TUniqueId sender, const CVector3f& pos, const CVector3f& dir,
                                  const CDamageInfoMP1& info) const {
  return GetDamageVulnerability();
}

bool CActorMP1::RS14_ForceFailCanDamageTest() const { return false; }

rstl::optional_object< CAABox > CActorMP1::GetTouchBounds() const {
  return rstl::optional_object< CAABox >();
}

void CActorMP1::Touch(CActorMP1& other, CStateManager& mgr) {}

void CActorMP1::SetUseInSortedLists(bool use) {
  mUseInSortedLists = use;
  UpdateOwnerInSortedLists();
}

bool CActorMP1::GetCallTouch() const { return mCallTouch; }

void CActorMP1::SetCallTouch(bool call) {
  mCallTouch = call;
  UpdateOwnerCanTouch();
}

void CActorMP1::AddMaterial(EMaterialTypesMP1 m1, CStateManager& mgr) {
  if (mMaterial.HasMaterial(m1)) {
    return;
  }
  mMaterial.Add(m1);
  MaterialsChanged(mgr);
}

void CActorMP1::AddMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, CStateManager& mgr) {
  if (mMaterial.HasMaterial(m1) && mMaterial.HasMaterial(m2)) {
    return;
  }
  mMaterial.Add(CMaterialListMP1(m1, m2));
  MaterialsChanged(mgr);
}

void CActorMP1::AddMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3, CStateManager& mgr) {
  if (mMaterial.HasMaterial(m1) && mMaterial.HasMaterial(m2) && mMaterial.HasMaterial(m3)) {
    return;
  }
  mMaterial.Add(CMaterialListMP1(m1, m2, m3));
  MaterialsChanged(mgr);
}

void CActorMP1::AddMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3, EMaterialTypesMP1 m4, CStateManager& mgr) {
  if (mMaterial.HasMaterial(m1) && mMaterial.HasMaterial(m2) && mMaterial.HasMaterial(m3) && mMaterial.HasMaterial(m4)) {
    return;
  }
  mMaterial.Add(CMaterialListMP1(m1, m2, m3, m4));
  MaterialsChanged(mgr);
}

void CActorMP1::AddMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3, EMaterialTypesMP1 m4, EMaterialTypesMP1 m5, CStateManager& mgr) {
  if (mMaterial.HasMaterial(m1) && mMaterial.HasMaterial(m2) && mMaterial.HasMaterial(m3) && mMaterial.HasMaterial(m4) && mMaterial.HasMaterial(m5)) {
    return;
  }
  mMaterial.Add(CMaterialListMP1(m1, m2, m3, m4, m5));
  MaterialsChanged(mgr);
}

void CActorMP1::RemoveMaterial(EMaterialTypesMP1 m1, CStateManager& mgr) {
  if (!mMaterial.HasMaterial(m1)) {
    return;
  }
  mMaterial.Remove(m1);
  MaterialsChanged(mgr);
}

void CActorMP1::RemoveMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, CStateManager& mgr) {
  if (!mMaterial.HasMaterial(m1) && !mMaterial.HasMaterial(m2)) {
    return;
  }
  mMaterial.Remove(CMaterialListMP1(m1, m2));
  MaterialsChanged(mgr);
}

void CActorMP1::RemoveMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3, CStateManager& mgr) {
  if (!mMaterial.HasMaterial(m1) && !mMaterial.HasMaterial(m2) && !mMaterial.HasMaterial(m3)) {
    return;
  }
  mMaterial.Remove(CMaterialListMP1(m1, m2, m3));
  MaterialsChanged(mgr);
}

void CActorMP1::RemoveMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3, EMaterialTypesMP1 m4, CStateManager& mgr) {
  if (!mMaterial.HasMaterial(m1) && !mMaterial.HasMaterial(m2) && !mMaterial.HasMaterial(m3) && !mMaterial.HasMaterial(m4)) {
    return;
  }
  mMaterial.Remove(CMaterialListMP1(m1, m2, m3, m4));
  MaterialsChanged(mgr);
}

void CActorMP1::RemoveMaterial(EMaterialTypesMP1 m1, EMaterialTypesMP1 m2, EMaterialTypesMP1 m3, EMaterialTypesMP1 m4, EMaterialTypesMP1 m5, CStateManager& mgr) {
  if (!mMaterial.HasMaterial(m1) && !mMaterial.HasMaterial(m2) && !mMaterial.HasMaterial(m3) && !mMaterial.HasMaterial(m4) && !mMaterial.HasMaterial(m5)) {
    return;
  }
  mMaterial.Remove(CMaterialListMP1(m1, m2, m3, m4, m5));
  MaterialsChanged(mgr);
}

void CActorMP1::SetMaterialList(CStateManager& mgr, const CMaterialListMP1& list) {
  if (mMaterial.GetValue() == list.GetValue()) {
    return;
  }
  mMaterial = list;
  MaterialsChanged(mgr);
}

void CActorMP1::MaterialListChanged(CStateManager& mgr) {}

EWeaponCollisionResponseTypes
CActorMP1::GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos, const CVector3f& dir,
                                    const CWeaponModeMP1& mode, int attributes) const {
  return kWCR_OtherProjectile;
}

bool CActorMP1::ShouldUseCollisionActorOwnerForResponseType() const { return false; }

CVector3f CActorMP1::GetOrbitPosition(const CStateManager& mgr) const { return GetTranslation(); }

CVector3f CActorMP1::GetAimPosition(const CStateManager& mgr, float dt) const {
  return GetTranslation();
}

CVector3f CActorMP1::GetHomingPosition(const CStateManager& mgr, float dt) const {
  return GetAimPosition(mgr, dt);
}

float CActorMP1::GetScanObjectIndicatorOffset(const CStateManager& mgr) const {
  const CAABox bounds =
      HasAnimation() ? mModelData->GetAnimationData()->GetBoundsWS() : mRenderBounds;
  const float width = bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX();
  const float height = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
  const float depth = bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ();
  float largest = width < height ? height : width;
  largest = depth < largest ? largest : depth;
  return largest * 0.5f;
}

CVector3f CActorMP1::GetScanObjectIndicatorPosition(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const CGameCameraMP1& camera = gameLogic.GetCameraManager()->GetCurrentCamera(mgr);
  const CVector3f orbit = GetOrbitPosition(mgr);
  const CVector3f eye = gameLogic.GetCameraManager()->GetCurrentCamera(mgr).GetTranslation();
  const CVector3f toEye(eye.GetX() - orbit.GetX(), eye.GetY() - orbit.GetY(),
                        eye.GetZ() - orbit.GetZ());
  const float distance = toEye.Magnitude();
  if (__builtin_fabsf(distance) < 1e-5f) {
    return orbit;
  }
  const float limit = CMath::FastMax(distance - camera.GetNearClipDistance() - 0.1f, 0.f);
  const float offset = GetScanObjectIndicatorOffset(mgr);
  const float scale = (offset < limit ? offset : limit) / distance;
  return CVector3f(orbit.GetX() + toEye.GetX() * scale, orbit.GetY() + toEye.GetY() * scale,
                   orbit.GetZ() + toEye.GetZ() * scale);
}

CVector3f CActorMP1::GetScanObjectCollisionPosition(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  const CVector3f orbit = GetOrbitPosition(mgr);
  const CGameCameraMP1& camera = gameLogic.GetCameraManager()->GetCurrentCamera(mgr);
  const CVector3f eye = camera.GetTranslation();
  CVector3f toEye(eye.GetX() - orbit.GetX(), eye.GetY() - orbit.GetY(),
                  eye.GetZ() - orbit.GetZ());
  if (!toEye.IsNormalizable()) {
    return orbit;
  }
  const float limit = toEye.NormalizeWithMagnitude() - camera.GetNearClipDistance() - 0.1f;
  const float offset = CMath::FastMax(0.5f, GetScanObjectIndicatorOffset(mgr));
  const float distance = CMath::FastMin(offset, limit);
  const CVector3f dir = toEye.AsNormalized();
  return CVector3f(orbit.GetX() + dir.GetX() * distance, orbit.GetY() + dir.GetY() * distance,
                   orbit.GetZ() + dir.GetZ() * distance);
}

void CActorMP1::SetSkinnedModel(const CObjectId& model) {
  if (model != gkInvalidAssetId) {
    mModelData->AnimationData()->SetSkinnedModel(model);
  }
}

void CActorMP1::SetIceDarkeningFactor(float factor) { mIceDarkeningFactor = factor; }

const CMaterialFilterMP1& CActorMP1::GetMaterialFilter() const { return mMaterialFilter; }

void CActorMP1::SetMaterialFilter(CStateManager& mgr, const CMaterialFilterMP1& filter) {
  mMaterialFilter = filter;
  MaterialFilterChanged(mgr);
}

void CActorMP1::MaterialFilterChanged(CStateManager& mgr) {}

void CActorMP1::SetActive(bool active) {
  mNotInSortedLists = true;
  mTransformDirty = true;
  mShadowDirty = true;
  SetRenderActive(active);
  CEntityMP1::SetActive(active);
  UpdateOwnerCanTouch();
}

void CActorMP1::OnAreaIdChanged(CStateManager& mgr, TAreaId area) {
  if (HasModelData()) {
    mModelData->SetCurrentAreaId(mgr, area);
  }
}

uchar CActorMP1::GetGroupId() const { return HasModelData() ? mModelData->GetGroupId() : 0; }

void CActorMP1::AddPreventRenderRequest() {
  if (mPreventRenderRequests++ >= 0) {
    EnableCharacterEvents(false);
  }
}

void CActorMP1::RemovePreventRenderRequest() {
  if (--mPreventRenderRequests <= 0) {
    EnableCharacterEvents(true);
  }
}

void CActorMP1::ApplyCinematicRoot() {
  if (!HasAnimation()) {
    return;
  }
  CChar* character = mModelData->AnimationData()->GetChar();
  if (character == nullptr) {
    return;
  }
  const int anchor = character->GetActiveAnchor();
  const int root = character->GetNodeId(rstl::string_l("cinematic_root"), NAnim::kAS_Any);
  if (root == -1) {
    return;
  }
  character->BuildPose();
  const CTransform4f anchorXf = character->GetTransform(anchor).AsOrthonormalized();
  const CTransform4f rootXf = character->GetTransform(root).AsOrthonormalized();
  SetTransform(GetTransform() * (rootXf.GetInverse() * anchorXf));
}

void CActorMP1::SetTransform(const CTransform4f& xf) { EntityGOC()->SetTransform(xf); }

void CActorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Activate:
    if (!mActive) {
      mTime = NRenderUtilMPT::GetSecondsMod900();
    }
    break;
  case kSM_Deactivate:
    StopLoopedSounds();
    break;
  case kSM_Registered:
    if (mScanObjectInfo.get() != nullptr) {
      AddMaterial(kMT_Scannable, mgr);
    } else {
      RemoveMaterial(kMT_Scannable, mgr);
    }
    if (HasAnimation()) {
      CAnimDataMP1* anim = mModelData->AnimationData();
      ConnectUserEvents(mgr);
      anim->InitializeEffects(mgr, GetAreaIdForPersistence(), mModelData->GetScale());
    }
    break;
  case kSM_Deleted:
    StopLoopedSounds();
    RemoveAudioEmitter();
    if (HasAnimation()) {
      mModelData->AnimationData()->Shutdown(*EntityGOC(), mgr);
    }
    mShadow.reset();
    mModelData.reset();
    mUserEventConnection.reset();
    mTransformChanged.Clear();
    break;
  case kSM_InitializedInArea: {
    CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
    for (const SConnection* it = GetConnectionList().begin(); it != GetConnectionList().end();
         ++it) {
      if (it->mEvent == TranslateScriptStateToEvent(kSS_Default, true)) {
        const CActorMP1* actor = TCastToPtr< CActorMP1 >(
            gameLogic.ObjectById(gameLogic.GetIdForScript(it->GetTarget())));
        if (actor != nullptr && mDrawParent == kInvalidUniqueId) {
          mDrawParent = actor->GetUniqueId();
        }
      }
    }
    InstallAudioEmitter();
    break;
  }
  case kSM_AddSplashInhabitant:
    SetInFluid(true, sender);
    break;
  case kSM_RemoveSplashInhabitant:
    SetInFluid(false, sender);
    break;
  default:
    break;
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

// It can be in four at once; the one entered last counts.
void CActorMP1::SetInFluid(bool in, TUniqueId fluid) {
  if (in) {
    if (mFluidIds[0] != fluid && mFluidIds[1] != fluid && mFluidIds[2] != fluid &&
        mFluidIds[3] != fluid) {
      mFluidIds[3] = mFluidIds[2];
      mFluidIds[2] = mFluidIds[1];
      mFluidIds[1] = mFluidIds[0];
      mFluidIds[0] = fluid;
      if (mFluidCounter < 4) {
        ++mFluidCounter;
      }
    }
  } else {
    for (int i = 0; i < 4; ++i) {
      if (mFluidIds[i] == fluid) {
        for (int j = i; j < 3; ++j) {
          mFluidIds[j] = mFluidIds[j + 1];
        }
        mFluidIds[3] = kInvalidUniqueId;
        --mFluidCounter;
        break;
      }
    }
  }
  mFluidId = mFluidIds[0];
}

CAABox CActorMP1::GetSortingBounds(const CStateManager& mgr) const { return mRenderBounds; }

CVector3f CActorMP1::GetTranslationForScanRange(const CStateManager& mgr) const {
  return GetTranslation();
}

void CActorMP1::FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) {}

void CActorMP1::OnScanStateChange(EScanState state, CStateManager& mgr) {
  switch (state) {
  case kSS_Start:
    SendScriptMsgs(kSS_ScanStart, mgr, kSM_None);
    break;
  case kSS_Processing:
    SendScriptMsgs(kSS_ScanProcessing, mgr, kSM_None);
    break;
  case kSS_Done:
    SendScriptMsgs(kSS_ScanDone, mgr, kSM_None);
    break;
  }
}

CScannableObjectInfoMP1* CActorMP1::GetScannableObjectInfo() const {
  return mScanObjectInfo.get() != nullptr ? mScanObjectInfo->TryCache() : nullptr;
}

void CActorMP1::MoveScannableObjectInfoToActor(CActorMP1* actor, CStateManager& mgr) {
  if (actor != nullptr) {
    actor->mScanObjectInfo = rstl::move(mScanObjectInfo);
    actor->AddMaterial(kMT_Scannable, mgr);
    RemoveMaterial(kMT_Scannable, mgr);
  }
}

bool CActorMP1::IsScannable() const { return mMaterial.HasMaterial(kMT_Scannable); }

void CActorMP1::SetMuted(bool muted) {
  mMuted = muted;
  if (CChar* character = Character()) {
    character->EnableAudioEvents(!muted);
  }
  if (mMuted) {
    PauseLoopedSounds();
  } else {
    UnpauseLoopedSounds();
  }
}

void CActorMP1::SetVolume(uchar volume) {
  mMaxVolume = volume;
  CAudioHandle handle = mTrackedSfxHandle;
  if (handle.IsValid()) {
    handle.SetTransform(GetTransform());
    handle.SetVolume(NAxal::ConvertMIDICCToScale(mMaxVolume));
  }
}

void CActorMP1::SetSoundEventPitchBend(int bend) {
  mEnablePitchBend = true;
  mPitchBend = bend;
  if (mTrackedSfxHandle.IsValid()) {
    mTrackedSfxHandle.SetPitchBend(NAxal::ConvertMIDIBendToNormalized(bend));
  }
}

void CActorMP1::ClearSoundEventPitchBend() { mEnablePitchBend = false; }

CAudioHandle CActorMP1::GetTrackedEmitterHandle() const { return mTrackedSfxHandle; }

CTransform4f CActorMP1::GetLocatorTransform(int node) const {
  return mModelData->GetLocatorTransform(node);
}

CTransform4f CActorMP1::GetLocatorTransform(const CInt32POINodeMP1& node) const {
  return mModelData->GetLocatorTransform(node.GetLocator());
}

CTransform4f CActorMP1::GetLocatorTransform(const rstl::string& name) const {
  return mModelData->GetLocatorTransform(name);
}

CTransform4f CActorMP1::GetScaledLocatorTransform(int node) const {
  return mModelData->GetScaledLocatorTransform(node);
}

CTransform4f CActorMP1::GetScaledLocatorTransform(const rstl::string& name) const {
  return mModelData->GetScaledLocatorTransform(name);
}

void CActorMP1::SetTranslation(const CVector3f& translation) {
  EntityGOC()->SetTranslation(translation);
}

void CActorMP1::SetScale(const CVector3f& scale) { EntityGOC()->SetScale(scale); }

void CActorMP1::CreateShadowIfNeeded() {
  if (mShadow.get() == nullptr && HasModelData()) {
    mShadow.reset(NEW CSimpleShadowMP1(NSimpleShadow::EDecalMode(1),
                                       NSimpleShadow::default_shadow_map_resolution(), 1.f, 1.f,
                                       20.f));
  }
}

bool CActorMP1::CanPrerenderUnsortedParts() const {
  return mActive && HasModelData() && IsOpaque(mDrawFlags) && !mModelData->HasAnimation() &&
         mModelData->HasStaticModel();
}

uint CActorMP1::GetAudioEmitterId() const { return CSfxManager::GetEmitterId(*mOwner); }

void CActorMP1::EntityGOCTransformChangedCallback(const CEntityGOC& entity) {
  mNotInSortedLists = true;
  mTransformDirty = true;
  CAudioManager::UpdateLeafEmitter(CSfxManager::GetEmitterId(*mOwner), entity.GetAreaAssetId(),
                                   GetAudioEmitterTransform());
}

CTransform4f CActorMP1::GetAudioEmitterTransform() const { return GetTransform(); }

float CActorMP1::GetAudioEmitterRadius() const { return 0.f; }

NAudioManager::EEmitterCategory CActorMP1::GetAudioEmitterCategory() const {
  return NAudioManager::EEmitterCategory(1);
}

void CActorMP1::InstallAudioEmitter() {
  CAudioManager::RegisterLeafEmitter(GetAudioEmitterCategory(), CSfxManager::GetEmitterId(*mOwner),
                                     EntityGOC()->GetAreaAssetId(), GetAudioEmitterTransform(),
                                     GetAudioEmitterRadius());
}

void CActorMP1::RemoveAudioEmitter() {
  CAudioManager::UnregisterLeafEmitter(CSfxManager::GetEmitterId(*mOwner),
                                       EntityGOC()->GetAreaAssetId());
}

CTransform4f CActorMP1::GetTransformWithScale() const {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const CVector3f& scale = EntityGOC()->Placement().mScale;
  const float x = scale.GetX();
  const float y = scale.GetY();
  const float z = scale.GetZ();
  return CTransform4f(xf.Get(0, 0) * x, xf.Get(0, 1) * y, xf.Get(0, 2) * z, xf.Get(0, 3),
                      xf.Get(1, 0) * x, xf.Get(1, 1) * y, xf.Get(1, 2) * z, xf.Get(1, 3),
                      xf.Get(2, 0) * x, xf.Get(2, 1) * y, xf.Get(2, 2) * z, xf.Get(2, 3));
}

const CVector3f& CActorMP1::GetScale() const { return EntityGOC()->Placement().mScale; }

const CChar* CActorMP1::GetCharacter() const {
  return mModelData.get() != nullptr ? mModelData->GetAnimationData()->GetChar() : nullptr;
}

void CActorMP1::SetCalculateRenderBoundsWithoutRender(bool calculate) {
  mOwner->mBoundsWithoutRender = calculate;
}

// Whether they moved since the shadow was drawn.
bool CActorMP1::UpdateBoundsUsedForShadow(const TShadowSources& sources) {
  rstl::reserved_vector< CAABox, 2 > bounds;
  for (const NSimpleShadow::SModelInfo& source : sources) {
    bounds.push_back(source.mModel->GetBoundsWS(source.mTransform));
  }
  bool moved = mBoundsUsedForShadow.size() != bounds.size();
  for (int i = 0; !moved && i < bounds.size(); ++i) {
    moved = !close_enough(mBoundsUsedForShadow[i].GetMinPoint(), bounds[i].GetMinPoint(), 0.05f) ||
            !close_enough(mBoundsUsedForShadow[i].GetMaxPoint(), bounds[i].GetMaxPoint(), 0.05f);
  }
  if (moved) {
    mBoundsUsedForShadow = bounds;
  }
  return moved;
}

void CActorMP1::Notify_GameStateNoTimerUpdates() {
  if (HasModelData()) {
    mModelData->PauseAnimatedUV();
  }
}

void CActorMP1::Notify_GameStateNormal() {
  if (HasModelData()) {
    mModelData->UnpauseAnimatedUV();
  }
}

CActorMP1::EDecalClassification CActorMP1::GetDecalClassification() const { return kDC_Unknown0; }

void CActorMP1::PreThink(float dt, CStateManager& mgr) {}

void CActorMP1::NotifyDamageEvent(CStateManager& mgr, const TUniqueId& a, const TUniqueId& b,
                                  const CDamageInfoMP1& info, float damage, bool c,
                                  const CVector3f& d, const CVector3f& e) {}

bool CActorMP1::IsFrozen() const { return false; }

void CActorMP1::RenderDebugLocators(const CStateManager& mgr) const {}
