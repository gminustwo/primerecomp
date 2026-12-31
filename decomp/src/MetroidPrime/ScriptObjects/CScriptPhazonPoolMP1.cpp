#include "MetroidPrime/ScriptObjects/CScriptPhazonPoolMP1.hpp"

#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CHeightfieldMaterialData.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/NHeightfieldUtils.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameTerrainManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/SModelGroundConformingParams.hpp"
#include "MetroidPrime/TCastTo.hpp"

static const float skFullTurn = 6.2831855f;

CScriptPhazonPoolMP1::CScriptPhazonPoolMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                                           const CVector3f& scale, const CObjectId& model1, const CObjectId& model2,
                                           const CObjectId& particle1, const CObjectId& particle2, EPhazonType type,
                                           const CDamageInfoMP1& damageInfo, const CVector3f& orientedForce,
                                           uint triggerFlags, float amount, float inhabitantDrain, float respawnTime,
                                           bool drainAndDie, float drainDelay)
: CScriptTriggerMP1(info, xf.GetTranslation(), CAABox::skZeroBox, damageInfo, orientedForce, triggerFlags, false, false,
                    false, false)
, mExternalData(mgr)
, mBoundsModel(NEW CModelDataMP1(*info.GetOwner(), CStaticResMPT(model2, CScale3f(1.f, 1.f, 1.f)),
                                    CModelLightingDataMP1::Default()))
, mModel(NEW CModelDataMP1(*info.GetOwner(), CStaticResMPT(model1, CScale3f(1.f, 1.f, 1.f)),
                              CModelLightingDataMP1::Default()))
, mModelBounds(CAABox::skZeroBox)
, mScale(scale)
, mFullAmount(amount)
, mAmount(amount)
, mAlpha(0.001f)
, mRotY(0.f)
, mRotZ(0.f)
, mRotSpeedY(0.f)
, mRotSpeedZ(0.f)
, mAlphaSpeed(0.f)
, mInhabitantDrain(inhabitantDrain)
, mDrainDelay(drainDelay)
, mDrainTimer(0.f)
, mRespawnTime(respawnTime)
, mDrainers(0.f)
, mRespawnTimer(0.f)
, mAppearTimer(0.f)
, mType(type)
, mState(kS_Off)
, mDrainAndDie(drainAndDie)
, mClosed(false) {
  SetRenderActive(true);
  SetThermalFlags(kTF_Hot);
  CEntityGOC* const entity = info.GetOwner()->EntityGOC();
  const rstl::ncrc_ptr< CSceneProxy >& scene = entity->GetArea()->GetSceneProxy();
  const CObjectId& areaId = entity->GetAreaAssetId();
  if (particle1 != gkInvalidAssetId) {
    const TLockedToken< CGenDescription > desc = NParticleUtilsMP1::build_gen_description(particle1, areaId);
    mElementGen1.reset(NParticleUtilsMP1::elementgen_build(
        scene, desc,
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData)));
    if (mElementGen1.get() != nullptr) {
      mElementGen1->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
  if (particle2 != gkInvalidAssetId) {
    const TLockedToken< CGenDescription > desc = NParticleUtilsMP1::build_gen_description(particle2, areaId);
    mElementGen2.reset(NParticleUtilsMP1::elementgen_build(
        scene, desc,
        NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData)));
    if (mElementGen2.get() != nullptr) {
      NParticleUtilsMP1::elementgen_set_global_scale(*mElementGen2, mScale.GetX() * CVector3f::skOneVector);
      mElementGen2->SetParticleEmission(false, CParticleGen::kR_Yes);
    }
  }
}

CScriptPhazonPoolMP1::~CScriptPhazonPoolMP1() {}

// Lies down on the ground under it.
void CScriptPhazonPoolMP1::RenderGroundConforming(const CStateManager& mgr, const CTransform4f& xf,
                                                  CModelFlagsMPT flags) const {
  NHeightfieldUtils::SSimpleHeightfieldData field;
  const CRenderSceneNodeProxy* node =
      static_cast< const CRenderSceneNodeProxy* >(mModel->GetSceneNodeProxy(NModelDataMP1::kWM_Normal));
  if (!mgr.TerrainManager()->GetAreaHeightfield(node->GetGroupId(), field)) {
    RenderNormal(mgr, xf, flags);
    return;
  }

  CTransform4f modelXf = xf;
  const CVector4f dimensions =
      CHeightfieldMaterialData::MakeDimensionData(field.mX, float(field.mSamples), field.mZ, field.mW);
  const CPlane plane = NHeightfieldUtils::get_heightfield_plane(field);
  const CUnitVector3f down = -plane.GetNormal();
  const CFixedLengthRay ray(xf.GetTranslation() + plane.GetNormal() * 2048.f, down, 4096.f);
  float distance = 0.f;
  if (NCollisionRayCast::Plane(ray, plane, distance) == NCollisionRayCast::ERayResult(2)) {
    const CVector3f up = plane.GetNormal();
    const CVector3f right = CVector3f::Cross(up, xf.GetColumn(2)).AsNormalized();
    const CVector3f front = CVector3f::Cross(right, up).AsNormalized();
    const CVector3f scale = GetCurrentScale();
    const CVector3f point = distance * ray.GetDirection() + ray.GetStart();
    modelXf = CTransform4f::FromColumns(right, up, front, point) * CTransform4f::Scale(scale);
  }
  if (mModel.get() == nullptr || !modelXf.IsInvertible()) {
    return;
  }
  mModel->SetGroundConformingParams(SModelGroundConformingParams(field.mTransform, dimensions, *mHeightTexture));
  RenderNormal(mgr, modelXf, flags);
}

void CScriptPhazonPoolMP1::RenderNormal(const CStateManager& mgr, const CTransform4f& xf, CModelFlagsMPT flags) const {
  if (mModel.get() != nullptr) {
    mModel->Render(*GameLogicMP1(mgr).RenderCommandState(), mgr, xf, flags, nullptr);
  }
}

void CScriptPhazonPoolMP1::Render(const CStateManager& mgr) const {
  CActorMP1::Render(mgr);
  if (!GetActive()) {
    return;
  }
  const CTransform4f xf = GetTransform();
  CModelFlagsMPT flags = CModelFlagsMPT::Normal();
  const float alpha = mAlpha;
  if (alpha < 1.f) {
    flags = CModelFlagsMPT::AlphaBlended(alpha);
  }
  flags = flags.DepthCompareUpdate(true, alpha > 0.25f);
  if (mHeightTexture.valid()) {
    RenderGroundConforming(mgr, xf, flags);
  } else {
    RenderNormal(mgr, xf, flags);
  }
}

void CScriptPhazonPoolMP1::ResetParams(CStateManager& mgr) {
  mRotSpeedY = Area()->Random().RangeF(-0.5f, 0.5f);
  mRotSpeedZ = Area()->Random().RangeF(-1.f, 1.f);
  mAlphaSpeed = Area()->Random().RangeF(0.25f, 2.f);
  mDrainers = 0.f;
  mAppearTimer = 0.f;
  mDrainTimer = mDrainDelay;
  mAmount = mFullAmount;
  mState = kS_Appearing;
  mClosed = false;
  if (mElementGen1.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mElementGen1, GetTranslation());
    mElementGen1->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
  if (mElementGen2.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_translation(*mElementGen2, GetTranslation());
    mElementGen2->SetParticleEmission(true, CParticleGen::kR_Yes);
  }
}

void CScriptPhazonPoolMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CScriptTriggerMP1::Think(dt, mgr);
  if (!mHeightTexture.valid()) {
    NHeightfieldUtils::SSimpleHeightfieldData field;
    const CRenderSceneNodeProxy* node =
        static_cast< const CRenderSceneNodeProxy* >(mModel->GetSceneNodeProxy(NModelDataMP1::kWM_Normal));
    if (mgr.TerrainManager()->GetAreaHeightfield(node->GetGroupId(), field)) {
      mHeightTexture =
          gpResourceStore->GetObj(NTextureFormat::build_texture_tag(field.mTexture, GetArea()->GetAssetId()));
      if (mHeightTexture.valid()) {
        mHeightTexture->Lock();
      }
    }
  }
  UpdatePoolInhabitants(mgr);

  const CVector3f translation = GetTranslation();
  const CVector3f scale = GetCurrentScale();
  const CTransform4f xf = CTransform4f::FromRows(CVector3f(scale.GetX(), 0.f, 0.f), CVector3f(0.f, scale.GetY(), 0.f),
                                                 CVector3f(0.f, 0.f, scale.GetZ()), translation);
  if (xf.IsInvertible()) {
    SetTransform(xf);
  }
  // Its height stays.
  const CVector3f boundsScale(scale.GetX(), 1.f, scale.GetZ());
  SetTriggerBounds(CAABox(CVector3f::ByElementMultiply(boundsScale, mModelBounds.GetMinPoint()),
                          CVector3f::ByElementMultiply(boundsScale, mModelBounds.GetMaxPoint())));
  mRotY += mRotSpeedY * dt;
  mRotZ += mRotSpeedZ * dt;
  if (mRotY > skFullTurn) {
    mRotY = 0.f;
  }
  if (mRotZ > skFullTurn) {
    mRotZ = 0.f;
  }

  if (mElementGen1.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_modulation_color(
        *mElementGen1, CColor4i::FromColor4f(CColor4f(mAlpha, mAlpha, mAlpha, mAlpha)));
    NParticleUtilsMP1::elementgen_set_global_scale(*mElementGen1, scale.GetX() * CVector3f::skOneVector);
    mElementGen1->Update(dt, NParticle::TUpdateFlags(1));
  }
  if (mElementGen2.get() != nullptr) {
    mElementGen2->Update(dt, NParticle::TUpdateFlags(1));
  }

  switch (mState) {
  case kS_Appearing:
    mAppearTimer += dt;
    if (mAppearTimer > 2.f) {
      mAppearTimer = 2.f;
      mAlpha += mAlphaSpeed * dt;
      if (mAlpha > 1.f) {
        mAlpha = 1.f;
        mState = kS_Active;
        EnablePoolFx(true);
        if (mElementGen2.get() != nullptr) {
          mElementGen2->SetParticleEmission(false, CParticleGen::kR_Yes);
        }
      }
    }
    break;
  case kS_Active: {
    float drain = 0.f;
    if (mDrainAndDie || mClosed) {
      mDrainTimer -= dt;
      if (mDrainTimer <= 0.f) {
        mDrainTimer = 0.f;
        drain = dt;
      }
    }
    mAmount -= drain + mDrainers * dt * mInhabitantDrain;
    mAlpha = mAmount / mFullAmount;
    if (mAlpha < 0.001f) {
      if (mDrainAndDie) {
        EnablePoolFx(false);
        mDrainers = 0.f;
        GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
        return;
      }
      SetCallTouch(false);
      if (!mClosed) {
        mState = kS_Waiting;
        mRespawnTimer = mRespawnTime;
      } else {
        mState = kS_Off;
        CActorMP1::SetActive(false);
      }
      EnablePoolFx(false);
    }
    mDrainers = 0.f;
    break;
  }
  case kS_Waiting:
    mRespawnTimer -= dt;
    if (mRespawnTimer <= 0.f) {
      mRespawnTimer = 0.f;
      ResetParams(mgr);
    }
    break;
  default:
    break;
  }
}

void CScriptPhazonPoolMP1::UpdatePoolInhabitants(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TPoolInhabitants::iterator it = mPoolInhabitants.begin();
  while (it != mPoolInhabitants.end()) {
    TPoolInhabitants::iterator next = it;
    ++next;
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->first))) {
      const rstl::optional_object< CAABox > bounds = actor->GetTouchBounds();
      if (bounds.valid()) {
        GetTriggerBoundsWR();
      }
      if (it->second) {
        logic.DeliverScriptMsg(actor, GetUniqueId(), kSM_UpdatePhazonPoolInhabitant);
        it->second = false;
      } else {
        mPoolInhabitants.erase(it);
        logic.DeliverScriptMsg(actor, GetUniqueId(), kSM_RemovePhazonPoolInhabitant);
      }
    } else {
      mPoolInhabitants.erase(it);
    }
    it = next;
  }
}

void CScriptPhazonPoolMP1::EnablePoolFx(bool enable) {
  if (mElementGen1.get() != nullptr) {
    mElementGen1->SetParticleEmission(enable, CParticleGen::kR_Yes);
  }
}

void CScriptPhazonPoolMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (!GetActive() || mState != kS_Active) {
    return;
  }
  CScriptTriggerMP1::Touch(other, mgr);
  if (other.GetMaterialList().HasMaterial(kMT_Trigger)) {
    return;
  }
  for (TPoolInhabitants::iterator it = mPoolInhabitants.begin(); it != mPoolInhabitants.end(); ++it) {
    if (it->first == other.GetUniqueId()) {
      it->second = true;
      return;
    }
  }
  const rstl::optional_object< CAABox > bounds = other.GetTouchBounds();
  if (!bounds.valid()) {
    return;
  }
  mPoolInhabitants.push_back(rstl::pair< TUniqueId, bool >(other.GetUniqueId(), true));
  GameLogicMP1(mgr).DeliverScriptMsg(&other, GetUniqueId(), kSM_AddPhazonPoolInhabitant);
}

rstl::optional_object< CAABox > CScriptPhazonPoolMP1::GetTouchBounds() const {
  return CScriptTriggerMP1::GetTouchBounds();
}

void CScriptPhazonPoolMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    if (mElementGen1.get() != nullptr) {
      NParticleUtilsMP1::elementgen_set_global_translation(*mElementGen1, GetTranslation());
    }
    mModelBounds =
        mBoundsModel.get() != nullptr ? mBoundsModel->GetBounds() : CAABox(mScale * -0.5f, mScale * 0.5f);
    SetTriggerBounds(CAABox(CVector3f::ByElementMultiply(mModelBounds.GetMinPoint(), mScale),
                            CVector3f::ByElementMultiply(mModelBounds.GetMaxPoint(), mScale)));
    break;
  case kSM_Deleted:
    RemoveInhabitants(mgr);
    mBoundsModel.reset();
    mModel.reset();
    break;
  case kSM_Activate:
  case kSM_Open:
    ResetParams(mgr);
    break;
  case kSM_Close:
    if (!mClosed) {
      mClosed = true;
      mDrainTimer = 0.f;
      EnablePoolFx(false);
    }
    break;
  case kSM_Decrement:
    if (mState == kS_Active) {
      mDrainers += 1.f;
    }
    break;
  default:
    break;
  }
  CScriptTriggerMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptPhazonPoolMP1::RemoveInhabitants(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TPoolInhabitants::iterator it = mPoolInhabitants.begin();
  while (it != mPoolInhabitants.end()) {
    TPoolInhabitants::iterator next = it;
    ++next;
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(it->first))) {
      mPoolInhabitants.erase(it);
      logic.DeliverScriptMsg(actor, GetUniqueId(), kSM_RemovePhazonPoolInhabitant);
    }
    it = next;
  }
}

void CScriptPhazonPoolMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  if (GetActive()) {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (mElementGen1.get() != nullptr) {
      logic.AddParticleGen(*mElementGen1, 0.f);
    }
    if (mElementGen2.get() != nullptr) {
      logic.AddParticleGen(*mElementGen2, 0.f);
    }
  }
  CActorMP1::AddToRenderer(frustum, mgr);
  EnsureRendered(mgr);
}
