#include "MetroidPrime/Enemies/CFlaahgraPlantsMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/COBBox.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CCollisionActorMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "rstl/optional_object.hpp"

CFlaahgraPlantsMP1::CFlaahgraPlantsMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                                       TToken< CGenDescription > desc,
                                       const CActorParametersMP1& actParms, TUniqueId owner,
                                       const CTransform4f& xf, const CDamageInfoMP1& damage,
                                       const CVector3f& extents)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Projectile), actParms, kInvalidUniqueId)
, mParticleData(mgr)
, mElementGen(NParticleUtilsMP1::elementgen_build(
      TLockedToken< CGenDescription >(desc), GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                      mParticleData.mData)))
, mOwnerId(owner)
, mDamageInfo(damage)
, mLastDt(0.f)
, mOBBox(xf, extents)
, mCollisionActor(kInvalidUniqueId) {
  NParticleUtilsMP1::elementgen_set_orientation(*mElementGen, xf.GetRotation());
  NParticleUtilsMP1::elementgen_set_translation(*mElementGen, xf.GetTranslation());
  NParticleUtilsMP1::enable_particle_render_in_depth_pre_pass(*mElementGen);
  mAABox = mOBBox.CalculateAABox(CTransform4f::skIdentity);
}

CFlaahgraPlantsMP1::~CFlaahgraPlantsMP1() {}

void CFlaahgraPlantsMP1::Touch(CActorMP1& act, CStateManager& mgr) {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  if (act.GetUniqueId() == player->GetUniqueId() && mAABox.valid()) {
    const COBBox playerBox = COBBox::FromAABox(player->GetBoundingBox(), CTransform4f::skIdentity);
    if (!mOBBox.OBBIntersectsBox(playerBox)) {
      return;
    }
    const CDamageInfoMP1 damage(mDamageInfo.GetWeaponMode(), mDamageInfo.GetDamage() * mLastDt,
                                mDamageInfo.GetRadius(), mDamageInfo.GetKnockBackPower(),
                                CObjectId::Invalid(), 1.f, CDataEnumValue::Invalid(), true);
    const CMaterialFilterMP1 filter =
        CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), CMaterialListMP1());
    const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
    const CVector3f right = -GetTransform().GetColumn(0);
    const CVector3f knockBack = CVector3f::Dot(delta, right) > 0.f ? right : -right;
    GameLogicMP1(mgr).ApplyDamage(mgr, GetUniqueId(), act.GetUniqueId(), GetUniqueId(), damage,
                                  filter, knockBack, rstl::optional_object< CVector3f >(), true);
  }
}

rstl::optional_object< CAABox > CFlaahgraPlantsMP1::GetTouchBounds() const {
  return GetActive() ? mAABox : rstl::optional_object< CAABox >();
}

void CFlaahgraPlantsMP1::AddToRenderer(const CFrustumPlanes& frustum,
                                       const CStateManager& mgr) const {
  GameLogicMP1(mgr).AddParticleGen(*mElementGen, 0.f);
  CActorMP1::AddToRenderer(frustum, mgr);
}

void CFlaahgraPlantsMP1::Think(float dt, CStateManager& mgr) {
  if (GetActive()) {
    mElementGen->Update(dt, NParticle::TUpdateFlags(1));
    mLastDt = dt;
  }
  if (mElementGen->IsSystemDeletable()) {
    GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
  }
}

void CFlaahgraPlantsMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid,
                                         CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, uid, mgr);
  switch (msg) {
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    mElementGen->SetParticleEmission(true, CParticleGen::kR_Yes);
    SetActive(true);
    if (mCollisionActor == kInvalidUniqueId) {
      const CVector3f extent = mOBBox.GetSize() + CVector3f(0.f, 5.f, 10.f);
      mCollisionActor = CCollisionActorMP1GOC::CreateCollisionActorGameObject(
          true, mgr, GetTransform(), GetAreaId(), GetUniqueId(), extent, CVector3f::skZeroVector,
          0.001f);
      if (CCollisionActorMP1* actor =
              static_cast< CCollisionActorMP1* >(GameLogicMP1(mgr).ObjectById(mCollisionActor))) {
        actor->SetTransform(GetTransform());
        actor->SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(
                                          CMaterialListMP1(kMT_Player),
                                          CMaterialListMP1(kMT_Trigger, kMT_CollisionActor,
                                                           kMT_NoStaticCollision, kMT_Character)));
        actor->MaterialList().Add(kMT_Immovable);
        actor->MaterialList().Add(kMT_ProjectilePassthrough);
      }
    }
    break;
  case kSM_Deleted:
    if (mCollisionActor != kInvalidUniqueId) {
      GameLogicMP1(mgr).DeleteObjectRequest(mCollisionActor);
    }
    break;
  }
}
