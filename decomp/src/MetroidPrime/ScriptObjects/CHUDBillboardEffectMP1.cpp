#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/Components/CHUDBillboardEffectMP1GOC.hpp"
#include "MetroidPrime/HUD/CHUDVisorEffectData.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

// The effects the picture's resolution goes down for.
static constexpr CObjectId skCostlyEffect1(CGuid(0x8de44edb, 0x0e44, 0x4b33, 0x9d, 0xdb, 0x29, 0x9f, 0x77, 0x81, 0xf7, 0xaa));
static constexpr CObjectId skCostlyEffect2(CGuid(0xe1d82228, 0xaa98, 0x4452, 0xac, 0x4d, 0x18, 0xc0, 0x50, 0xd3, 0x71, 0x67));
static constexpr CObjectId skCostlyEffect3(CGuid(0xae3b0e25, 0x4d89, 0x4864, 0xa6, 0xf5, 0x65, 0xaa, 0x93, 0xd4, 0xfe, 0x1c));
static constexpr CObjectId skCostlyEffect4(CGuid(0xec41883c, 0x2a09, 0x4b0f, 0xad, 0x2e, 0x2e, 0xe7, 0x01, 0x75, 0xf2, 0xd4));
static constexpr CObjectId skCostlyEffect5(CGuid(0xa0d62af1, 0xa964, 0x4dee, 0x9e, 0x99, 0x22, 0x73, 0x73, 0x41, 0x93, 0x79));
static constexpr CObjectId skCostlyEffect6(CGuid(0xa290bad8, 0x7691, 0x4e66, 0xb9, 0xb6, 0x73, 0x61, 0x82, 0x9b, 0xe1, 0xf6));

int CHUDBillboardEffectMP1::sNumSystemsActive = 0;
int CHUDBillboardEffectMP1::sNumIndSystemsActive = 0;

static inline bool IsCostlyEffect(const CObjectId& id) {
  return id == skCostlyEffect1 || id == skCostlyEffect2 || id == skCostlyEffect3 || id == skCostlyEffect4 ||
         id == skCostlyEffect5 || id == skCostlyEffect6;
}

void* CHUDBillboardEffectMP1::TypesMatch(int type) const {
  if (type == kTI_CHUDBillboardEffectMP1) {
    return const_cast< CHUDBillboardEffectMP1* >(this);
  }
  return CEffectMP1::TypesMatch(type);
}

float CHUDBillboardEffectMP1::GetGeneratorScalar() {
  const float less = sNumSystemsActive + sNumIndSystemsActive <= 4
                         ? 0.f
                         : sNumSystemsActive * 0.2f + sNumIndSystemsActive * 0.1f;
  return 1.f - CMath::NeonMin(less, 0.8f);
}

CVector3f CHUDBillboardEffectMP1::GetHUDVisorScale(const CStateManager& mgr) {
  return GameLogicMP1(mgr).GetHUDVisorEffectData()->GetHUDVisorEffectScale();
}

float CHUDBillboardEffectMP1::GetHUDVisorOffset(const CStateManager& mgr) {
  return GameLogicMP1(mgr).GetHUDVisorEffectData()->GetHUDVisorPosition().GetZ();
}

void CHUDBillboardEffectMP1::RemoveFromVisorEffectManager(CStateManager& mgr) {
  CVisorEffectManagerMP1& effects = *GameLogicMP1(mgr).GetVisorEffectManager();
  effects.RemoveBillboardEffect(GetUniqueId());
  if (mManagedEffectType != CVisorEffectManagerMP1::kME_None) {
    effects.SetManagedEffect(CVisorEffectManagerMP1::EManagedEffectType(mManagedEffectType),
                             TUniqueId(uint(-1)), mgr);
  }
}

TUniqueId CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
    CStateManager& mgr, const rstl::optional_object< TToken< CGenDescription > >& particle,
    const rstl::optional_object< TToken< CElectricDescription > >& electric,
    const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2, const CColor4f& color,
    EScaleType scaleType) {
  CVisorEffectManagerMP1& effects = *GameLogicMP1(mgr).GetVisorEffectManager();
  const TUniqueId running = effects.GetManagedEffectId(CVisorEffectManagerMP1::kME_Electric);
  if (electric2.valid() && running != TUniqueId(uint(-1))) {
    effects.AddEffectParticle(CVisorEffectManagerMP1::kME_Electric, mgr);
    return running;
  }
  const TUniqueId id =
      CHUDBillboardEffectMP1GOC::CreateHUDBillboardEffect(mgr, particle, electric, electric2, color, scaleType);
  if (electric2.valid()) {
    effects.SetManagedEffect(CVisorEffectManagerMP1::kME_Electric, id, mgr);
  }
  return id;
}

CHUDBillboardEffectMP1::CHUDBillboardEffectMP1(
    CStateManager& mgr, const CEntityInfoMP1& info,
    const rstl::optional_object< TToken< CGenDescription > >& particle,
    const rstl::optional_object< TToken< CElectricDescription > >& electric,
    const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2, const CColor4f& color,
    const CVector3f& scale, const CVector3f& translation, EScaleType scaleType)
: CEffectMP1(mgr, info, CTransform4f::skIdentity)
, mTranslation(CVector3f::skZeroVector)
, mLocalScale(CVector3f::skZeroVector)
, mRenderAsParticleGen(true)
, mEnableRender(false)
, mIsElementGen(false)
, mRunIndefinitely(false)
, mIsCostly(false)
, mTimeoutTimer(0.f)
, mModelFlags(CModelFlagsMPT::Normal().WithNewColor(color).WithOtherFlags(CModelFlagsMPT::TFlags(1 << kMF_Unknown11)))
, mManagedEffectType(CVisorEffectManagerMP1::kME_None) {
  const float offset = GetHUDVisorOffset(mgr);
  const CVector3f visorScale = GetHUDVisorScale(mgr);
  mLocalScale = scaleType == kST_Unknown1 ? CVector3f::ByElementMultiply(scale, visorScale) : scale;
  mTranslation = CVector3f(translation.GetX(), translation.GetY(), offset + translation.GetZ());

  if (particle.valid()) {
    mIsElementGen = true;
    mGenerator.reset(NEffectUtils::construct_effect(*particle, mgr, *GetOwnerGOC(), mParticleData.mData, nullptr,
                                                    NRenderGOC::kRTS_World));
    if (static_cast< CElementGen& >(*mGenerator).GetGenDescription()->IsIndirectTextured()) {
      ++sNumIndSystemsActive;
    }
    mIsCostly = IsCostlyEffect(particle->GetObjectTag().GetId());
  } else {
    const rstl::ncrc_ptr< CSceneProxy >& scene = GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy();
    if (electric2.valid()) {
      mGenerator.reset(NParticleUtilsMP1::electric2_build(
          scene, TLockedToken< CParticleElectric2Description >(*electric2),
          NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData),
          false));
      mIsCostly = IsCostlyEffect(electric2->GetObjectTag().GetId());
    } else {
      mGenerator.reset(NParticleUtilsMP1::electric_build(
          scene, TLockedToken< CElectricDescription >(*electric),
          NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mParticleData.mData)));
      mIsCostly = IsCostlyEffect(electric->GetObjectTag().GetId());
    }
  }
  ++sNumSystemsActive;

  NParticleUtilsMP1::particlegen_set_modulation_color(*mGenerator, CColor4i::FromColor4f(color));
  if (mGenerator->GetResType() == CParticleElectric2Description::ResType()) {
    mGenerator->SetExternalScale(mLocalScale);
  } else {
    NParticleUtilsMP1::particlegen_set_global_scale(*mGenerator, mLocalScale);
  }
  GameLogicMP1(mgr).GetVisorEffectManager()->AddBillboardEffect(GetUniqueId());
  SetPreRenderViaVisorEffectsManager(true);
}

CHUDBillboardEffectMP1::~CHUDBillboardEffectMP1() {
  --sNumSystemsActive;
  if (mGenerator.get() != nullptr && mGenerator->GetResType() == 'GENP' &&
      static_cast< CElementGen& >(*mGenerator).GetGenDescription()->IsIndirectTextured()) {
    --sNumIndSystemsActive;
  }
}

void CHUDBillboardEffectMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  if (msg == kSM_Deleted) {
    RemoveFromVisorEffectManager(mgr);
  }
  CEffectMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CHUDBillboardEffectMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (mEnableRender && mRenderAsParticleGen && mGenerator.get() != nullptr) {
    GameLogicMP1(mgr).AddParticleGen(*mGenerator, 0.f);
  }
}

void CHUDBillboardEffectMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  mRenderAsParticleGen = !GameLogicMP1(mgr).RenderLast(GetUniqueId());
}

void CHUDBillboardEffectMP1::Render(const CStateManager& mgr) const {
  if (mEnableRender && !mRenderAsParticleGen) {
    NParticleUtilsMP1::render_hud_particle(*GameLogicMP1(mgr).GuiRenderCommandState(), *mGenerator, mModelFlags);
  }
}

void CHUDBillboardEffectMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.SetEntityAreaId(*this, logic.GetCurrentAreaId());
  const float rate = mGenerator->GetGeneratorRateScalar();
  mGenerator->SetGeneratorRateScalar(rate * GetGeneratorScalar());
  if (logic.GetPlayer()->GetCameraState() == CPlayerMP1::kCS_FirstPerson) {
    if (mGenerator->GetResType() == CParticleElectric2Description::ResType()) {
      mGenerator->SetExternalTranslation(mTranslation);
      mGenerator->SetExternalRotation(CQuaternion::sNoRotation);
    } else {
      NParticleUtilsMP1::particlegen_set_global_translation(mGenerator.get(), mTranslation);
      NParticleUtilsMP1::particlegen_set_global_orientation(mGenerator.get(), CTransform4f::skIdentity);
    }
    mEnableRender = true;
  } else {
    mEnableRender = false;
  }
  NParticleUtilsMP1::particlegen_update(mGenerator.get(), dt);
  mGenerator->SetGeneratorRateScalar(rate);

  if (!mRunIndefinitely) {
    mTimeoutTimer += dt;
    if (mTimeoutTimer > 30.f) {
      logic.DeleteObjectRequest(GetUniqueId());
      return;
    }
  }
  if (mGenerator.get() != nullptr && !mGenerator->IsSystemDeletable()) {
    // It ends with the area it was loaded for.
    const CObjectId& area = mGenerator->GetDescription().GetObjectTag().GetRequester();
    if (area == CObjectId::Invalid() || mgr.AreaManager()->GetLoadedOrLoadingAreaByAssetId(area)) {
      return;
    }
  }
  RemoveFromVisorEffectManager(mgr);
  logic.DeleteObjectRequest(GetUniqueId());
}
