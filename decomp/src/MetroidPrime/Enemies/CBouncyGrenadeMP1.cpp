#include "MetroidPrime/Enemies/CBouncyGrenadeMP1.hpp"

#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CCollisionInfoMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/NDynamicResolution.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CPerformanceHintManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGamePhysicsUtilsMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/optional_object.hpp"

static inline CElementGen*
CreateElementGen(CObjectId id, const CEntityGOC& entity, CStateManager& mgr,
                 const rstl::intrusive_ptr< CParticleExternalData >& data) {
  const TLockedToken< CGenDescription > desc =
      NParticleUtilsMP1::build_gen_description(id, entity.GetAreaAssetId());
  CGameArea& area = *entity.GetArea();
  return NParticleUtilsMP1::elementgen_build(
      area.GetSceneProxy(), desc, NParticleUtilsMP1::build_params(mgr, area, &entity, data));
}

static inline const CDamageInfoMP1 ScaleDamage(const CDamageInfoMP1& info, float scale) {
  return CDamageInfoMP1(info.GetWeaponMode(), scale * info.GetDamage(), info.GetRadius(),
                        scale * info.GetKnockBackPower(), CObjectId::Invalid(), 1.f,
                        CDataEnumValue::Invalid(), false);
}

CBouncyGrenadeMP1::CBouncyGrenadeMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                                     const CTransform4f& xf, const CModelDataMP1& model,
                                     const CActorParametersMP1& params, TUniqueId parentId,
                                     float velocity, const CBouncyGrenadeDataMP1& data,
                                     float explodePlayerDistance)
: CPhysicsActorMP1(info, xf, model, CMaterialListMP1(kMT_Solid, kMT_Projectile), model.GetBounds(),
                   SMoverData(data.GetVelocityInfo().mMass), params, 0.3f, 0.1f)
, mParticleData(mgr)
, mData(data)
, mNumBounces(data.GetNumBounces())
, mParentId(parentId)
, mElapsedTime(0.f)
, mElementGenCombat(CreateElementGen(data.GetElementGenDescId1(), *GetOwnerGOC()->EntityGOC(), mgr,
                                     mParticleData.mData))
, mElementGenXRay(CreateElementGen(data.GetElementGenDescId2(), *GetOwnerGOC()->EntityGOC(), mgr,
                                   mParticleData.mData))
, mElementGenThermal(CreateElementGen(data.GetElementGenDescId3(), *GetOwnerGOC()->EntityGOC(), mgr,
                                      mParticleData.mData))
, mElementGenTrail(CreateElementGen(data.GetElementGenDescId4(), *GetOwnerGOC()->EntityGOC(), mgr,
                                    mParticleData.mData))
, mExplodePlayerDistance(explodePlayerDistance)
, mLaunchXf(xf)
, mLaunchVelocity(velocity)
, mExploded(false)
, x530_1_(false) {
  mElementGenCombat->SetParticleEmission(false, CParticleGen::kR_Yes);
  mElementGenXRay->SetParticleEmission(false, CParticleGen::kR_Yes);
  mElementGenThermal->SetParticleEmission(false, CParticleGen::kR_Yes);
  mElementGenTrail->SetParticleEmission(true, CParticleGen::kR_Yes);
  if (mData.IsOmegaPirate()) {
    mPerformanceHint.mDynamicResolution.mMode = NDynamicResolution::kM_Monitor;
    mPerformanceHint.mDynamicResolution.mMonitor.x0_ = 2.666f;
    mPerformanceHint.mDynamicResolution.mMonitor.mScale = 1.f;
    mPerformanceHint.mDynamicResolution.mMonitor.x8_ = 0.95f;
  }
}

CBouncyGrenadeMP1::~CBouncyGrenadeMP1() {}

void CBouncyGrenadeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                        CStateManager& mgr) {
  CPhysicsActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    break;
  case kSM_Deleted:
    if (mData.IsOmegaPirate()) {
      mgr.GameData()->PerformanceHintManager().RemovePerformanceHint(mPerformanceHint);
    }
    break;
  case kSM_InitializedInArea: {
    SetConstantForceWR(mgr, GetMass(mgr) * (CVector3f::skUpVector * -kGravityAccel));
    SetVelocityWR(mgr, mLaunchVelocity * mLaunchXf.GetColumn(2));
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(CMaterialListMP1(kMT_Character));
    SetMaterialFilter(
        mgr, CMaterialFilterMP1::MakeIncludeExclude(GetMaterialFilter().GetIncludeList(), exclude));
    const CAABox bounds = GetBoundingBox();
    const float radius = (bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX()) * 0.5f;
    const rstl::ncrc_ptr< CCollidableObject > sphere = rstl::make_ncrc_ptr< CCollidableSphere >(
        GetOwnerGOC()->GetUniqueId(), NGamePhysicsUtilsMP1::TranslateMP1Material(GetMaterialList()),
        CSphere(CVector3f::skZeroVector, radius), CCollidableSphere::kTB_Unknown0);
    SetCollisionObject(mgr, sphere);
    SetMovementType(mgr, kMT_Swept);
    break;
  }
  default:
    break;
  }
}

void CBouncyGrenadeMP1::Think(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (GetActive()) {
    const CTransform4f orientation = GetTransform().GetRotation();
    const CVector3f translation = GetTransform().GetTranslation();
    const CVector3f scale = GetModelData()->GetScale();
    if (mExploded) {
      Stop(mgr);
      NParticleUtilsMP1::elementgen_set_orientation(*mElementGenCombat, orientation);
      NParticleUtilsMP1::elementgen_set_global_translation(*mElementGenCombat, translation);
      NParticleUtilsMP1::elementgen_set_global_scale(*mElementGenCombat, scale);
      mElementGenCombat->Update(dt, NParticle::TUpdateFlags(1));
      NParticleUtilsMP1::elementgen_set_orientation(*mElementGenXRay, orientation);
      NParticleUtilsMP1::elementgen_set_global_translation(*mElementGenXRay, translation);
      NParticleUtilsMP1::elementgen_set_global_scale(*mElementGenXRay, scale);
      mElementGenXRay->Update(dt, NParticle::TUpdateFlags(1));
      NParticleUtilsMP1::elementgen_set_orientation(*mElementGenThermal, orientation);
      NParticleUtilsMP1::elementgen_set_global_translation(*mElementGenThermal, translation);
      NParticleUtilsMP1::elementgen_set_global_scale(*mElementGenThermal, scale);
      mElementGenThermal->Update(dt, NParticle::TUpdateFlags(1));
    } else {
      NParticleUtilsMP1::elementgen_set_orientation(*mElementGenTrail, orientation);
      NParticleUtilsMP1::elementgen_set_global_translation(*mElementGenTrail, translation);
      NParticleUtilsMP1::elementgen_set_global_scale(*mElementGenTrail, scale);
      mElementGenTrail->Update(dt, NParticle::TUpdateFlags(1));
    }

    mElapsedTime += dt;
    if (mElapsedTime > 0.3f) {
      x530_1_ = true;
    }
    const CPlayerMP1& player = *logic.GetPlayer();
    const CVector3f playerPos = player.GetTransform().GetTranslation() +
                                player.GetEyeHeight() * CVector3f::skUpVector * 0.5f;
    const CVector3f delta = playerPos - translation;
    if (delta.MagSquared() < mExplodePlayerDistance * mExplodePlayerDistance) {
      Explode(mgr, kInvalidUniqueId);
    }
  }
  if (mExploded && mElementGenCombat->IsSystemDeletable() && mElementGenXRay->IsSystemDeletable() &&
      mElementGenThermal->IsSystemDeletable()) {
    logic.DeleteObjectRequest(GetUniqueId());
  }
}

void CBouncyGrenadeMP1::Explode(CStateManager& mgr, TUniqueId id) {
  if (mExploded) {
    return;
  }
  mExploded = true;
  RemoveMaterial(kMT_Solid, mgr);
  if (mData.IsOmegaPirate()) {
    mgr.GameData()->PerformanceHintManager().AddPerformanceHint(mPerformanceHint);
  }
  NMP1AudioUtils::CSfxManager::AddEmitter(mData.GetExplodeSfxId(), *GetOwnerGOC(), GetTransform(),
                                          CVector3f::skUpVector, false, false, 0x7f,
                                          ushort(GetAreaId().Value()));
  mElementGenCombat->SetParticleEmission(true, CParticleGen::kR_Yes);
  mElementGenXRay->SetParticleEmission(true, CParticleGen::kR_Yes);
  mElementGenThermal->SetParticleEmission(true, CParticleGen::kR_Yes);
  mElementGenTrail.reset();

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  bool isParent = id == mParentId;
  if (const CCollisionActorMP1* const actor =
          TCastToConstPtr< CCollisionActorMP1 >(logic.GetObjectById(id))) {
    isParent = actor->GetOwnerId() == mParentId;
  }
  const CDamageInfoMP1& damage = mData.GetDamageInfo();
  if (!isParent && id != kInvalidUniqueId) {
    logic.ApplyDamage(mgr, GetUniqueId(), id, GetUniqueId(), damage,
                      NStateManagerLogicDefaults::default_damage_filter(),
                      NStateManagerLogicDefaults::default_knockback_dir(),
                      rstl::optional_object< CVector3f >(), true);
  }

  if (damage.GetRadius() > 1.f) {
    const CVector3f pos = GetTransform().GetTranslation();
    const CVector3f extent = damage.GetRadius() * CVector3f::skOneVector;
    const CAABox bounds(pos - extent, pos + extent);
    const CMaterialFilterMP1 filter =
        CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Character, kMT_Player));
    TEntityList nearList;
    logic.BuildNearList(nearList, bounds, filter, nullptr);
    for (TEntityList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
      bool isParent = *it == mParentId;
      if (const CCollisionActorMP1* const actor =
              TCastToConstPtr< CCollisionActorMP1 >(logic.GetObjectById(*it))) {
        isParent = actor->GetOwnerId() == mParentId;
      }
      if (isParent) {
        continue;
      }
      if (const CActorMP1* const actor = static_cast< CActorMP1* >(logic.ObjectById(*it))) {
        const CVector3f delta =
            actor->GetTransform().GetTranslation() - GetTransform().GetTranslation();
        const float distance = delta.Magnitude();
        if (distance < damage.GetRadius()) {
          const float scale = (damage.GetRadius() - distance) / damage.GetRadius();
          logic.ApplyDamage(mgr, GetUniqueId(), *it, GetUniqueId(), ScaleDamage(damage, scale),
                            filter, NStateManagerLogicDefaults::default_knockback_dir(),
                            rstl::optional_object< CVector3f >(), true);
        }
      }
    }
  }
}

void CBouncyGrenadeMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  CActorMP1::Touch(other, mgr);
}

rstl::optional_object< CAABox > CBouncyGrenadeMP1::GetTouchBounds() const {
  return GetModelData()->GetBounds(GetTransform());
}

void CBouncyGrenadeMP1::CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                                     CStateManager& mgr) {
  static const CMaterialListMP1 skSolidTypes(kMT_Solid, kMT_Ceiling, kMT_Wall, kMT_Floor,
                                             kMT_Character);
  bool shouldExplode = false;
  if (id != mParentId) {
    if (const CEntityMP1* const entity = GameLogicMP1(mgr).GetObjectById(id)) {
      if (const CCollisionActorMP1* const actor = TCastToConstPtr< CCollisionActorMP1 >(entity)) {
        shouldExplode = actor->GetOwnerId() != mParentId;
      } else {
        shouldExplode = true;
      }
    }
  }
  if (shouldExplode) {
    Explode(mgr, id);
  } else {
    for (int i = 0; i < list.GetCount(); ++i) {
      const CCollisionInfoMP1& info = list.GetItem(i);
      if (!info.GetMaterialLeft().SharesMaterials(skSolidTypes)) {
        continue;
      }
      if (mNumBounces != 0) {
        const CVector3f& normal = CVector3f::Dot(GetVelocityWR(mgr), info.GetNormalLeft()) > 0.f
                                      ? info.GetNormalRight()
                                      : info.GetNormalLeft();
        const float speed = mData.GetVelocityInfo().mSpeed;
        const CVector3f impulse = (speed * GetMomentumWR(mgr).Magnitude()) * normal;
        const CAxisAngle angle(-speed * GetAngularMomentumWR(mgr));
        ApplyImpulseWR(mgr, impulse, angle);
        NMP1AudioUtils::CSfxManager::AddEmitter(mData.GetBounceSfxId(), *GetOwnerGOC(),
                                                GetTransform(), CVector3f::skUpVector, false, false,
                                                0x7f, ushort(GetAreaId().Value()));
        --mNumBounces;
      } else {
        Explode(mgr, kInvalidUniqueId);
      }
      break;
    }
  }
  CPhysicsActorMP1::CollidedWith(id, list, mgr);
}

void CBouncyGrenadeMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!mExploded) {
    GetModelData()->Render(*logic.RenderCommandState(), mgr, GetTransform(),
                           CModelFlagsMPT::Normal(), nullptr);
  } else if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
    NParticleUtilsMP1::render_particle(mgr, *logic.RenderCommandState(), *mElementGenXRay, 1.f);
  }
}

void CBouncyGrenadeMP1::AddToRenderer(const CFrustumPlanes& planes,
                                      const CStateManager& mgr) const {
  CPhysicsActorMP1::AddToRenderer(planes, mgr);
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mExploded) {
    switch (logic.GetPlayerState()->GetActiveVisor(mgr)) {
    case CPlayerStateMP1::kPV_Combat:
    case CPlayerStateMP1::kPV_Scan:
      logic.AddParticleGen(*mElementGenCombat, 0.f);
      break;
    case CPlayerStateMP1::kPV_Thermal:
      logic.AddParticleGen(*mElementGenThermal, 0.f);
      break;
    default:
      break;
    }
  } else {
    logic.AddParticleGen(*mElementGenTrail, 0.f);
  }
}
