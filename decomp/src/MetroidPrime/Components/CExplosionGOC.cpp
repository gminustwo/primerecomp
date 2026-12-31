#include "MetroidPrime/Components/CExplosionGOC.hpp"

#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosion.hpp"

COMPONENT_CASTS_SOURCE(CExplosionGOC, 0x21c14b0)

COMPONENT_TYPE_SOURCE(CExplosionGOC, 0x21c14b0)

COMPONENT_INTERFACE_SOURCE(CExplosionGOC, 0x21c14b0)

void CExplosionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

COMPONENT_SIZE(CExplosionGOC)

CExplosionGOC::CExplosionGOC(SGOComponentInfo& info, const rstl::optional_object< CModelLightingData >& lighting)
: CGameObjectComponent(info)
, mCinematicStartSlot(*this, &CExplosionGOC::OnCinematicStart)
, mThinkSlot(*this, &CExplosionGOC::Think)
, mUpdateRenderStateSlot(*this, &CExplosionGOC::UpdateRenderState)
, mLighting(lighting)
, mCreatorId(kInvalidUniqueId)
, mSound(CAudioHandle::NullHandle())
, mEffectTime(0.f)
, mTime(0.f)
, mLifetime(15.f)
, mEndsWithEffect(false) {
  if (!mLighting.valid()) {
    mLighting = NLightLoaders::build_model_lighting_data(Properties< SLdrExplosion >().mModelLightingData);
  }
}

CExplosionGOC::~CExplosionGOC() {}

void CExplosionGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mCreatorId = info.x4_;
}

void CExplosionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mExternalData.SetupProxy(mgr, *this);
  const CEntityGOC& entity = *EntityGOC();
  const SLdrExplosionData& data = Properties< SLdrExplosion >().mExplosionData;
  mEffect.reset(NEffectUtils::construct_effect(data.x0_, mgr, *this, mExternalData.mData,
                                               mLighting.valid() ? &*mLighting : nullptr,
                                               NRenderGOC::ERenderTargetScene(0)));
  if (mEffect.get() != nullptr) {
    mEffect->SetModulationColor(CColor4i::FromColor4f(data.x20_), true);
    NEffectUtils::update_effect_transform(*mEffect, entity.Placement().mTransform, entity.Placement().mScale);
  }
  if (data.x30_) {
    mSound = NEntityUtils::PlaySoundByObjectId(entity, data.x10_, 1.f, 0.f);
  } else {
    mSound = NEntityUtils::Play3DSoundByObjectId(entity, data.x10_, 1.f);
  }
  if (mSound.IsValid()) {
    mEndsWithEffect = data.x32_ || mSound.IsLooped();
  }
}

void CExplosionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(true);
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  EntityGOC()->GetArea()->CinematicStarted().Connect(mCinematicStartSlot);
  mCinematicStartSlot.SetActive(true);
}

void CExplosionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  EnableParticleSystem(IsReallyActive());
}

void CExplosionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mUpdateRenderStateSlot.Disconnect();
  mCinematicStartSlot.Disconnect();
  mEffect.reset();
  if (mEndsWithEffect) {
    StopSound();
  }
}

void CExplosionGOC::OnCinematicStart(CStateManager& mgr) {
  if (!mgr.DisplayManager()->GetCameraManager()->GetCinematicCamera()->KeepsExplosions()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CExplosionGOC::Think(CStateManager& mgr, float dt) {
  const SLdrExplosionData& data = Properties< SLdrExplosion >().mExplosionData;
  if (IsReallyActive() || !data.x31_) {
    if (!data.x35_) {
      dt = mgr.TimeDilation()->GetTimeStep();
    }
    mTime += dt;
    if (mEffect.get() != nullptr) {
      if (mEffect->IsSystemDeletable()) {
        mEffect.reset();
      } else if (data.x34_) {
        const CGameObjectComponent* const creator = mgr.GetObjectManager().GetComponentById(mCreatorId);
        if (creator != nullptr && creator->GetEntityGOC() != nullptr) {
          EntityGOC()->SetTranslation(NEntityUtils::CalculateAimTargetPosition(mgr, *creator->GetEntityGOC(), -1, 0.f));
        }
      }
      mEffectTime += dt;
    }
  }
  CheckForFinishedExplosion(mgr);
}

void CExplosionGOC::CheckForFinishedExplosion(CStateManager& mgr) {
  if (mSound.IsValid() && !mSound.IsPlaying()) {
    mSound.SetNull();
  }
  if (mTime > mLifetime || (mEffect.get() == nullptr && (mEndsWithEffect || !mSound.IsValid()))) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CExplosionGOC::UpdateRenderState(const CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (mEffect.get() != nullptr) {
    NEffectUtils::update_effect_transform(*mEffect, entity.Placement().mTransform, entity.Placement().mScale);
    if (mEffectTime > 0.f) {
      mEffect->Update(mEffectTime, NEffectUtils::get_update_flags(mgr));
      mEffectTime = 0.f;
    }
  }
  if (mSound.IsValid() && !Properties< SLdrExplosion >().mExplosionData.x30_ && mSound.IsPlaying()) {
    mSound.SetTransform(entity.Placement().mTransform);
  }
}

void CExplosionGOC::SetParticleExternalParameter(uint index, float value) {
  mExternalData.mData->mVars[int(index)] = value;
}

void CExplosionGOC::SetParticleExternalVector3f(uint index, const CVector3f& value) {
  float* const vars = &mExternalData.mData->mVars[int(index)];
  vars[0] = value.GetX();
  vars[1] = value.GetY();
  vars[2] = value.GetZ();
}

void CExplosionGOC::SetParticleEmission(bool emit) {
  if (mEffect.get() != nullptr) {
    mEffect->SetParticleEmission(emit, CParticleGen::kR_Yes);
  }
}

void CExplosionGOC::AddDrawParentId(TUniqueId id) {}

void CExplosionGOC::SetRenderPush(float push) {
  if (mEffect.get() != nullptr) {
    mEffect->mUpdateTimeOffset = mEffect->mDescription->mUpdateTimeOffset + push;
  }
}

void CExplosionGOC::EnableParticleSystem(bool enable) {
  if (mEffect.get() != nullptr) {
    mEffect->EnableSystem(enable);
  }
}

void CExplosionGOC::StopSound() {
  if (mSound.IsValid()) {
    if (mSound.IsPlaying()) {
      mSound.Stop();
    }
    mSound.SetNull();
  }
}

TUniqueId CExplosionGOC::CreateExplosion(CStateManager& mgr, TUniqueId creator, TAreaId areaId, const CTransform4f& xf,
                                         const CVector3f& scale, const SLdrExplosionData& data,
                                         const rstl::optional_object< CModelLightingData >& lighting, TUniqueId a) {
  if (data.x0_ == gkInvalidAssetId && data.x10_ == data.x0_) {
    return kInvalidUniqueId;
  }
  CTransform4f areaXf = xf;
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
  areaXf = area->GetTransform().GetInverse() * xf;
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  NUtilMP1GOC::TConnections connections;
  SScriptLinkList links;
  SLdrExplosion* const properties = NEW SLdrExplosion();
  properties->mExplosionData = SLdrExplosionData::MakeCopy(data);
  SGOComponentInfo info(id, kInvalidEditorId, area->GetAssetId(), SGOComponentInfo::kAOC_Yes, rstl::move(connections),
                        rstl::move(links), rstl::auto_ptr< const SGOComponentProperties >(properties));
  mgr.GetObjectManager().GetComponentById(creator);
  CExplosionGOC* const explosion = NEW CExplosionGOC(info, lighting);
  mgr.ObjectManager().RegisterComponent(*explosion);
  SScriptLinkList entityLinks;
  NUtilMP1GOC::AddComponentLink(entityLinks, explosion->GetInstanceData().mEditorId, explosion->GetUniqueId());
  const TUniqueId entityId = mgr.ObjectManager().AllocateUniqueId();
  SGOComponentInfo entityInfo(entityId, kInvalidEditorId, area->GetAssetId(), SGOComponentInfo::kAOC_Yes,
                              rstl::move(connections), rstl::move(entityLinks),
                              rstl::auto_ptr< const SGOComponentProperties >());
  const CEntityGOC::SGameObjectInfo objectInfo(areaXf, scale);
  mgr.ObjectManager().AddAreaEntity(mgr, *area, *NEW CEntityGOC(entityInfo, objectInfo), a,
                                    CStateManagerObject::kIART_Yes);
  return id;
}

CGameObjectComponent* LoadExplosionGOC(CInputStream& in, SGOComponentInfo& info) {
  return NScriptLoader::ConstructComponent< CExplosionGOC >(in, info, rstl::optional_object< CModelLightingData >());
}
