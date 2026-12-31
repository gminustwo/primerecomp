#include "MetroidPrime/Enemies/CRipperMP1.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGrappleParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CControlledPlatformMP1RuntimeGOC.hpp"
#include "MetroidPrime/Components/CGrapplePointMP1RuntimeGOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/Player/CGrappleArmMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CControlledPlatformMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptGrapplePointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"

CRipperMP1::CRipperMP1(const CEntityInfoMP1& info, CPatternedMP1::EFlavorType type,
                       const CTransform4f& transform, const CModelDataMP1& modelData,
                       const CPatternedInfoMP1& patternedInfo,
                       const CActorParametersMP1& actorParams,
                       const CGrappleParametersMP1& grappleParams, const CAABox& platformBounds)
: CPatternedMP1(kPA_Ripper, type, info, transform, modelData, patternedInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Flyer, actorParams, CKnockBackMgrMP1::kCS_Medium)
, mPlatformBounds(platformBounds)
, mGrappleParams(grappleParams)
, mGrapplePoint(kInvalidUniqueId)
, mPlatform(kInvalidUniqueId)
, mMuted(false) {
  KnockBackCtrl().EnableKnockBackPhysics(false);
  KnockBackCtrl().SetAnimReactionRange(CKnockBackMgrMP1::kAR_Flinch,
                                       CKnockBackMgrMP1::kAR_KnockBack);
}

void* CRipperMP1::TypesMatch(int type) const {
  if (type == kTI_CRipperMP1) {
    return const_cast< CRipperMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}

void CRipperMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  ProcessGrapplePoint(mgr);
  const CPlayerMP1* player = nullptr;
  if (mGrapplePoint == kInvalidUniqueId ||
      (player = GameLogicMP1(mgr).GetPlayer(), player->GetOrbitTargetId() != mGrapplePoint) ||
      player->GetGrappleState() == CPlayerMP1::kGS_None) {
    CPatternedMP1::Think(dt, mgr);
    if (mMuted) {
      SetMuted(false);
      mMuted = false;
    }
    return;
  }

  const CGrappleArmMP1::EArmState armState = player->GetPlayerGun()->GetGrappleArm().GetAnimState();
  if (player->GetGrappleState() == CPlayerMP1::kGS_Firing &&
      static_cast< uint >(armState) <= CGrappleArmMP1::kAS_Three) {
    CPatternedMP1::Think(dt, mgr);
    return;
  }

  Stop(mgr);
  if (!mMuted) {
    KnockBack(GetTransform().GetColumn(2), mgr,
              CDamageInfoMP1(CWeaponModeMP1(), 0.f, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                             CDataEnumValue::Invalid(), false),
              0.f, true, false);
    CPatternedMP1::Think(dt, mgr);
    SetMuted(true);
    mMuted = true;
  }
}

void CRipperMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, sender, mgr);

  switch (msg) {
  case kSM_Registered: {
    BodyCtrl()->Activate(mgr);
    AddMaterial(kMT_Immovable, mgr);
    RemoveMaterial(kMT_Solid, mgr);

    if (GetFlavorType() == kFT_One) {
      AddGrapplePoint(mgr);
      RemoveMaterial(kMT_Orbit, mgr);
    }
    CreatePlatform(mgr);
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(
                 CMaterialListMP1(kMT_Solid),
                 CMaterialListMP1(kMT_NoStaticCollision, kMT_NoPlatformCollision, kMT_Platform)));
    break;
  }
  case kSM_Deleted: {
    RemoveGrapplePoint(mgr);
    RemovePlatform(mgr);
    break;
  }
  case kSM_Activate:
    AddGrapplePoint(mgr);
    CreatePlatform(mgr);
    break;
  case kSM_Deactivate: {
    RemoveGrapplePoint(mgr);
    RemovePlatform(mgr);
    break;
  }
  default:
    break;
  }
}
EWeaponCollisionResponseTypes CRipperMP1::GetCollisionResponseType(CStateManager& p1,
                                                                   const CVector3f& position,
                                                                   const CVector3f& direction,
                                                                   const CWeaponModeMP1& mode,
                                                                   int projectileAtrib) const {
  EWeaponCollisionResponseTypes ret = kWCR_RipperNormal;
  if (!GetDamageVulnerability()->WeaponHits(mode, CDamageVulnerabilityMP1::kRD_No)) {
    ret = kWCR_RipperShielded;
  }

  return ret;
}

void CRipperMP1::KnockBack(const CVector3f& direction, CStateManager& mgr,
                           const CDamageInfoMP1& damage, float mag, bool direct, bool inDeferred) {
  CPatternedMP1::KnockBack(direction, mgr, damage, mag, direct, inDeferred);
  BodyCtrl()->CommandMgr().DeliverCmd(CBCKnockBackCmdMP1(-direction, pas::kS_One));
}

bool CRipperMP1::PathOver(CStateManager& mgr, float arg) { return false; }

void CRipperMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  BodyCtrl()->CommandMgr().SetSteeringBlendMode(kSBM_FullSpeed);
  BodyCtrl()->CommandMgr().SetSteeringSpeedRange(1.f, 1.f);
  CPatternedMP1::Patrol(mgr, msg, arg);
}

void CRipperMP1::AddGrapplePoint(CStateManager& mgr) {
  if (mGrapplePoint != kInvalidUniqueId) {
    return;
  }

  mGrapplePoint = CGrapplePointMP1RuntimeGOC::CreateGrapplePointGameObject(
      true, mgr, GetTransform(), mGrappleParams, GetOwnerGOC()->EntityGOC()->GetAreaId());
}

void CRipperMP1::RemoveGrapplePoint(CStateManager& mgr) {
  if (mGrapplePoint == kInvalidUniqueId) {
    return;
  }

  GameLogicMP1(mgr).DeleteObjectRequest(mGrapplePoint);
  mGrapplePoint = kInvalidUniqueId;
}

void CRipperMP1::ProcessGrapplePoint(CStateManager& mgr) {
  if (GetFlavorType() == kFT_One && mGrapplePoint != kInvalidUniqueId) {
    if (CScriptGrapplePointMP1* gp =
            TCastToPtr< CScriptGrapplePointMP1 >(GameLogicMP1(mgr).ObjectById(mGrapplePoint))) {
      static_cast< CActorMP1* >(static_cast< CEntityMP1* >(gp))->SetTransform(GetTransform());
    }
  }
}

void CRipperMP1::CreatePlatform(CStateManager& mgr) {
  if (mPlatform != kInvalidUniqueId) {
    return;
  }

  mPlatform = CControlledPlatformMP1RuntimeGOC::CreateControlledPlatformGameObject(
      GetActive(), mgr, GetUniqueId(), GetOwnerGOC()->EntityGOC()->GetAreaId(), GetTransform(),
      mPlatformBounds, rstl::optional_object< TLockedToken< COBBoxCollisionTree > >());
  if (CControlledPlatformMP1* platform =
          TCastToPtr< CControlledPlatformMP1 >(GameLogicMP1(mgr).ObjectById(mPlatform))) {
    platform->AddMaterial(kMT_ProjectilePassthrough, mgr);
    if (CPhysicsObject* object = platform->PhysicsObject(mgr)) {
      const CCollisionMaterial collisionMaterial = object->GetState().GetCollisionMaterial();
      CMaterialListMP1 material =
          NGamePhysicsUtilsMP1::TranslateCollisionMaterial(collisionMaterial);
      material.Remove(kMT_ProjectilePassthrough);
      object->State().SetCollisionMaterial(NGamePhysicsUtilsMP1::TranslateMP1Material(material));
    }
  }
}

void CRipperMP1::RemovePlatform(CStateManager& mgr) {
  if (mPlatform == kInvalidUniqueId) {
    return;
  }

  GameLogicMP1(mgr).DeleteObjectRequest(mPlatform);
  mPlatform = kInvalidUniqueId;
}
