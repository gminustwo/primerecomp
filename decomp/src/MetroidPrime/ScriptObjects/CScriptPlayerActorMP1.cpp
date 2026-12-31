#include "MetroidPrime/ScriptObjects/CScriptPlayerActorMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CActorModelParticlesMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CSimpleShadowMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerResMP1.hpp"

static const char* const skGunLocator = "GUN_LCTR";

CScriptPlayerActorMP1::CScriptPlayerActorMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, const CAnimResMPT& animation, const CModelDataMP1& model,
    const CAABox& box, bool setBoundingBox, const CMaterialListMP1& materials, float mass, float zMomentum,
    const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& actor,
    bool loop, uint flags, CPlayerStateMP1::EBeamId beam, EObjectActivationType activation, bool b1, bool b2, float f3)
: CScriptActorMP1(info, xf, model, box, materials, mass, zMomentum, health, vulnerability, actor, loop, 0, 1.f, false,
                  false, false, false, NActorMP1::EReceiveShadowDecal(0), NActorMP1::EReceiveDecal(0), false, false,
                  false, 1.f, true)
, mAnimRes(animation)
, mBeam(beam)
, mSuit(CPlayerStateMP1::kPS_Invalid)
, mLoadedBeam(CPlayerStateMP1::kBI_Invalid)
, mLoadedSuit(CPlayerStateMP1::kPS_Invalid)
, x4e0_(0)
, mFlags(flags)
, mSetBoundingBox(setBoundingBox)
, mDeferInitialSuit(false)
, mDeferSecondSuit(false)
, mGunLoading(false)
, mSuitLoading(false)
, mLoading(true)
, mEnableLoading(true)
, mDeferLoad(false)
, mAreaTrackingLoad(false)
, mNextPlayerActor(kInvalidUniqueId)
, mActivationType(activation)
, mActivator(kInvalidUniqueId)
, mLinkedPlayerActorId(kInvalidUniqueId)
, mCinematicRootQueued(b1)
, mInAnimatedCinematic(false)
, mCastsShadow(b2)
, mFadeAlpha(1.f)
, mShadowDepthBias(f3)
, mActorParameters(actor) {
  SetRenderActive(true);
  SetIsPlayerActor(true);
}

CScriptPlayerActorMP1::~CScriptPlayerActorMP1() {}

void CScriptPlayerActorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered: {
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    const CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
    exclude.Add(kMT_Player);
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(include, exclude));
    break;
  }
  case kSM_InitializedInArea:
    mDeferLoad = true;
    if (mFlags & 8) {
      logic.AreaGameLogic(GetAreaId())->AddPlayerActorsLoading(1);
      mAreaTrackingLoad = true;
    }
    if (GetActive()) {
      EnableRenderFx(mgr, true);
      PlayerActorToTouchList(mgr, true);
    }
    ConnectToLinkedPlayerActor(mgr);
    break;
  case kSM_Activate:
    if (!GetActive() && mActivationType == kOAT_Unknown0) {
      Activate(mgr);
      mActivatedSignal.Send(mgr, kEAT_Activated);
    }
    break;
  case kSM_Increment:
    if (mFlags & 1) {
      mDeferInitialSuit = false;
      mDeferSecondSuit = true;
      logic.GetPlayer()->AsyncLoadSuit(mgr);
    }
    break;
  case kSM_Deactivate:
    if (mActivationType == kOAT_Unknown0) {
      Deactivate(mgr);
      mActivatedSignal.Send(mgr, kEAT_Deactivated);
    }
    if (!(mFlags & 4)) {
      break;
    }
  case kSM_Reset:
    if (msg == kSM_Reset || GetActive()) {
      Reset(mgr);
      SetActive(false);
    }
    break;
  case kSM_Deleted:
    PlayerActorToTouchList(mgr, false);
    mGunModelData.reset();
    mSecondSuitModelData.reset();
    mActivatorSlot.reset();
    mActivatedSignal.DisconnectAll();
    break;
  default:
    break;
  }
  CScriptActorMP1::AcceptScriptMsg(msg, id, mgr);
}

void CScriptPlayerActorMP1::EnableRenderFx(CStateManager& mgr, bool enable) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (enable) {
    const CEnvFxManagerMP1* const envFx = logic.GetEnvFxManager();
    if (envFx->IsEffectActive(NGameAreaMP1::kEFX_Rain) && HasModelData() && envFx->GetRainMagnitude() > 0.f) {
      logic.GetActorModelParticles()->StartRainSplashes(*this, mgr, 250, 10, 1.2f);
    }
  } else {
    logic.GetActorModelParticles()->StopRainSplashes(*this);
  }
}

// All of them that are active are in a list.
void CScriptPlayerActorMP1::PlayerActorToTouchList(CStateManager& mgr, bool add) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const TUniqueId selfId = GetUniqueId();
  if (!add && logic.GetPlayerActorHead() == selfId) {
    logic.SetPlayerActorHead(mNextPlayerActor);
    mNextPlayerActor = kInvalidUniqueId;
    return;
  }
  TUniqueId id = logic.GetPlayerActorHead();
  CScriptPlayerActorMP1* previous = nullptr;
  while (id != kInvalidUniqueId) {
    if (id == selfId) {
      if (previous != nullptr && !add) {
        previous->mNextPlayerActor = mNextPlayerActor;
        mNextPlayerActor = kInvalidUniqueId;
      }
      return;
    }
    CScriptActorMP1* const actor = TCastToPtr< CScriptActorMP1 >(logic.ObjectById(id));
    if (actor != nullptr && actor->IsPlayerActor()) {
      previous = static_cast< CScriptPlayerActorMP1* >(actor);
      id = previous->mNextPlayerActor;
    } else {
      mNextPlayerActor = kInvalidUniqueId;
      break;
    }
  }
  if (add) {
    mNextPlayerActor = logic.GetPlayerActorHead();
    logic.SetPlayerActorHead(selfId);
  }
}

void CScriptPlayerActorMP1::ConnectToLinkedPlayerActor(CStateManager& mgr) {
  if (mActivator == kInvalidUniqueId) {
    return;
  }
  if (CScriptPlayerActorMP1* const actor =
          TCastToPtr< CScriptPlayerActorMP1 >(GameLogicMP1(mgr).ObjectById(mActivator))) {
    mActivatorSlot = actor->ConnectActivatedSignal(TFunctorR< void, CStateManager&, EEventActivationType >(
        this, &CScriptPlayerActorMP1::OnActivatedSignal));
    actor->mLinkedPlayerActorId = GetOwnerGOC()->EntityGOC()->GetEntityUniqueId();
    actor->AddPreventRenderRequest();
  }
}

void CScriptPlayerActorMP1::Activate(CStateManager& mgr) {
  if (mFlags & 1) {
    StartAsyncLoadSuit(GetNextSuitId(mgr));
  }
  PlayerActorToTouchList(mgr, true);
  EnableRenderFx(mgr, true);
  mEnableLoading = true;
}

void CScriptPlayerActorMP1::Deactivate(CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (!(mFlags & 0x10)) {
    PlayerActorToTouchList(mgr, false);
  }
  EnableRenderFx(mgr, false);
}

void CScriptPlayerActorMP1::Reset(CStateManager& mgr) {
  mLoadedBeam = CPlayerStateMP1::kBI_Invalid;
  mLoadedSuit = CPlayerStateMP1::kPS_Invalid;
  mGunModelData.reset();
  mSecondSuitModelData.reset();
  mFlags &= ~1;
  mDeferInitialSuit = false;
  mDeferSecondSuit = false;
  mGunLoading = false;
  mSuitLoading = false;
  mEnableLoading = false;
  SetModelData(CModelDataMP1(), mgr);
}

rstl::single_ptr< ISlot > CScriptPlayerActorMP1::ConnectActivatedSignal(
    TFunctorR< void, CStateManager&, EEventActivationType > callback) {
  return mActivatedSignal.Connect(callback);
}

void CScriptPlayerActorMP1::SetLinkedPlayerActorId(CStateManager& mgr, const TUniqueId& id) {
  if (id == kInvalidUniqueId) {
    return;
  }
  mActivationType = kOAT_LinkedPlayerActor;
  mActivator = id;
  if (mDeferLoad) {
    ConnectToLinkedPlayerActor(mgr);
  }
}

void CScriptPlayerActorMP1::QueueSettingCinematicRoot() {
  if (HasAnimation()) {
    mCinematicRootQueued = false;
    ApplyCinematicRoot();
  } else {
    mCinematicRootQueued = true;
  }
}

CTransform4f CScriptPlayerActorMP1::GetCameraTargetJointTransform(EForceBuildPose forceBuildPose) const {
  CChar* const character = AnimationData()->GetChar();
  if (character == nullptr) {
    return GetTransform();
  }
  const int node = character->GetNodeId(rstl::string_l("camera_target"), NAnim::EAttrSpace(3));
  if (forceBuildPose == kFBP_Yes) {
    character->BuildPose();
  }
  return character->GetTransform(node).AsOrthonormalized();
}

void CScriptPlayerActorMP1::AnimatedCinematicThink(CStateManager& mgr, float dt) {
  if (mInAnimatedCinematic) {
    DoThink(dt, mgr);
  }
}

void CScriptPlayerActorMP1::DoThink(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerStateMP1& playerState = *logic.GetPlayerState();
  if (mDeferLoad) {
    mDeferLoad = false;
    mDeferInitialSuit = true;
    mSuit = playerState.GetCurrentSuitRaw();
    StartAsyncLoadSuit(GetRenderSuit(mgr, mSuit));
  }
  if (!mSuitLoading && mLoadedSuit == CPlayerStateMP1::kPS_Phazon && (mFlags & 1)) {
    StartAsyncLoadSuit(GetNextSuitId(mgr));
    mEnableLoading = true;
  }
  if (mEnableLoading) {
    if (!(mFlags & 1)) {
      const CPlayerStateMP1::EPlayerSuit suit = GetRenderSuit(mgr, playerState.GetCurrentSuitRaw());
      if (suit != mLoadedSuit) {
        SetModelData(CModelDataMP1(), mgr);
        StartAsyncLoadSuit(suit);
        mDeferInitialSuit = true;
      }
    }
    StartAsyncLoadGun(mBeam != CPlayerStateMP1::kBI_Invalid ? mBeam : playerState.GetCurrentBeam());
    AsyncLoadGunComplete(mgr);
    AsyncLoadSuitComplete(mgr);
    if (!mLoading) {
      if (mGunLoading || mSuitLoading || !HasModelData()) {
        mLoading = true;
      }
    }
    if (mLoading && !mGunLoading && !mSuitLoading && HasModelData()) {
      if (mAreaTrackingLoad) {
        logic.AreaGameLogic(GetAreaId())->AddPlayerActorsLoading(-1);
        mAreaTrackingLoad = false;
      }
      mLoading = false;
      SendScriptMsgs(kSS_Arrived, mgr, kSM_None);
    }
  }
  CScriptActorMP1::Think(dt, mgr);
}

void CScriptPlayerActorMP1::Think(float dt, CStateManager& mgr) {
  if (!mInAnimatedCinematic) {
    DoThink(dt, mgr);
  }
}

void CScriptPlayerActorMP1::StartAsyncLoadSuit(CPlayerStateMP1::EPlayerSuit suit) {
  if (mLoadedSuit != suit) {
    mSuitLoading = true;
    mLoadedSuit = suit;
  }
}

CPlayerStateMP1::EPlayerSuit
CScriptPlayerActorMP1::GetRenderSuit(const CStateManager& mgr, CPlayerStateMP1::EPlayerSuit suit) const {
  if (GameLogicMP1(mgr).GetPlayerState()->IsRenderFusionSuit()) {
    switch (suit) {
    case CPlayerStateMP1::kPS_Power:
      return CPlayerStateMP1::EPlayerSuit(4);
    case CPlayerStateMP1::kPS_Gravity:
      return CPlayerStateMP1::EPlayerSuit(6);
    case CPlayerStateMP1::kPS_Varia:
      return CPlayerStateMP1::EPlayerSuit(7);
    case CPlayerStateMP1::kPS_Phazon:
      return CPlayerStateMP1::EPlayerSuit(8);
    default:
      break;
    }
  }
  return suit;
}

CPlayerStateMP1::EPlayerSuit CScriptPlayerActorMP1::GetNextSuitId(const CStateManager& mgr) const {
  CPlayerStateMP1::EPlayerSuit next = CPlayerStateMP1::kPS_Phazon;
  if (mFlags & 2) {
    switch (mSuit) {
    case CPlayerStateMP1::kPS_Gravity:
      next = CPlayerStateMP1::kPS_Varia;
      break;
    case CPlayerStateMP1::kPS_Phazon:
      next = CPlayerStateMP1::kPS_Gravity;
      break;
    default:
      next = CPlayerStateMP1::kPS_Power;
      break;
    }
  } else {
    switch (mSuit) {
    case CPlayerStateMP1::kPS_Power:
      next = CPlayerStateMP1::kPS_Varia;
      break;
    case CPlayerStateMP1::kPS_Varia:
      next = CPlayerStateMP1::kPS_Gravity;
      break;
    default:
      break;
    }
  }
  return GetRenderSuit(mgr, next);
}

void CScriptPlayerActorMP1::StartAsyncLoadGun(CPlayerStateMP1::EBeamId beam) {
  if (mLoadedBeam != beam) {
    mGunLoading = true;
    mLoadedBeam = beam;
  }
}

void CScriptPlayerActorMP1::AsyncLoadGunComplete(CStateManager&) {
  if (mGunLoading) {
    LoadGun();
    mGunLoading = false;
  }
}

void CScriptPlayerActorMP1::AsyncLoadSuitComplete(CStateManager& mgr) {
  if (!mSuitLoading) {
    return;
  }
  if (mDeferSecondSuit) {
    mDeferSecondSuit = false;
    LoadSecondSuit(mgr);
  } else if (mDeferInitialSuit) {
    mDeferInitialSuit = false;
    LoadInitialSuit(mgr);
  } else {
    return;
  }
  mSuitLoading = false;
}

CTransform4f CScriptPlayerActorMP1::GetGunTransform() const {
  return GetTransform() * GetModelData()->GetScaledLocatorTransform(rstl::string_l(skGunLocator));
}

void CScriptPlayerActorMP1::Render(const CStateManager& mgr) const {
  if (GetPreventRenderRequests() > 0) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CActorMP1::Render(mgr);
  if (!(GetModelFlags().GetColor().GetAlpha() > 0.f)) {
    return;
  }
  const bool phazonSuit =
      mAnimRes.GetCharacter().GetHash() ==
      CPlayerStateMP1::GetSuitTypeNameFromEnum(CPlayerStateMP1::kPS_Phazon).GetHash();
  if (phazonSuit) {
    const CModelFlagsMPT flags = CModelFlagsMPT::Normal().DepthCompareUpdate(true, false);
    GetModelData()->RenderSilhouette(*logic.RenderCommandState(), NModelDataMP1::kWM_Normal, GetTransform(),
                                     NRenderSilhouette::ESilhouetteType(1), flags, 0.35f);
  }
  if (HasGunModelData() && HasModelData()) {
    CGameRenderCommandState& state = *logic.RenderCommandState();
    const CModelFlagsMPT flags = GetModelFlags().GetColor().GetAlpha() < 1.f
                                     ? CModelFlagsMPT::AlphaBlended(GetModelFlags().GetColor().GetAlpha())
                                           .DepthCompareUpdate(true, true)
                                           .SetWriteZBufferBeforeRender(true, true)
                                     : GetModelFlags().DepthCompareUpdate(true, true);
    mGunModelData->Render(state, mgr, GetGunTransform(), flags, nullptr);
    if (phazonSuit) {
      const CModelFlagsMPT silhouetteFlags = CModelFlagsMPT::Normal().DepthCompareUpdate(true, false);
      mGunModelData->RenderSilhouette(state, NModelDataMP1::kWM_Normal, GetGunTransform(),
                                      NRenderSilhouette::ESilhouetteType(1), silhouetteFlags, 0.35f);
    }
  }
}

// Touches nothing any more.
void CScriptPlayerActorMP1::TouchModels(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TUniqueId id = mNextPlayerActor;
  while (id != kInvalidUniqueId) {
    const CScriptActorMP1* const actor = TCastToConstPtr< CScriptActorMP1 >(logic.GetObjectById(id));
    if (actor == nullptr) {
      return;
    }
    id = actor->IsPlayerActor() ? static_cast< const CScriptPlayerActorMP1* >(actor)->mNextPlayerActor
                                : kInvalidUniqueId;
  }
}

void CScriptPlayerActorMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  if (GetActive() && (mActivationType != kOAT_Unknown0 || !mActivatedSignal.HasCallbacks())) {
    CActorMP1::AddToRenderer(frustum, mgr);
  }
}

void CScriptPlayerActorMP1::LoadGun() {
  const CStaticResMPT res(gpTweakPlayerRes->GetCinematicBeamResId(mLoadedBeam), mAnimRes.GetScale());
  mGunModelData.reset(
      NEW CModelDataMP1(*GetOwnerGOC(), res, CModelLightingDataMP1::FromParams(mActorParameters)));
}

void CScriptPlayerActorMP1::LoadInitialSuit(CStateManager& mgr) {
  const CStringHashedCase& name = CPlayerStateMP1::GetSuitTypeNameFromEnum(mLoadedSuit);
  if (name.GetHash() == mAnimRes.GetCharacter().GetHash() && HasModelData() && GetModelData()->HasAnimation()) {
    return;
  }
  SetSuitName(name);
  const CModelDataMP1 model(mgr, *GetOwnerGOC(), mAnimRes, CAnimDataMP1::ETransformMode(0),
                            CModelLightingDataMP1::FromParams(mActorParameters));
  SetModelData(model, mgr);
  if (HasModelData() && mCastsShadow) {
    SetDrawShadow(true);
    Shadow()->SetLodParams(NSimpleShadow::resolve_global_shadow_map_lod_params());
    Shadow()->SetDepthBiasPushMeters(mShadowDepthBias);
  }
  if (mSetBoundingBox) {
    SetBoundingBox(mgr, GetModelData()->GetBounds(GetTransform().GetRotation()));
  }
  if (mCinematicRootQueued) {
    mCinematicRootQueued = false;
    ApplyCinematicRoot();
  }
}

void CScriptPlayerActorMP1::LoadSecondSuit(CStateManager& mgr) {
  SetSuitName(CPlayerStateMP1::GetSuitTypeNameFromEnum(mLoadedSuit));
  mSecondSuitModelData.reset(NEW CModelDataMP1(mgr, *GetOwnerGOC(), mAnimRes, CAnimDataMP1::ETransformMode(0),
                                               CModelLightingDataMP1::FromParams(mActorParameters)));
  const CStringHashedCase& name = CPlayerStateMP1::GetSuitTypeNameFromEnum(mLoadedSuit);
  const rstl::optional_object< CObjectId > model = AnimationData()->GetSubCharacterModelIdByName(name, true);
  if (model.valid()) {
    AnimationData()->SetSkinnedModel(*model);
  }
}

void CScriptPlayerActorMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) {
  CScriptActorMP1::PreRender(mgr, frustum);
}

void CScriptPlayerActorMP1::SetActive(bool active) {
  CPhysicsActorMP1::SetActive(active);
  SetRenderActive(true);
}

void CScriptPlayerActorMP1::OnActivatedSignal(CStateManager& mgr, EEventActivationType type) {
  if (type == kEAT_Activated) {
    SetActive(true);
    Activate(mgr);
  } else {
    Deactivate(mgr);
    Reset(mgr);
    SetTransform(GetOwnerGOC()->EntityGOC()->GetAreaTransform());
    SetActive(false);
  }
}

void CScriptPlayerActorMP1::SetFadeAlpha(float alpha) {
  float opacity = CMath::Clamp(0.f, alpha, 1.f);
  if (close_enough(opacity, 1.f)) {
    opacity = 1.f;
  }
  if (close_enough(opacity, mFadeAlpha)) {
    return;
  }
  mFadeAlpha = opacity;
  SetModelFlags(close_enough(opacity, 1.f)
                    ? CModelFlagsMPT::Normal()
                    : CModelFlagsMPT::AlphaBlended(CColor4f(1.f, 1.f, 1.f, opacity))
                          .WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_WriteZBufferFirst)));
}

CActorMP1::TShadowSources CScriptPlayerActorMP1::ResolveShadowSources() {
  TShadowSources sources;
  if (GetDrawShadow() && GetPreventRenderRequests() <= 0 && GetShadow() != nullptr && HasModelData() && GetActive()) {
    sources.push_back(NSimpleShadow::SModelInfo(GetModelData(), GetTransform()));
    if (HasGunModelData()) {
      sources.push_back(NSimpleShadow::SModelInfo(mGunModelData.get(), GetGunTransform()));
    }
  }
  return sources;
}

void* CScriptPlayerActorMP1::TypesMatch(int type) const {
  return type == kTI_CScriptPlayerActorMP1 ? const_cast< CScriptPlayerActorMP1* >(this)
                                           : CScriptActorMP1::TypesMatch(type);
}
