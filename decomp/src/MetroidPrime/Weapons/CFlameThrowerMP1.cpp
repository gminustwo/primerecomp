#include "MetroidPrime/Weapons/CFlameThrowerMP1.hpp"

#include "Collision/CCollidableAABoxMP1.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/COBBox.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Collision/NCollisionBoolean.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"

CFlameThrowerMP1::CFlameThrowerMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                                   const TToken< CWeaponDescription >& desc, CGameArea& area,
                                   const CObjectId& areaAssetId, const rstl::string& name,
                                   EWeaponType type, const CFlameInfoMP1& flame,
                                   const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                                   const CDamageInfoMP1& damage, TUniqueId owner, uint attribs,
                                   SPlayerFrozenStateDataShip1 frozen, float warpPointOffset)
: CGameProjectileMP1(mgr, info, desc, area, name, type, xf, excludeMaterial, damage, owner,
                     kInvalidUniqueId, attribs, false, CVector3f(1.f, 1.f, 1.f),
                     rstl::optional_object< TLockedToken< CGenDescription > >(),
                     rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
                     CObjectId::Invalid(), false, 1.f, false)
, mFlameXf(xf)
, mParticleWaitDelayTimer(0.f)
, mFireStopTimer(0.f)
, x44c_(flame.GetX3c())
, mFlameDesc(NParticleUtilsMP1::build_gen_description(flame.GetFlameFxId(), areaAssetId))
, mCollidingEffectId(flame.GetCollidingFxId())
, mCollisionWarp(mgr)
, mWarpedDesc(NParticleUtilsMP1::build_gen_description(flame.GetWarpedFxId(), areaAssetId))
, mFlameWarp(flame.GetLength(), xf.GetTranslation(), (flame.GetAttributes() & 4) != 0,
             warpPointOffset)
, mFlameState(kFS_Default)
, mFrozenState(frozen)
, mFiring(false)
, mParticlesActive(false)
, mConeCollision((flame.GetAttributes() & 2) != 0)
, mFreezesAround((flame.GetAttributes() & 8) != 0)
, mNeedsCollisionWarp(false) {}

CFlameThrowerMP1::~CFlameThrowerMP1() {}

rstl::optional_object< CAABox > CFlameThrowerMP1::GetTouchBounds() const {
  return rstl::optional_object< CAABox >();
}

void CFlameThrowerMP1::Touch(CActorMP1& other, CStateManager& mgr) {}

void CFlameThrowerMP1::Think(float dt, CStateManager& mgr) {
  CWeaponMP1::Think(dt, mgr);
  if (!GetActive()) {
    return;
  }

  TryAddCollisionWarp();
  UpdateFlameState(dt, mgr);

  const CVector3f flamePoint = mFlameXf.GetTranslation();
  const EFlameState state = mFlameState;
  const bool firing = state == kFS_FireActive || state == kFS_FireStopTimer;
  if (firing) {
    mCollisionWarp.Activate(true);
    mFlameWarp.Activate(true);
    mFlameWarp.SetWarpPoint(flamePoint);
    mFlameWarp.SetStateManager(mgr);
    if (mFlameGen.get() != nullptr) {
      NParticleUtilsMP1::elementgen_set_translation(*mFlameGen, flamePoint);
      NParticleUtilsMP1::elementgen_set_orientation(*mFlameGen, mFlameXf.GetRotation());
    }
    if (mWarpedGen.get() != nullptr) {
      NParticleUtilsMP1::elementgen_set_translation(*mWarpedGen, flamePoint);
      NParticleUtilsMP1::elementgen_set_orientation(*mWarpedGen, mFlameXf.GetRotation());
    }
  } else {
    mCollisionWarp.Activate(false);
    mFlameWarp.Activate(false);
  }

  if (mFlameGen.get() != nullptr) {
    mFlameGen->Update(dt, NParticle::TUpdateFlags(1));
  }
  if (mWarpedGen.get() != nullptr) {
    mWarpedGen->Update(dt, NParticle::TUpdateFlags(1));
  }
  mFlameWarp.SetMaxDistSq(0.f);
  mFlameWarp.SetFloatingPoint(flamePoint);

  if (firing && mFlameWarp.IsProcessed()) {
    const rstl::reserved_vector< CVector3f, 9 >& points = mFlameWarp.GetCollisionPoints();
    CVector3f min = points[0];
    CVector3f max = points[0];
    for (const CVector3f* it = points.begin() + 1; it != points.end(); ++it) {
      if (it->GetX() < min.GetX()) {
        min.SetX(it->GetX());
      }
      if (it->GetY() < min.GetY()) {
        min.SetY(it->GetY());
      }
      if (it->GetZ() < min.GetZ()) {
        min.SetZ(it->GetZ());
      }
      if (it->GetX() > max.GetX()) {
        max.SetX(it->GetX());
      }
      if (it->GetY() > max.GetY()) {
        max.SetY(it->GetY());
      }
      if (it->GetZ() > max.GetZ()) {
        max.SetZ(it->GetZ());
      }
    }
    TUniqueId id = kInvalidUniqueId;
    mFlameBounds = CAABox(min, max);
    const CRayCastResultMP1 result = DoCollisionCheck(id, mFlameBounds, mgr);
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (TCastToPtr< CActorMP1 >(logic.ObjectById(id)) != nullptr) {
      ApplyFlameDamageToActors(mgr, id, dt);
    } else if (result.IsValid()) {
      const CDamageInfoMP1 damage = GetCurrentDamageInfo().MakeScaledForTime(dt);
      if (mFreezesAround && !logic.GetPlayer()->GetFrozenState()) {
        DoRadialFreeze(result.GetPoint(), damage, mgr);
      }
      logic.ApplyDamageToWorld(mgr, GetOwnerId(), *this, result.GetPoint(), damage, GetFilter());
    }
  }

  SetTransform(mFlameXf.GetRotation());
  SetTranslation(mFlameXf.GetTranslation());
}

void CFlameThrowerMP1::TryAddCollisionWarp() {
  if (!mNeedsCollisionWarp) {
    return;
  }
  const TParticlePtrArray< CParticleGen >& children = mFlameGen->GetChildren();
  for (CParticleGen** it = children.begin(); it != children.end(); ++it) {
    if (mCollidingEffectId == (*it)->GetDescription().GetObjectTag().GetId()) {
      (*it)->AddModifier(&mCollisionWarp);
      mNeedsCollisionWarp = false;
      return;
    }
  }
}

float CFlameThrowerMP1::UpdateFlameState(float dt, CStateManager& mgr) {
  switch (mFlameState) {
  case kFS_FireStart:
    mFlameState = kFS_FireActive;
    break;
  case kFS_FireStopTimer:
    mFireStopTimer += 4.f * dt;
    if (mFireStopTimer > 1.f) {
      mFireStopTimer = 1.f;
      mFlameState = kFS_FireWaitForParticlesDone;
      mFiring = false;
    }
    break;
  case kFS_FireWaitForParticlesDone:
    mParticleWaitDelayTimer += dt;
    if (mParticleWaitDelayTimer > 0.1f && mWarpedGen.get() != nullptr &&
        mWarpedGen->GetParticleCountRecursive() == 0) {
      mFlameState = kFS_Default;
      Reset(mgr, true);
    }
    break;
  default:
    break;
  }
  return 0.f;
}

CRayCastResultMP1 CFlameThrowerMP1::DoCollisionCheck(TUniqueId& idOut, const CAABox& bounds,
                                                     CStateManager& mgr) {
  CRayCastResultMP1 result;
  TEntityList nearList;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.BuildNearList(nearList, bounds, CMaterialFilterMP1::skPassEverything, this);
  const rstl::reserved_vector< CVector3f, 9 >& points = mFlameWarp.GetCollisionPoints();
  if (mConeCollision && points.size() > 0) {
    const float radiusPitch =
        (mFlameWarp.GetMaxSize() - mFlameWarp.GetMinSize()) / float(points.size()) * 0.5f;
    float radius = radiusPitch;
    for (int i = 1; i < points.size(); ++i) {
      const CVector3f delta = points[i] - points[i - 1];
      CTransform4f xf = close_enough(delta, CVector3f::skZeroVector, 0.0001f)
                            ? CTransform4f::skIdentity
                            : CTransform4f::LookAt(points[i - 1], points[i], CVector3f::skUpVector,
                                                   1.9073486e-06f);
      xf.SetTranslation(points[i - 1] + delta * 0.5f);
      const COBBox obb(xf, CVector3f(radius, radius, delta.Magnitude() * 0.5f));
      for (TEntityList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
        CActorMP1* const actor = static_cast< CActorMP1* >(logic.ObjectById(*it));
        if (actor == nullptr) {
          continue;
        }
        const CProjectileTouchResult touch = CanCollideWith(*actor, mgr);
        if (touch.GetActorId() == kInvalidUniqueId) {
          continue;
        }
        const rstl::optional_object< CAABox > touchBounds = actor->GetTouchBounds();
        if (!touchBounds.valid() || !obb.IntersectsAABox(*touchBounds)) {
          continue;
        }
        const CCollidableAABoxMP1 box(*touchBounds, actor->GetMaterialList());
        const CVector3f toActor = actor->GetAimPosition(mgr, 0.f) - mFlameXf.GetTranslation();
        result = box.CastRay(mFlameXf.GetTranslation(), toActor.AsNormalized(), toActor.Magnitude(),
                             CMaterialFilterMP1::skPassEverything, CTransform4f::skIdentity);
        if (result.IsValid()) {
          return result;
        }
      }
      radius += radiusPitch;
    }
  } else {
    for (int i = 0; i < points.size() - 1; ++i) {
      const float length = (points[i + 1] - points[i]).Magnitude();
      if (length <= 0.f) {
        break;
      }
      result = RayCollisionCheckWithWorld(idOut, points[i], points[i + 1], length, nearList, mgr);
      if (result.IsValid()) {
        break;
      }
    }
  }
  return result;
}

void CFlameThrowerMP1::ApplyFlameDamageToActors(CStateManager& mgr, TUniqueId id, float dt) {
  FreezePlayer(id, mgr);
  ApplyDamageToActors(mgr, GetCurrentDamageInfo().MakeScaledForTime(dt));
}

void CFlameThrowerMP1::DoRadialFreeze(const CVector3f& pos, const CDamageInfoMP1& damage,
                                      CStateManager& mgr) {
  const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Player));
  const CVector3f extent = CVector3f(1.f, 1.f, 1.f) * damage.GetRadius();
  const CAABox bounds(pos - extent, pos + extent);
  TEntityList nearList;
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.BuildNearList(nearList, bounds, filter, this);
  for (TEntityList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    CActorMP1* const actor = static_cast< CActorMP1* >(logic.ObjectById(*it));
    if (actor == nullptr || actor->GetUniqueId() == GetOwnerId()) {
      continue;
    }

    const CVector3f actorPos = actor->GetTransform().GetTranslation();
    CVector3f direction = GetTransform().GetTranslation() - actorPos;
    if (!(direction.MagSquared() < damage.GetRadius() * damage.GetRadius())) {
      if (!actor->GetTouchBounds().valid() ||
          !NCollisionBoolean::Sphere_AABox(CSphere(actorPos, damage.GetRadius()),
                                           *actor->GetTouchBounds())) {
        continue;
      }
    }

    const CDamageVulnerabilityMP1* vulnerability;
    if (damage.GetRadius() > 1.1920929e-07f && direction.Magnitude() / damage.GetRadius() > 0.f) {
      direction.Normalize();
      vulnerability =
          actor->GetDamageVulnerability(actor->GetUniqueId(), actorPos, direction, damage);
    } else {
      vulnerability = actor->GetDamageVulnerability();
    }
    if (vulnerability->WeaponHurts(damage.GetWeaponMode(), CDamageVulnerabilityMP1::kRD_Yes) &&
        damage.GetRadiusDamage(*vulnerability) > 0.f) {
      FreezePlayer(actor->GetUniqueId(), mgr);
    }
  }
}

void CFlameThrowerMP1::Reset(CStateManager& mgr, bool deactivate) {
  SetFlameLightActive(false);
  if (deactivate) {
    SetActive(false);
    mParticlesActive = false;
    mFlameState = kFS_Default;
    mParticleWaitDelayTimer = 0.f;
    mFireStopTimer = 0.f;
    if (mFlameGen.get() != nullptr) {
      mFlameGen->ShutdownEffect();
    }
    if (mWarpedGen.get() != nullptr) {
      mWarpedGen->ShutdownEffect();
    }
    mFlameWarp.Reset(mFlameXf.GetTranslation());
  } else {
    if (mFlameGen.get() != nullptr) {
      mFlameGen->ShutdownEffect();
    }
    if (mWarpedGen.get() != nullptr) {
      mWarpedGen->ShutdownEffect();
    }
    mParticlesActive = false;
    mFlameState = kFS_FireStopTimer;
  }
}

void CFlameThrowerMP1::UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr) {
  mFlameXf = xf;
}

void CFlameThrowerMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (mFlameGen.get() != nullptr) {
    GameLogicMP1(mgr).AddParticleGen(*mFlameGen, 0.f);
  }
  EnsureRendered(mgr, mFlameXf.GetTranslation(), GetSortingBounds(mgr));
}

void CFlameThrowerMP1::Render(const CStateManager& mgr) const {}

void CFlameThrowerMP1::Fire(const CTransform4f& xf, CStateManager& mgr, bool b) {
  SetActive(true);
  mFiring = true;
  mParticlesActive = true;
  mFlameState = kFS_FireStart;
  mFlameBounds = CAABox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f));
  CreateFlameParticles(mgr);
}

void CFlameThrowerMP1::CreateFlameParticles(CStateManager& mgr) {
  {
    CGameArea& area = *GetOwnerGOC()->EntityGOC()->GetArea();
    mFlameGen = rstl::single_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
        area.GetSceneProxy(), mFlameDesc,
        NParticleUtilsMP1::build_params(mgr, area, this, mParticleData.mData)));
  }
  if (mFlameGen.get() != nullptr) {
    SetFlameLightActive(true);
    if (mCollidingEffectId == mFlameGen->GetDescription().GetObjectTag().GetId()) {
      mFlameGen->AddModifier(&mCollisionWarp);
      mNeedsCollisionWarp = false;
    } else {
      mNeedsCollisionWarp = mCollidingEffectId != CObjectId::Invalid();
    }
  }

  CGameArea& area = *GetOwnerGOC()->EntityGOC()->GetArea();
  mWarpedGen = rstl::single_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
      area.GetSceneProxy(), mWarpedDesc,
      NParticleUtilsMP1::build_params(mgr, area, this, mParticleData.mData)));
  if (mWarpedGen.get() != nullptr) {
    mFlameWarp.Reset(mFlameXf.GetTranslation());
    mWarpedGen->AddModifier(&mFlameWarp);
  }
}

void CFlameThrowerMP1::SetFlameLightActive(bool active) {
  if (mFlameGen.get() != nullptr) {
    mFlameGen->EnableSystemLights(active);
  }
}

void CFlameThrowerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                       CStateManager& mgr) {
  switch (msg) {
  case kSM_Registered:
    SetThermalFlags(kTF_Hot);
    GameLogicMP1(mgr).AddWeaponId(GetOwnerId(), GetType());
    break;
  case kSM_Deleted:
    GameLogicMP1(mgr).RemoveWeaponId(GetOwnerId(), GetType());
    break;
  default:
    break;
  }
  CGameProjectileMP1::AcceptScriptMsg(msg, sender, mgr);
}

bool CFlameThrowerMP1::AreEffectsFinished() const {
  return (mFlameGen.get() == nullptr || mFlameGen->IsSystemDeletable()) &&
         (mWarpedGen.get() == nullptr || mWarpedGen->IsSystemDeletable());
}

void CFlameThrowerMP1::FreezePlayer(TUniqueId id, CStateManager& mgr) {
  CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
  if (player->GetUniqueId() == id && mFrozenState.x0_ != gkInvalidAssetId &&
      mFrozenState.x30_ != gkInvalidAssetId) {
    player->SetFrozenState(mgr, mFrozenState, GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
  }
}
