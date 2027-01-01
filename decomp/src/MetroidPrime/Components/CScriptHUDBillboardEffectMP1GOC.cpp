#include "MetroidPrime/Components/CScriptHUDBillboardEffectMP1GOC.hpp"

#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/Components/CHUDBillboardEffectMP1GOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

// The property's values; the names are guesses.
enum { kBE_None, kBE_Electric, kBE_Steam, kBE_Projectile, kBE_SteamShip, kBE_WaterRunoff };

static CVisorEffectManagerMP1::EManagedEffectType GetManagedEffectType(int type) {
  switch (type) {
  case kBE_Electric:
    return CVisorEffectManagerMP1::kME_Electric;
  case kBE_Steam:
    return CVisorEffectManagerMP1::kME_Steam;
  case kBE_Projectile:
    return CVisorEffectManagerMP1::kME_Projectile;
  case kBE_SteamShip:
    return CVisorEffectManagerMP1::kME_SteamShip;
  case kBE_WaterRunoff:
    return CVisorEffectManagerMP1::kME_WaterRunoff;
  default:
    return CVisorEffectManagerMP1::kME_None;
  }
}

COMPONENT_CASTS_SOURCE(CScriptHUDBillboardEffectMP1GOC, 0x7383d6b5)

CScriptHUDBillboardEffectMP1GOC::CScriptHUDBillboardEffectMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mEffectId(kInvalidUniqueId)
, mIsGlobal(false) {}

CScriptHUDBillboardEffectMP1GOC::~CScriptHUDBillboardEffectMP1GOC() {}

COMPONENT_TYPE_SOURCE(CScriptHUDBillboardEffectMP1GOC, 0x7383d6b5)

COMPONENT_INTERFACE_SOURCE(CScriptHUDBillboardEffectMP1GOC, 0x7383d6b5)

void CScriptHUDBillboardEffectMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1e77708e:
    OnAction_StartGlobalEffect(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x484a0d1f:
    OnAction_Stop(mgr, msg);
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
  case 0x764fcce7:
    OnAction_StartStatic(mgr, msg);
    break;
  case 0xc6d8b407:
    OnAction_Start(mgr, msg);
    break;
  case 0xe0cc3515:
    OnAction_StopStatic(mgr, msg);
    break;
  case 0xe0ef28da:
    OnAction_StopGlobalEffect(mgr, msg);
    break;
  }
}

void CScriptHUDBillboardEffectMP1GOC::OnActivationStateChange(CStateManager&, const CScriptMsg&) {}

void CScriptHUDBillboardEffectMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    StartEffect(mgr);
    if (Properties< SLdrScriptHUDBillboardEffectMP1 >().x4a_) {
      StartStatic(mgr);
    }
  }
}

void CScriptHUDBillboardEffectMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    StopEffect(mgr);
    StopStatic(mgr);
  }
}

void CScriptHUDBillboardEffectMP1GOC::OnAction_StartStatic(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    StartStatic(mgr);
  }
}

void CScriptHUDBillboardEffectMP1GOC::OnAction_StopStatic(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    StopStatic(mgr);
  }
}

void CScriptHUDBillboardEffectMP1GOC::OnAction_StartGlobalEffect(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    mIsGlobal = true;
    CVisorEffectManagerMP1* const effects = GameLogicMP1(mgr).GetVisorEffectManager();
    const CVisorEffectManagerMP1::EManagedEffectType type =
        GetManagedEffectType(Properties< SLdrScriptHUDBillboardEffectMP1 >().mHUDBillboardEffectTypeMP1);
    if (effects->GetManagedEffectRefCount(type) <= 0) {
      StartEffect(mgr);
    }
    effects->IncrementManagedEffectRefCount(type);
  }
}

void CScriptHUDBillboardEffectMP1GOC::OnAction_StopGlobalEffect(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    mIsGlobal = true;
    CVisorEffectManagerMP1* const effects = GameLogicMP1(mgr).GetVisorEffectManager();
    const CVisorEffectManagerMP1::EManagedEffectType type =
        GetManagedEffectType(Properties< SLdrScriptHUDBillboardEffectMP1 >().mHUDBillboardEffectTypeMP1);
    effects->DecrementManagedEffectRefCount(type);
    if (effects->GetManagedEffectRefCount(type) <= 0) {
      StopEffect(mgr);
    }
  }
}

void CScriptHUDBillboardEffectMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  if (!mIsGlobal) {
    StopEffect(mgr);
    StopStatic(mgr);
  }
}

void CScriptHUDBillboardEffectMP1GOC::StartEffect(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CVisorEffectManagerMP1* const effects = logic.GetVisorEffectManager();
  const int kind = Properties< SLdrScriptHUDBillboardEffectMP1 >().mHUDBillboardEffectTypeMP1;
  const bool addsParticles = kind == kBE_Electric || kind == kBE_Projectile;
  if (!addsParticles && mEffectId != kInvalidUniqueId) {
    logic.DeleteObjectRequest(mEffectId);
  }
  const CVisorEffectManagerMP1::EManagedEffectType type = GetManagedEffectType(kind);
  if (!addsParticles) {
    CreateEffect(mgr);
    if (kind != kBE_None) {
      effects->SetManagedEffect(type, mEffectId, mgr);
    }
    return;
  }
  if (mgr.GetObjectManager().GetComponentById(mEffectId) == nullptr) {
    CreateEffect(mgr);
    effects->SetManagedEffect(type, mEffectId, mgr);
  }
  if (kind == kBE_Projectile) {
    const int count = Properties< SLdrScriptHUDBillboardEffectMP1 >().x3c_;
    for (int i = 0; i < count; ++i) {
      effects->AddEffectParticle(CVisorEffectManagerMP1::kME_Projectile, mgr);
    }
  } else {
    effects->AddEffectParticle(type, mgr);
  }
}

void CScriptHUDBillboardEffectMP1GOC::CreateEffect(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CObjectId& area = EntityGOC()->GetAreaAssetId();
  rstl::optional_object< TToken< CGenDescription > > particle;
  if (Properties< SLdrScriptHUDBillboardEffectMP1 >().x8_ != gkInvalidAssetId) {
    particle = NParticleUtilsMP1::build_unlocked_gen_description(Properties< SLdrScriptHUDBillboardEffectMP1 >().x8_, area);
  }
  const uint type = gpResourceFactory->GetTypeById(Properties< SLdrScriptHUDBillboardEffectMP1 >().x18_);
  rstl::optional_object< TToken< CElectricDescription > > electric;
  if (type == CElectricDescription::ResType()) {
    const CObjectTag tag(CParticleElectric::StaticResType(), Properties< SLdrScriptHUDBillboardEffectMP1 >().x18_, area,
                         nullptr);
    if (tag.GetId() != gkInvalidAssetId) {
      electric = TToken< CElectricDescription >(gpResourceStore->GetObj(tag));
    }
  }
  rstl::optional_object< TToken< CParticleElectric2Description > > electric2;
  if (type == CParticleElectric2Description::ResType()) {
    const CObjectTag tag(CParticleElectric2::StaticResType(), Properties< SLdrScriptHUDBillboardEffectMP1 >().x18_, area,
                         nullptr);
    if (tag.GetId() != gkInvalidAssetId) {
      electric2 = TToken< CParticleElectric2Description >(gpResourceStore->GetObj(tag));
    }
  }
  mEffectId = CHUDBillboardEffectMP1GOC::CreateHUDBillboardEffect(
      mgr, particle, electric, electric2, Properties< SLdrScriptHUDBillboardEffectMP1 >().x28_,
      CHUDBillboardEffectMP1::EScaleType(!Properties< SLdrScriptHUDBillboardEffectMP1 >().x49_));
  if (Properties< SLdrScriptHUDBillboardEffectMP1 >().x48_) {
    if (CHUDBillboardEffectMP1* const effect = TCastToPtr< CHUDBillboardEffectMP1 >(logic.ObjectById(mEffectId))) {
      effect->SetRunIndefinitely(true);
    }
  }
}

void CScriptHUDBillboardEffectMP1GOC::StopEffect(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mEffectId != kInvalidUniqueId) {
    logic.DeleteObjectRequest(mEffectId);
  }
  const CVisorEffectManagerMP1::EManagedEffectType type =
      GetManagedEffectType(Properties< SLdrScriptHUDBillboardEffectMP1 >().mHUDBillboardEffectTypeMP1);
  if (type != CVisorEffectManagerMP1::kME_None && mIsGlobal) {
    CVisorEffectManagerMP1* const effects = logic.GetVisorEffectManager();
    if (effects->GetManagedEffectRefCount(type) <= 0) {
      effects->StopManagedEffect(mgr, type);
    }
  }
  mEffectId = kInvalidUniqueId;
}

void CScriptHUDBillboardEffectMP1GOC::StartStatic(CStateManager& mgr) {
  const SLdrScriptHUDBillboardEffectMP1& properties = Properties< SLdrScriptHUDBillboardEffectMP1 >();
  if (AsReal(properties.x44_) > 0.f && AsReal(properties.x40_) > 0.f) {
    GameLogicMP1(mgr).PlayerState()->StaticInterference().AddSource(GetUniqueId(), AsReal(properties.x40_),
                                                                    AsReal(properties.x44_));
  }
}

void CScriptHUDBillboardEffectMP1GOC::StopStatic(CStateManager& mgr) {
  GameLogicMP1(mgr).PlayerState()->StaticInterference().RemoveSource(GetUniqueId());
}

COMPONENT_CONSTRUCT(CScriptHUDBillboardEffectMP1GOC)
COMPONENT_SIZE(CScriptHUDBillboardEffectMP1GOC)
