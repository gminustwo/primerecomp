#include "MetroidPrime/ScriptObjects/CScriptBeamMP1.hpp"

#include "Kyoto/CGuid.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CPlasmaProjectileMP1GOC.hpp"
#include "MetroidPrime/Weapons/CPlasmaProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"

CScriptBeamMP1::CScriptBeamMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                               const TToken< CWeaponDescription >& weapon, const CBeamInfoMP1& beamInfo,
                               const CDamageInfoMP1& damage, const CObjectId& electricBeam)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(), CActorParametersMP1(), kInvalidUniqueId)
, mWeaponDescription(weapon)
, mBeamInfo(beamInfo)
, mDamageInfo(damage)
, mProjectileId(kInvalidUniqueId)
, mElectricBeam(electricBeam) {}

CScriptBeamMP1::~CScriptBeamMP1() {}

void CScriptBeamMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered:
    mProjectileId = CPlasmaProjectileMP1GOC::CreatePlasmaProjectileGameObject(
        mgr, mWeaponDescription, rstl::string_l(""), mDamageInfo.GetWeaponMode().GetType(), mBeamInfo, GetTransform(),
        kMT_Projectile, mDamageInfo, GetUniqueId(), GetOwnerGOC()->EntityGOC()->GetAreaId(),
        CWeaponAssetInfoMP1(CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
                            CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid()),
        mElectricBeam, CGuid::skInvalidGuidBase, false, CWeaponMP1::kPA_KeepInCinematic, NPlasmaProjectileMP1::kRMB_No);
    break;
  case kSM_Deleted:
    logic.DeleteObjectRequest(mProjectileId);
    break;
  case kSM_Increment:
    if (CPlasmaProjectileMP1* const beam = static_cast< CPlasmaProjectileMP1* >(logic.ObjectById(mProjectileId))) {
      beam->ResetBeam(mgr, true);
      beam->Fire(GetTransform(), mgr, false);
    }
    break;
  case kSM_Decrement:
    if (CPlasmaProjectileMP1* const beam = static_cast< CPlasmaProjectileMP1* >(logic.ObjectById(mProjectileId))) {
      if (beam->GetActive()) {
        beam->ResetBeam(mgr, false);
      }
    }
    break;
  default:
    break;
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptBeamMP1::Think(float dt, CStateManager& mgr) {
  if (CPlasmaProjectileMP1* const beam =
          static_cast< CPlasmaProjectileMP1* >(GameLogicMP1(mgr).ObjectById(mProjectileId))) {
    if (beam->GetActive()) {
      beam->UpdateFx(GetTransform(), dt, mgr);
    }
  } else {
    mProjectileId = kInvalidUniqueId;
  }
}
