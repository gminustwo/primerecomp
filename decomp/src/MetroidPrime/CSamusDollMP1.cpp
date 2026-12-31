#include "MetroidPrime/CSamusDollMP1.hpp"

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/CDependencyGroup.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "rstl/string.hpp"

extern "C" float fmodf(float x, float y);

static const CVector3f skModelScale(0.9f, 0.9f, 0.9f);

// By suit, two for each.
static const int skSuitParts[8][2] = {{14, 15}, {8, 9},   {4, 5},   {12, 13},
                                      {18, 19}, {26, 27}, {22, 23}, {30, 31}};

static const char* const skBeamModels[] = {"CMDL_InvPowerBeam", "CMDL_InvIceBeam",
                                           "CMDL_InvWaveBeam", "CMDL_InvPlasmaBeam",
                                           "CMDL_InvPowerBeam"};
static const char* const skVisorModels[] = {
    "CMDL_InvVisor",       "CMDL_InvGravityVisor", "CMDL_InvVisor",       "CMDL_InvPhazonVisor",
    "CMDL_InvFusionVisor", "CMDL_InvFusionVisor",  "CMDL_InvFusionVisor", "CMDL_InvFusionVisor"};
static const char* const skFinModels[] = {
    "CMDL_InvPowerFins", "CMDL_InvPowerFins", "CMDL_InvPowerFins",   "CMDL_InvPowerFins",
    "CMDL_InvPowerFins", "CMDL_InvVariaFins", "CMDL_InvGravityFins", "CMDL_InvPhazonFins"};
static const char* const skSpiderBallGlows[] = {
    "BallInnerGlow_Power", "BallInnerGlow_Gravity", "BallInnerGlow_VariaWithSpiderBall",
    "BallInnerGlow_Phazon", "BallInnerGlow_Power", "BallInnerGlow_Gravity",
    "BallInnerGlow_Varia", "BallInnerGlow_Phazon"};
static const char* const skBallGlows[] = {"BallInnerGlow_Power", "BallInnerGlow_Gravity",
                                          "BallInnerGlow_Varia", "BallInnerGlow_Phazon"};

static const float skAspectRatio = 16.f / 9.f;
static const CVector3f skInitialOffset(0.f, 0.725f, -0.f);
static const float skFarZoom = 3.6f;
static const float skNearZoom = 2.2f;
static const float skMaxZoom = 4.f;

static const rstl::string skIntoBallAnim = rstl::string_l("B_intoball_item_samus");
static const rstl::string skOutOfBallAnim = rstl::string_l("B_outofball_item_samus");
static const rstl::string skReadyAnim = rstl::string_l("B_ready_itemscreen_samus");

static const rstl::string skSuitCharacters[] = {
    rstl::string_l("Power"),        rstl::string_l("Gravity"),
    rstl::string_l("Varia"),        rstl::string_l("Phazon"),
    rstl::string_l("Fusion"),       rstl::string_l("Fusion_Gravity"),
    rstl::string_l("Fusion_Varia"), rstl::string_l("Fusion_Phazon")};
static const rstl::string skBootsCharacters[] = {
    rstl::string_l("Power_Boots"),        rstl::string_l("Gravity_Boots"),
    rstl::string_l("Jump_Boots"),         rstl::string_l("Phazon_Boots"),
    rstl::string_l("Fusion_Boots"),       rstl::string_l("Fusion_Gravity_boots"),
    rstl::string_l("Fusion_Varia_boots"), rstl::string_l("Fusion_Phazon_boots")};
static const rstl::string skCharacters[] = {
    rstl::string_l("Power"),
    rstl::string_l("Power_Boots"),
    rstl::string_l("Varia"),
    rstl::string_l("Jump_Boots"),
    rstl::string_l("Varia_split_2"),
    rstl::string_l("Varia_split_3"),
    rstl::string_l("Gravity"),
    rstl::string_l("Gravity_Boots"),
    rstl::string_l("Gravity_split_2"),
    rstl::string_l("Gravity_split_3"),
    rstl::string_l("Phazon"),
    rstl::string_l("Phazon_Boots"),
    rstl::string_l("Phazon_split_2"),
    rstl::string_l("Phazon_split_3"),
    rstl::string_l("Power_split_2"),
    rstl::string_l("Power_split_3"),
    rstl::string_l("Fusion"),
    rstl::string_l("Fusion_Boots"),
    rstl::string_l("Fusion_split_2"),
    rstl::string_l("Fusion_split_3"),
    rstl::string_l("Fusion_Varia"),
    rstl::string_l("Fusion_Varia_Boots"),
    rstl::string_l("Fusion_Varia_split_2"),
    rstl::string_l("Fusion_Varia_split_3"),
    rstl::string_l("Fusion_Gravity"),
    rstl::string_l("Fusion_Gravity_Boots"),
    rstl::string_l("Fusion_Gravity_split_2"),
    rstl::string_l("Fusion_Gravity_split_3"),
    rstl::string_l("Fusion_Phazon"),
    rstl::string_l("Fusion_Phazon_Boots"),
    rstl::string_l("Fusion_Phazon_split_2"),
    rstl::string_l("Fusion_Phazon_split_3"),
};

// What makes the ball as large as it is in the game.
static inline float GetBallScale() {
  static const float skBallScale =
      1.f / (gpTweakPlayer->GetPlayerBallHalfExtent() + gpTweakPlayer->GetPlayerBallHalfExtent());
  return skBallScale;
}

static inline CVector3f GetBallEffectScale() {
  const float scale = GetBallScale() * 0.9f;
  return CVector3f(scale, scale, scale);
}

static inline TToken< CGenDescription > GetBallInnerGlow(CPlayerStateMP1::EPlayerSuit suit,
                                                         bool hasSpiderBall) {
  const char* name = "BallInnerGlow";
  if (gpResourceFactory->GetResourceIdByName("BallInnerGlow_Power") != nullptr) {
    name = (hasSpiderBall ? skSpiderBallGlows : skBallGlows)[suit];
  }
  return TToken< CGenDescription >(gpResourceStore->GetObj(name));
}

CSamusDollMP1::CSamusDollMP1(const CStateManager& mgr, const CDependencyGroup& suits,
                             const CDependencyGroup& ballSuits, CPlayerStateMP1::EPlayerSuit suit,
                             CPlayerStateMP1::EBeamId beam, bool hasSpiderBall,
                             bool hasGrappleBeam)
: mBallTransform(CTransform4f::Translate(
      CVector3f(0.f, gpTweakPlayer->GetPlayerBallHalfExtent() * GetBallScale(), -0.f)))
, mBallScaledTransform(mBallTransform * CTransform4f::Scale(skModelScale))
, mAlphaIn(0.f)
, mSuit(suit)
, mBeam(beam)
, mCompletedMorphball(false)
, mSelectedMorphball(false)
, mTotalTransitionTime(1.f)
, mRemTransitionTime(0.f)
, mSuitPulseFactor(0.f)
, mBeamPulseFactor(0.f)
, mGrapplePulseFactor(0.f)
, mBootsPulseFactor(0.f)
, mVisorPulseFactor(0.f)
, mBallPulseFactor(0.f)
, mFixedRot(CQuaternion::YawRotation(CRelAngle::FromRadians(CMath::skPi)))
, mFixedZoom(skFarZoom)
, mInterpStartOffset(skInitialOffset)
, mUserInterpRot(mFixedRot)
, mUserInterpZoom(skFarZoom)
, mProjection(
      SProjectionState::BuildPerspective(CAbsAngle::FromDegrees(55.f), skAspectRatio, 0.2f, 4096.f))
, mProjectionMatrix(CGraphicsMath::BuildProjectionMatrix(mProjection))
, mOffset(skInitialOffset)
, mUserRot(mFixedRot)
, mPitch(0.f)
, mYaw(CMath::skPi)
, mUserZoom(skFarZoom)
, mViewInterp(0.f)
, mSpiderBallGlass(gpResourceStore->GetObj(CMorphBallMP1::skGlassModels[suit].mCharacter))
, mBallGlowColorIdx((hasSpiderBall ? CMorphBallMP1::skSpiderBallColorIndices
                                   : CMorphBallMP1::skNormalBallColorIndices)[suit])
, mItemScreenSamus(gpResourceStore->GetObj("ANCS_ItemScreenSamus"))
, mBeamModel(gpResourceStore->GetObj(skBeamModels[beam]))
, mVisorModel(gpResourceStore->GetObj(skVisorModels[suit]))
, mGrappleModel(gpResourceStore->GetObj("CMDL_InvGrappleBeam"))
, mFinsModel(gpResourceStore->GetObj(skFinModels[suit]))
, mBallInnerGlow(rstl::move(GetBallInnerGlow(suit, hasSpiderBall)))
, mBallInnerGlowGen(NParticleUtilsMP1::elementgen_build(
      mgr.SceneManager()->GetMasterScene(), TLockedToken< CGenDescription >(mBallInnerGlow),
      NParticleUtilsMP1::build_params_non_random_seed(
          "SamusDoll_BallInnerGlow", mgr.GameData()->GetParticleExternalData())))
, mBallTransitionFlash(gpResourceStore->GetObj("MorphBallTransitionFlash"))
, mPanningSound(CAudioHandle::NullHandle())
, mRotatingSound(CAudioHandle::NullHandle())
, mZoomingSound(CAudioHandle::NullHandle())
, mHasSpiderBall(hasSpiderBall)
, mHasGrappleBeam(hasGrappleBeam)
, mPulseSuit(false)
, mPulseBeam(false)
, mPulseGrapple(false)
, mPulseBoots(false)
, mPulseVisor(false)
, mLoaded(false)
, mTouched(false) {
  NParticleUtilsMP1::elementgen_set_global_scale(*mBallInnerGlowGen, GetBallEffectScale());
  mSpiderBallGlass.Lock();
  mItemScreenSamus.Lock();
  mBeamModel.Lock();
  mVisorModel.Lock();
  mGrappleModel.Lock();
  if (suit > CPlayerStateMP1::kPS_Phazon) {
    mFinsModel.Lock();
  }
  mBallTransitionFlash.Lock();
  mTokens.reserve(suits.GetObjects().size() + ballSuits.GetObjects().size());
  for (const CObjectTag& tag : suits.GetObjects()) {
    CToken token = gpResourceStore->GetObj(tag);
    token.Lock();
    mTokens.push_back(token);
  }
  for (const CObjectTag& tag : ballSuits.GetObjects()) {
    CToken token = gpResourceStore->GetObj(tag);
    token.Lock();
    mTokens.push_back(token);
  }
}

CSamusDollMP1::~CSamusDollMP1() {
  SetShouldPanningSoundBePlaying(false);
  SetShouldZoomingSoundBePlaying(false);
  SetShouldRotatingSoundBePlaying(false);
}

static inline void PlayOrStop(CAudioHandle& handle, const CObjectId& sound, bool playing) {
  if (playing) {
    if (handle == CAudioHandle::NullHandle()) {
      handle = NMP1AudioUtils::CSfxManager::SfxStart(sound, 127, 64, true, 127, true, 0);
    }
  } else {
    handle.Stop();
    handle = CAudioHandle::NullHandle();
  }
}

void CSamusDollMP1::SetShouldPanningSoundBePlaying(bool playing) {
  PlayOrStop(mPanningSound, NMP1AudioSounds::SFXmap_x_pan_lp_00_looped, playing);
}

void CSamusDollMP1::SetShouldZoomingSoundBePlaying(bool playing) {
  PlayOrStop(mZoomingSound, NMP1AudioSounds::SFXmap_x_zoom_lp_00_looped, playing);
}

void CSamusDollMP1::SetShouldRotatingSoundBePlaying(bool playing) {
  PlayOrStop(mRotatingSound, NMP1AudioSounds::SFXmap_x_rotate_00_looped, playing);
}

[[gnu::noinline]] static CModelSceneNodeProxyMP1*
BuildModelNode(const CObjectId& model, const rstl::ncrc_ptr< CSceneProxy >& scene,
               IObjectStore* store, const char* name) {
  if (model == CObjectId::Invalid()) {
    return nullptr;
  }
  const CModelSceneNodeCreateData data(
      CRenderSceneNodeCreateData(name), store, model, CObjectId::Invalid(),
      CModelLightingData::Default(), NBakedLighting::SAtlasLookup(), SRenderMaterialOverrideData(),
      SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(), 0.f, uint(-1));
  CModelSceneNodeProxyMP1* const node =
      CModelSceneNodeProxyMP1::Build(scene, data, CTransform4f::skIdentity, true);
  node->Set92(1000);
  return node;
}

void CSamusDollMP1::Touch(const CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mTouched || !TryFinishLoad(mgr)) {
    return;
  }
  if (mSpiderBallGlassNode.get() == nullptr) {
    mSpiderBallGlassNode.reset(BuildModelNode(mSpiderBallGlass.GetObjectTag().GetId(), scene,
                                              gpResourceStore, "SamusDollBallGlass"));
    if (mSpiderBallGlassNode.get() == nullptr) {
      return;
    }
  }
  if (mBeamNode.get() == nullptr) {
    mBeamNode.reset(BuildModelNode(mBeamModel.GetObjectTag().GetId(), scene, gpResourceStore,
                                   "SamusDollGun"));
    if (mBeamNode.get() == nullptr) {
      return;
    }
  }
  if (mVisorNode.get() == nullptr) {
    mVisorNode.reset(BuildModelNode(mVisorModel.GetObjectTag().GetId(), scene, gpResourceStore,
                                    "SamusDollVisor"));
    if (mVisorNode.get() == nullptr) {
      return;
    }
    static const uint skVisorFadeSet =
        NMaterialInstance::generate_material_set_hash(rstl::string_l("visor_fade_set"));
    static const NMaterialInstance::CVariableBindingKey skVisorFade =
        NMaterialInstance::CVariableBindingKey::Generate(skVisorFadeSet, CFourCC('GVOC'));
    mVisorFade = skVisorFade;
    if (mVisorNode->GetMaterialVariableDesc(*mVisorFade) == nullptr) {
      mVisorFade.clear();
    }
  }
  if (mGrappleNode.get() == nullptr) {
    mGrappleNode.reset(BuildModelNode(mGrappleModel.GetObjectTag().GetId(), scene, gpResourceStore,
                                      "SamusDollGrapple"));
    if (mGrappleNode.get() == nullptr) {
      return;
    }
  }
  if (mFinsNode.get() == nullptr && mFinsModel.IsLocked()) {
    mFinsNode.reset(BuildModelNode(mFinsModel.GetObjectTag().GetId(), scene, gpResourceStore,
                                   "SamusDollFins"));
    if (mFinsNode.get() == nullptr) {
      return;
    }
  }
  mTouched = true;
}

[[gnu::always_inline]] static inline CModelDataMP1* BuildModelData(const CStateManager& mgr, const CAnimResMPT& res) {
  return NEW CModelDataMP1(mgr, mgr.SceneManager()->GetMasterScene(), res,
                           CAnimDataMP1::kTM_Unknown1, CModelLightingDataMP1::Default());
}

[[gnu::always_inline]] static inline CModelDataMP1* BuildSuitModelData(const CStateManager& mgr,
                                                const rstl::string& character) {
  return BuildModelData(
      mgr, CAnimResMPT(gpResourceFactory->GetResourceIdByName("ANCS_ItemScreenSamus")->GetId(),
                       CScale3f(0.9f, 0.9f, 0.9f), character, skReadyAnim, true));
}

bool CSamusDollMP1::TryFinishLoad(const CStateManager& mgr) {
  if (mLoaded) {
    return true;
  }
  if (!mItemScreenSamus.HasLoaded() || !mSpiderBallGlass.TryToCache() || !mBeamModel.TryToCache() ||
      !mVisorModel.TryToCache() || !mGrappleModel.TryToCache() || !mSpiderBallGlass.TryToCache() ||
      (mFinsModel.IsLocked() && !mFinsModel.TryToCache())) {
    return false;
  }
  for (const CToken& token : mTokens) {
    if (!token.HasLoaded()) {
      return false;
    }
  }
  mSuitModelData.reset(BuildSuitModelData(mgr, skSuitCharacters[mSuit]));
  for (int i = 0; i < 2; ++i) {
    const rstl::optional_object< CObjectId > model =
        mSuitModelData->AnimationData()->GetSubCharacterModelIdByName(
            CStringHashedCase(skCharacters[skSuitParts[mSuit][i]]), true);
    mSuitModelData->AnimationData()->EnableSkinnedModel(*model);
    mSuitModels.push_back(model);
  }
  mBootsModelData.reset(BuildSuitModelData(mgr, skBootsCharacters[mSuit]));
  const CMorphBallMP1::SBallModelInfo* const balls =
      mHasSpiderBall ? CMorphBallMP1::skSpiderBalls : CMorphBallMP1::skNormalBalls;
  const CAnimResMPT ball(gpResourceFactory->GetResourceIdByName(balls[mSuit].mCharacter)->GetId(),
                         CScale3f(0.9f, 0.9f, 0.9f), balls[mSuit].mAnimation.GetString(),
                         CAnimResMPT::skInvalidAnimation.GetString(), true);
  mBallModelData.reset(BuildModelData(mgr, ball));
  mLoaded = true;
  return true;
}

static inline float MoveFactor(float factor, bool up, float amount) {
  return up ? CMath::NeonMin(amount + factor, 1.f) : CMath::NeonMax(factor - amount, 0.f);
}

static inline void PlayAnimation(CAnimDataMP1& animData, int anim,
                                 CAnimPlaybackParmsMP1::ELoop loop) {
  animData.SetAnimation(CAnimPlaybackParmsMP1(anim, loop, false));
}

void CSamusDollMP1::Update(const CStateManager& mgr, CRandom16& random, float dt) {
  if (!mLoaded) {
    return;
  }
  const SCameraInfo camera = BuildCameraInfo();
  CParticleGen::SetCameraTransformById(CTransform4f::LookAt(camera.mPosition, camera.mTarget,
                                                            CVector3f::skUpVector, 1.9073486e-06f),
                                       mgr.GetType());
  const float step = dt * 2.f;
  mAlphaIn = CMath::NeonMin(step + mAlphaIn, 1.f);
  if (mRemTransitionTime > 0.f) {
    const float oldTime = mRemTransitionTime;
    mRemTransitionTime = CMath::NeonMax(oldTime - dt, 0.f);
    if (!mCompletedMorphball && mSelectedMorphball && oldTime >= mTotalTransitionTime - 0.5f &&
        mRemTransitionTime < mTotalTransitionTime - 0.5f) {
      mBallTransitionFlashGen.reset(NParticleUtilsMP1::elementgen_build(
          mgr.SceneManager()->GetMasterScene(),
          TLockedToken< CGenDescription >(mBallTransitionFlash),
          NParticleUtilsMP1::build_params_non_random_seed(
              "SamusDoll_MorphBallTransitionFlash", mgr.GameData()->GetParticleExternalData())));
      NParticleUtilsMP1::elementgen_set_global_scale(*mBallTransitionFlashGen,
                                                     GetBallEffectScale());
    }
    if (mRemTransitionTime == 0.f) {
      mCompletedMorphball = mSelectedMorphball;
      if (!mSelectedMorphball) {
        CAnimDataMP1* const suit = mSuitModelData->AnimationData();
        const int suitAnim = suit->GetAnimIdByName(CStringHashedCase(skReadyAnim));
        PlayAnimation(*mSuitModelData->AnimationData(), suitAnim, CAnimPlaybackParmsMP1::kL_Yes);
        CAnimDataMP1* const boots = mBootsModelData->AnimationData();
        const int bootsAnim = boots->GetAnimIdByName(CStringHashedCase(skReadyAnim));
        PlayAnimation(*mBootsModelData->AnimationData(), bootsAnim, CAnimPlaybackParmsMP1::kL_Yes);
      }
    }
  }
  mSuitPulseFactor = MoveFactor(mSuitPulseFactor, mPulseSuit, step);
  mBeamPulseFactor = MoveFactor(mBeamPulseFactor, mPulseBeam, step);
  mGrapplePulseFactor = MoveFactor(mGrapplePulseFactor, mPulseGrapple, step);
  mBootsPulseFactor = MoveFactor(mBootsPulseFactor, mPulseBoots, step);
  mVisorPulseFactor = MoveFactor(mVisorPulseFactor, mPulseVisor, step);
  mBallPulseFactor = MoveFactor(mBallPulseFactor, mCompletedMorphball, step);
  mSuitModelData->AdvanceAnimation(dt, mgr, random);
  mBootsModelData->AdvanceAnimation(dt, mgr, random);
  mBallModelData->AdvanceAnimation(dt, mgr, random);
  mBeamNode->SetAnimUvTime(NRenderUtilMPT::GetSecondsMod900());
  UpdateLights();
  NParticleUtilsMP1::elementgen_set_global_translation(*mBallInnerGlowGen,
                                                       mBallTransform.GetColumn(3));
  mBallInnerGlowGen->Update(dt, NParticle::TUpdateFlags(1));
  if (mBallTransitionFlashGen.get() != nullptr) {
    if (mBallTransitionFlashGen->IsSystemDeletable()) {
      mBallTransitionFlashGen.reset();
    }
    if (mBallTransitionFlashGen.get() != nullptr) {
      NParticleUtilsMP1::elementgen_set_global_translation(*mBallTransitionFlashGen,
                                                           mBallTransform.GetColumn(3));
      mBallTransitionFlashGen->Update(dt, NParticle::TUpdateFlags(1));
    }
  }
  if (IsViewInterpolating()) {
    const float next = dt * 3.f + mViewInterp;
    mViewInterp = mViewInterp < 0.f ? CMath::NeonMin(next, 0.f) : CMath::NeonMin(next, 1.f);
    const float interp = __builtin_fabsf(mViewInterp);
    const float rest = 1.f - interp;
    mOffset = CVector3f(rest * skInitialOffset.GetX() + interp * mInterpStartOffset.GetX(),
                        rest * skInitialOffset.GetY() + interp * mInterpStartOffset.GetY(),
                        rest * skInitialOffset.GetZ() + interp * mInterpStartOffset.GetZ());
    CQuaternion fixed = mFixedRot;
    if (!(CQuaternion::Dot(mUserInterpRot, fixed) >= 0.f)) {
      fixed = CQuaternion(-fixed.GetScalar(), -fixed.AxisX(), -fixed.AxisY(), -fixed.AxisZ());
    }
    mUserRot = CQuaternion::Slerp(fixed, mUserInterpRot, interp);
    if (mViewInterp <= 0.f) {
      mUserZoom = interp * mUserInterpZoom + rest * mFixedZoom;
    } else {
      mUserZoom = rest * mUserInterpZoom + interp * mFixedZoom;
    }
  }
}

CSamusDollMP1::SCameraInfo CSamusDollMP1::BuildCameraInfo() const {
  const CTransform4f viewToWorld = mUserRot.BuildTransform4f(mOffset) *
                                   CTransform4f::Translate(CVector3f(0.f, 0.f, -mUserZoom));
  const CVector3f position = viewToWorld.GetColumn(3);
  const CVector3f back = viewToWorld.GetColumn(2);
  return {viewToWorld, position,
          CVector3f(position.GetX() + back.GetX(), position.GetY() + back.GetY(),
                    position.GetZ() + back.GetZ())};
}

void CSamusDollMP1::UpdateLights() {}

void CSamusDollMP1::PreRender(const CStateManager& mgr) {
  if (!TryFinishLoad(mgr)) {
    return;
  }
  mSuitModelData->AnimationData()->PreRender(mgr);
  mBootsModelData->AnimationData()->PreRender(mgr);
  mBallModelData->AnimationData()->PreRender(mgr);
}

static inline bool IsNearZero(float value) { return __builtin_fabsf(value) < 1e-05f; }

static inline CModelFlagsMPT BuildFlags(float alpha) {
  if (IsNearZero(alpha - 1.f)) {
    return CModelFlagsMPT::Normal();
  }
  return CModelFlagsMPT::AlphaBlended(alpha).DepthCompareUpdate(true, true).SetWriteZBufferBeforeRender(
      true, false);
}

// What is added on top to make it glow.
static inline CModelFlagsMPT BuildPulseFlags(const CColor4f& color, float pulse, float alpha) {
  if (IsNearZero(pulse)) {
    return CModelFlagsMPT::Additive(0.f);
  }
  return (IsNearZero(alpha - 1.f) ? CModelFlagsMPT::ColorAdd(color)
                                  : CModelFlagsMPT::Additive(color))
      .DepthCompareUpdate(true, false);
}

static inline CModelFlagsMPT BuildColoredPulseFlags(float pulse, float alpha) {
  const CColor4f color = CColor4f::ScaleRGB(gpTweakGuiColors->GetSamusDollPulseColor(), pulse);
  return BuildPulseFlags(color, pulse, alpha);
}

static inline CModelFlagsMPT BuildSilhouetteFlags() {
  return CModelFlagsMPT::Normal().WithOtherFlags(
      CModelFlagsMPT::TFlags(1 << kMF_DepthRangeMiddle));
}

static const NRenderSilhouette::ESilhouetteType skSilhouette = NRenderSilhouette::ESilhouetteType(2);

[[gnu::always_inline]] static inline void RenderNode(CModelSceneNodeProxyMP1& node, CGameRenderCommandState& state,
                              const CTransform4f& xf, float alpha, float pulse, bool silhouette) {
  const CModelFlagsMPT flags = BuildFlags(alpha);
  const CModelFlagsMPT pulseFlags = BuildColoredPulseFlags(pulse, alpha);
  node.SetTransform(xf);
  node.QueueRenderPauseScreenModel(state, flags, pulseFlags);
  if (silhouette) {
    node.QueueRenderSilhouette(state, skSilhouette, BuildSilhouetteFlags());
  }
}

void CSamusDollMP1::RenderSuit(CGameRenderCommandState& state, CTransform4f xf, float alpha,
                               float pulse, bool silhouette) const {
  const CModelFlagsMPT flags =
      BuildFlags(alpha).WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_CullBack));
  const float suitPulse = mSuitPulseFactor * pulse;
  const CModelFlagsMPT suitFlags = BuildColoredPulseFlags(suitPulse, alpha);
  const CModelFlagsMPT silhouetteFlags = BuildSilhouetteFlags();
  const rstl::optional_object< CObjectId > boots =
      mBootsModelData->AnimationData()->GetSubCharacterModelIdByName(
          CStringHashedCase(skBootsCharacters[mSuit]), true);
  if (boots.valid()) {
    const float ownPulse = mBootsPulseFactor * pulse;
    const float bootsPulse = ownPulse < suitPulse ? suitPulse : ownPulse;
    const CModelFlagsMPT bootsFlags = BuildColoredPulseFlags(bootsPulse, alpha);
    mBootsModelData->RenderPauseScreenModel(state, *boots, xf, flags, bootsFlags, true);
    if (silhouette) {
      mBootsModelData->RenderSilhouette(state, *boots, xf, skSilhouette, silhouetteFlags);
    }
  }
  for (int i = 0; i < mSuitModels.size(); ++i) {
    mSuitModelData->RenderPauseScreenModel(state, *mSuitModels[i], xf, flags, suitFlags, true);
    if (silhouette) {
      mSuitModelData->RenderSilhouette(state, *mSuitModels[i], xf, skSilhouette, silhouetteFlags);
    }
  }
  const rstl::optional_object< CObjectId > suit =
      mSuitModelData->AnimationData()->GetSubCharacterModelIdByName(
          CStringHashedCase(skSuitCharacters[mSuit]), true);
  if (suit.valid()) {
    mSuitModelData->RenderPauseScreenModel(state, *suit, xf, flags, suitFlags, false);
    if (silhouette) {
      mSuitModelData->RenderSilhouette(state, *suit, xf, skSilhouette, silhouetteFlags);
    }
  }
}

void CSamusDollMP1::RenderGun(CGameRenderCommandState& state, CTransform4f xf, float alpha,
                              float pulse, bool silhouette) const {
  RenderNode(*mBeamNode, state, xf, alpha, mBeamPulseFactor * pulse, silhouette);
}

void CSamusDollMP1::RenderVisor(CGameRenderCommandState& state, CTransform4f xf, float alpha,
                                bool silhouette) const {
  const float time =
      fmodf(NRenderUtilMPT::GetSecondsMod900(), 1.f) * (1.f - __builtin_fabsf(mViewInterp));
  const float dim = time < 0.25f  ? 1.f - time * 2.f
                    : time < 0.5f ? (time - 0.25f) * 2.f + 0.5f
                                  : 1.f;
  const float glow = time > 0.75f  ? (time - 0.75f) * -4.f + 1.f
                     : time > 0.5f ? (time - 0.5f) * 4.f
                                   : 0.f;
  const CColor4f color = CColor4f::Lerp(CColor4f(1.f, 1.f, 1.f, alpha),
                                        CColor4f(dim, dim, dim, alpha), mVisorPulseFactor);
  const CColor4f glowColor = CColor4f::Scale(gpTweakGuiColors->GetSamusDollPulseColor(),
                                             glow * alpha * mVisorPulseFactor);
  const CModelFlagsMPT flags =
      CModelFlagsMPT::AlphaBlended(color).DepthCompareUpdate(true, true).SetWriteZBufferBeforeRender(
          true, false);
  const CModelFlagsMPT glowFlags = BuildPulseFlags(glowColor, glowColor.GetAlpha(), alpha);
  mVisorNode->SetTransform(xf);
  if (mVisorFade.valid()) {
    mVisorNode->AddMaterialVariableData(NMaterialInstance::CVariableData(*mVisorFade, alpha));
  }
  mVisorNode->QueueRenderPauseScreenModel(state, flags, glowFlags);
  if (silhouette) {
    mVisorNode->QueueRenderSilhouette(
        state, skSilhouette,
        CModelFlagsMPT::Normal().WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_DepthRangeMiddle)));
  }
}

void CSamusDollMP1::RenderGrapple(CGameRenderCommandState& state, CTransform4f xf, float alpha,
                                  float pulse, bool silhouette) const {
  RenderNode(*mGrappleNode, state, xf, alpha, mGrapplePulseFactor * pulse, silhouette);
}

void CSamusDollMP1::RenderFins(CGameRenderCommandState& state, CTransform4f xf, float alpha,
                               float pulse, bool silhouette) const {
  if (mFinsNode.get() != nullptr) {
    RenderNode(*mFinsNode, state, xf, alpha, mSuitPulseFactor * pulse, silhouette);
  }
}

void CSamusDollMP1::RenderMorphball(CGameRenderCommandState& state, CTransform4f xf, float alpha,
                                    float pulse, bool silhouette) const {
  const CModelFlagsMPT flags = BuildFlags(alpha);
  const CModelFlagsMPT pulseFlags = BuildColoredPulseFlags(mBallPulseFactor * pulse, alpha);
  mBallModelData->RenderPauseScreenModel(state, NModelDataMP1::kWM_Normal, xf, flags, pulseFlags);
  if (silhouette) {
    mBallModelData->RenderSilhouette(state, NModelDataMP1::kWM_Normal, xf, skSilhouette,
                                     BuildSilhouetteFlags());
  }
}

[[gnu::always_inline]] static inline void RenderGlass(CModelSceneNodeProxyMP1& node, CGameRenderCommandState& state,
                               const CTransform4f& xf, float alpha, float pulse) {
  const CModelFlagsMPT flags = BuildFlags(alpha);
  const CModelFlagsMPT pulseFlags =
      BuildPulseFlags(CColor4f(pulse, pulse, pulse, 1.f), pulse, alpha);
  node.SetTransform(xf);
  node.QueueRenderPauseScreenModel(state, flags, pulseFlags);
}

void CSamusDollMP1::Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState,
                         const CStateManager& mgr, float alpha) const {
  if (!mTouched) {
    return;
  }
  const SCameraInfo camera = BuildCameraInfo();
  state.SetPauseScreenModelTransformData(mProjection, camera.mViewToWorld);
  mSuitModelData->SetupCamera(gameState, mProjectionMatrix, camera.mPosition, camera.mTarget);
  const float drawAlpha = mAlphaIn * alpha;
  const float itemPulse =
      (1.f - __builtin_fabsf(mViewInterp)) *
      CMath::Clamp(0.f, (CMath::FastSinR(NRenderUtilMPT::GetSecondsMod900() * 5.f) + 1.f) * 0.5f,
                   1.f);
  const CTransform4f scale = CTransform4f::Scale(skModelScale);
  const CTransform4f gunXf =
      mSuitModelData->GetScaledLocatorTransform(rstl::string_l("GUN_LCTR")) * scale;
  const CTransform4f visorXf =
      mSuitModelData->GetScaledLocatorTransform(rstl::string_l("VISOR_LCTR")) * scale;
  const CTransform4f grappleXf =
      mSuitModelData->GetScaledLocatorTransform(rstl::string_l("GRAPPLE_LCTR")) * scale;
  const float alphaPulse = drawAlpha * itemPulse;
  const float pulse = alphaPulse * 0.5f;
  const bool phazonSuit = mSuit == CPlayerStateMP1::kPS_Phazon;
  if (mCompletedMorphball && mSelectedMorphball) {
    RenderMorphball(gameState, mBallTransform, drawAlpha, pulse, phazonSuit);
    if (int(drawAlpha * 255.f) != 0) {
      NParticleUtilsMP1::render_particle(mgr, gameState, *mBallInnerGlowGen, 1.f);
    }
    if (mHasSpiderBall) {
      RenderGlass(*mSpiderBallGlassNode, gameState, mBallScaledTransform, drawAlpha,
                  alphaPulse * mBallPulseFactor * 0.5f);
    }
  } else {
    const float remTime = mRemTransitionTime;
    float ballAlpha = 0.f;
    if (remTime > 0.f) {
      if (mSelectedMorphball) {
        ballAlpha = 1.f - CMath::NeonMin(remTime / 0.25f, 1.f);
      } else if (mCompletedMorphball) {
        ballAlpha = CMath::NeonMax((remTime - (mTotalTransitionTime - 0.25f)) / 0.25f, 0.f);
      }
    }
    const float suitAlpha = drawAlpha * (1.f - ballAlpha);
    if (suitAlpha > 0.f) {
      RenderGun(gameState, gunXf, suitAlpha, pulse, phazonSuit);
      RenderSuit(gameState, CTransform4f::skIdentity, suitAlpha, pulse, phazonSuit);
      RenderVisor(gameState, visorXf, suitAlpha, phazonSuit);
      if (mHasGrappleBeam) {
        RenderGrapple(gameState, grappleXf, suitAlpha, pulse, phazonSuit);
      } else if (mSuit > CPlayerStateMP1::kPS_Phazon) {
        RenderFins(gameState, grappleXf, suitAlpha, pulse, phazonSuit);
      }
    }
    if (remTime > 0.f) {
      const float ballDrawAlpha = drawAlpha * ballAlpha;
      if (ballAlpha > 0.f) {
        RenderMorphball(gameState, mBallTransform, ballDrawAlpha, pulse * ballAlpha, phazonSuit);
      }
      if (mSelectedMorphball) {
        const float ballTime = 1.f - mRemTransitionTime / mTotalTransitionTime;
        if (ballTime > 0.5f) {
          const float endTime = (ballTime - 0.5f) / 0.5f;
          const float restTime = 1.f - endTime;
          float spinAlpha;
          if (endTime < 0.1f) {
            spinAlpha = 0.f;
          } else if (endTime < 0.2f) {
            spinAlpha = (endTime - 0.1f) / 0.1f;
          } else if (endTime < 0.9f) {
            spinAlpha = 1.f;
          } else {
            spinAlpha = 1.f - (ballTime - 0.9f) / (1.f - 0.9f);
          }
          spinAlpha *= 0.5f;
          const CRelAngle angle = CRelAngle::FromDegrees(restTime * 360.f);
          if (spinAlpha > 0.f) {
            const float spinScale = restTime * 0.75f + 1.f;
            const CTransform4f xf = mBallTransform * CTransform4f::RotateZ(angle) *
                                    CTransform4f::Scale(spinScale, spinScale, spinScale);
            mBallModelData->Render(
                gameState, mgr, xf,
                CModelFlagsMPT::Additive(drawAlpha * spinAlpha).DepthCompareUpdate(true, false),
                nullptr);
          }
        }
      }
      if (ballAlpha > 0.f && mHasSpiderBall) {
        RenderGlass(*mSpiderBallGlassNode, gameState, mBallScaledTransform, ballDrawAlpha,
                    itemPulse * ballDrawAlpha * mBallPulseFactor * 0.5f);
      }
    }
  }
  if (mBallTransitionFlashGen.get() != nullptr) {
    const CColor4i color =
        CColor4i::FromColor4f(CMorphBallMP1::skBallLightColors[mBallGlowColorIdx]);
    NParticleUtilsMP1::elementgen_set_modulation_color(
        *mBallTransitionFlashGen, CColor4i(color.GetRed(), color.GetGreen(), color.GetBlue(),
                                           uchar(int(drawAlpha * float(color.GetAlpha())))));
    NParticleUtilsMP1::render_particle(mgr, gameState, *mBallTransitionFlashGen, 1.f);
  }
}

void CSamusDollMP1::StartTransitionToBallMode(bool morphball) {
  if (mRemTransitionTime > 0.f || mSelectedMorphball == morphball) {
    return;
  }
  mSelectedMorphball = morphball;
  DoStartBallTransition();
}

void CSamusDollMP1::DoStartBallTransition() {
  if (mCompletedMorphball && mSelectedMorphball) {
    return;
  }
  const rstl::string& name = mCompletedMorphball ? skOutOfBallAnim : skIntoBallAnim;
  CAnimDataMP1* const suit = mSuitModelData->AnimationData();
  const int suitAnim = suit->GetAnimIdByName(CStringHashedCase(name));
  PlayAnimation(*mSuitModelData->AnimationData(), suitAnim, CAnimPlaybackParmsMP1::kL_No);
  CAnimDataMP1* const boots = mBootsModelData->AnimationData();
  const int bootsAnim = boots->GetAnimIdByName(CStringHashedCase(name));
  PlayAnimation(*mBootsModelData->AnimationData(), bootsAnim, CAnimPlaybackParmsMP1::kL_No);
  mTotalTransitionTime = mSuitModelData->AnimationData()->GetAnimationDuration(suitAnim);
  mRemTransitionTime = mTotalTransitionTime;
}

void CSamusDollMP1::RotateCamera(float xDelta, float zDelta, float) {
  if (IsViewInterpolating()) {
    return;
  }
  SetShouldRotatingSoundBePlaying(!(xDelta == 0.f && zDelta == 0.f));
  mPitch = CMath::Clamp(-0.99f * CMath::skPi * 0.5f, mPitch + xDelta, 0.99f * CMath::skPi * 0.5f);
  mYaw = CAbsAngle::FromRadians(mYaw + zDelta).AsRadians();
  mUserRot = CQuaternion::Multiply(
      CQuaternion::Multiply(CQuaternion::RollRotation(CRelAngle::FromRadians(0.f)),
                            CQuaternion::YawRotation(CRelAngle::FromRadians(mYaw))),
      CQuaternion::PitchRotation(CRelAngle::FromRadians(mPitch)));
}

void CSamusDollMP1::TranslateCamera(const CVector3f& offset, float dt) {
  if (IsViewInterpolating()) {
    return;
  }
  const CVector3f oldOffset = mOffset;
  const CVector3f move(-offset.GetX(), offset.GetY(), 0.f);
  const CMatrix3f rotation = mUserRot.BuildTransform();
  mOffset += rotation * move;
  SetShouldPanningSoundBePlaying((oldOffset - mOffset).Magnitude() > dt);

  const float oldZoom = mUserZoom;
  const CVector3f panned = mOffset;
  mUserZoom = CMath::Clamp(skNearZoom, oldZoom + offset.GetZ(), skMaxZoom);
  const float zoomChange = mUserZoom - oldZoom;
  // What the zoom has no room for moves her instead.
  const float rest = zoomChange - offset.GetZ();
  const CVector3f moved = panned + rotation.GetColumn(2) * rest;
  const CVector3f delta = moved - panned;
  if (!close_enough(delta, CVector3f::skZeroVector, 0.0001f)) {
    CVector3f point = CVector3f::skZeroVector;
    CUnitVector3f normal(CVector3f::skOneVector);
    float distance = 0.f;
    if (NCollisionRayCast::SphereShell(CFixedLengthRay(mOffset, CUnitVector3f(delta), 5.f),
                                       CSphere(skInitialOffset, 1.f), point, normal, distance) &&
        (point - mOffset).Magnitude() < __builtin_fabsf(rest)) {
      mOffset = point;
    } else {
      mOffset = moved;
    }
  }
  const float movedBy = (panned - mOffset).Magnitude();
  SetShouldZoomingSoundBePlaying(__builtin_fabsf(zoomChange) > dt || movedBy > dt);

  const CVector3f fromStart = mOffset - skInitialOffset;
  if (fromStart.Magnitude() > 1.f) {
    mOffset = skInitialOffset + fromStart.AsNormalized();
  }
}

void CSamusDollMP1::SetTrophyModeEnabled(bool enabled) {
  if (mViewInterp == 0.f) {
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_invzoom_00_oneshot, 127, 64,
                                          true, 127, false, 0);
    mPitch = 0.f;
    mYaw = CMath::skPi;
  } else if (mViewInterp == 1.f) {
    SetShouldPanningSoundBePlaying(false);
    SetShouldZoomingSoundBePlaying(false);
    SetShouldRotatingSoundBePlaying(false);
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_invzoom_01_oneshot, 127, 64,
                                          true, 127, false, 0);
  } else {
    return;
  }
  mViewInterp = enabled ? 1.1920929e-07f : -1.f + 1.1920929e-07f;
  mInterpStartOffset = mOffset;
  mUserInterpRot = mUserRot;
  mUserInterpZoom = mUserZoom;
  mFixedZoom = enabled ? skNearZoom : skFarZoom;
}
