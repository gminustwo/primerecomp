#include "MetroidPrime/Weapons/CIceAttackProjectileMP1.hpp"
#include "Reprimed.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Components/CCollisionActorMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

static const float skExplosionInterval = 0.05f;

static const CMaterialFilterMP1 skWallNearFilter =
    CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Wall, kMT_Platform));
static const CMaterialFilterMP1 skNearFilter =
    CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Floor, kMT_Wall, kMT_Platform));
static const CIncludeExcludeCollisionFilterMP1
    skFloorFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Floor)));
static const CIncludeExcludeCollisionFilterMP1
    skWallFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Wall)));
static const CIncludeExcludeCollisionFilterMP1 skWallRayFilter(skWallNearFilter);
static const CIncludeExcludeCollisionFilterMP1 skRayFilter(skNearFilter);

CIceAttackProjectileMP1::CIceAttackProjectileMP1(CStateManager& mgr, const CEntityInfoMP1& info, CGameArea& area,
                                                 TToken< CGenDescription > trail, TToken< CGenDescription > explosion,
                                                 TToken< CGenDescription > moving, TUniqueId owner,
                                                 const CTransform4f& xf, const CDamageInfoMP1& damage,
                                                 const CAABox& bounds, float speed, float turnSpeed,
                                                 const SPlayerFrozenStateDataShip1& frozenData, CObjectId movingSound,
                                                 CObjectId explosionSound)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Projectile, kMT_CameraPassthrough), CActorParametersMP1(),
            kInvalidUniqueId)
, mParticleData(mgr)
, mTrailDesc(trail)
, mExplosionDesc(explosion)
, mMovingDesc(moving)
, mOwnerId(owner)
, mDamage(damage)
, mCurrentDamage(damage)
, mBounds(bounds)
, mSpeed(speed)
, mTurnSpeed(turnSpeed)
, mMoveTime(0.f)
, mExplosionTimer(0.f)
, mFrameCount(0)
, mFrozenData(frozenData)
, mMovingSoundId(movingSound)
, mExplosionSoundId(explosionSound)
, mFinishedMoving(false)
, mExplosionSoundStarted(false)
, mUseWorldRay(false)
, mStopsAtWalls(true) {
  mMovingGen = rstl::auto_ptr< CElementGen >(NParticleUtilsMP1::elementgen_build(
      area.GetSceneProxy(), TLockedToken< CGenDescription >(mMovingDesc),
      NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData)));
}

CIceAttackProjectileMP1::~CIceAttackProjectileMP1() {}

void CIceAttackProjectileMP1::Touch(CActorMP1& actor, CStateManager& mgr) {
  if (actor.GetUniqueId() != mOwnerId) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!logic.GetPlayer()->GetFrozenState()) {
    logic.GetPlayer()->SetFrozenState(mgr, mFrozenData, GetOwnerGOC()->EntityGOC()->GetAreaAssetId());
    logic.ApplyDamage(mgr, GetUniqueId(), actor.GetUniqueId(), GetUniqueId(), mDamage,
                      NStateManagerLogicDefaults::default_damage_filter(),
                      NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(), true);
  }
}

rstl::optional_object< CAABox > CIceAttackProjectileMP1::GetTouchBounds() const {
  if (GetActive()) {
    return mBounds->GetTransformedAABox(GetTransform());
  }
  return rstl::optional_object< CAABox >();
}

void CIceAttackProjectileMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.AddDrawableActor(*this, logic.GetCameraManager()->GetCurrentCameraTransform(mgr).GetColumn(2) * -1000.f,
                         GetRenderBoundsCached(), GetSortBias(), GetWaterSortType());
}

void CIceAttackProjectileMP1::Render(const CStateManager& mgr) const {
  NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mMovingGen, 1.f);
  for (int i = mTrailObjects.size(); i != 0; --i) {
    mTrailObjects[i - 1].AddToRenderer(CFrustumPlanes(), mgr);
  }
}

void CIceAttackProjectileMP1::CTrailObject::AddToRenderer(const CFrustumPlanes& planes,
                                                          const CStateManager& mgr) const {
  if (mTrail.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mTrail, 1.f);
  }
  if (mExplosion.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mExplosion, 1.f);
  }
}

static inline void AccumulateRenderBoundsOf(const CElementGen* gen, CAABox& bounds) {
  if (gen != nullptr) {
    const CAABoxOptional& particleBounds = gen->GetRenderBounds();
    if (particleBounds.valid()) {
      const CAABox box = *particleBounds;
      bounds.AccumulateBounds(box.GetMinPoint());
      bounds.AccumulateBounds(box.GetMaxPoint());
    }
  }
}

inline void CIceAttackProjectileMP1::CTrailObject::AccumulateRenderBounds(CAABox& bounds) const {
  AccumulateRenderBoundsOf(mTrail.get(), bounds);
  AccumulateRenderBoundsOf(mExplosion.get(), bounds);
}

void CIceAttackProjectileMP1::CalculateRenderBounds() {
  CActorMP1::CalculateRenderBounds();
  CAABox bounds = GetRenderBoundsCached();
  for (int i = 0; i < mTrailObjects.size(); ++i) {
    mTrailObjects[i].AccumulateRenderBounds(bounds);
  }
  SetRenderBounds(bounds);
}

void CIceAttackProjectileMP1::CreateTrailObject(CStateManager& mgr, const CVector3f& normal, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const TUniqueId collisionId = CCollisionActorMP1GOC::CreateCollisionActorGameObject(
      false, mgr, GetTransform(), GetAreaId(), GetUniqueId(), 3.f, 0.001f);
  if (CCollisionActorMP1* const collision = static_cast< CCollisionActorMP1* >(logic.ObjectById(collisionId))) {
    collision->SetTransform(GetTransform());
    collision->SetTranslation(collision->GetTranslation() - CVector3f(-0.f, 1.f, 0.f));
    collision->AddMaterial(kMT_Immovable, kMT_CameraPassthrough, mgr);
    collision->RemoveMaterial(kMT_NoPlayerCollision, mgr);
    CMaterialFilterMP1 filter = collision->GetMaterialFilter();
    filter.ExcludeList().Add(CMaterialListMP1(kMT_Projectile, kMT_Character));
    collision->SetMaterialFilter(mgr, filter);
  }

  CGameArea& area = *Area();
  CElementGen* const gen = NParticleUtilsMP1::build_elementgen_use_system_orientation_at_time_of_particle_creation(
      TLockedToken< CGenDescription >(mTrailDesc), area.GetSceneProxy(),
      NParticleUtilsMP1::build_params(mgr, area, this, mParticleData.mData));
  const CTrailObject trail(gen, collisionId, GetTranslation(), normal,
                           GetTransform().Rotate(CVector3f(-0.f, 0.f, mSpeed * dt)));
  if (mTrailObjects.capacity() <= mTrailObjects.size()) {
    mTrailObjects.reserve(mTrailObjects.size() + 1);
  }
  mTrailObjects.push_back(trail);
}

void CIceAttackProjectileMP1::UpdateTrailObjects(float dt, CStateManager& mgr) {
  if (mFinishedMoving) {
    mExplosionTimer += dt;
    if (mExplosionTimer > skExplosionInterval) {
      if (!mExplosionSoundStarted) {
        if (mTrailObjects.size() > 0) {
          mExplosionSound = NMP1AudioUtils::CSfxManager::AddEmitter(
              mExplosionSoundId, *GetOwnerGOC(), CTransform4f(CMatrix3f::skIdentity, mTrailObjects[0].GetPosition()),
              CVector3f::skZeroVector, true, true, 0x7f, 0);
        }
        mExplosionSoundStarted = true;
      }
      mExplosionTimer -= skExplosionInterval;
      for (int i = 0; i < mTrailObjects.size(); ++i) {
        CTrailObject& trail = mTrailObjects[i];
        if (!trail.ExplosionStarted()) {
          CGameArea& area = *Area();
          trail.StartExplosion(NParticleUtilsMP1::elementgen_build(
                                   area.GetSceneProxy(), TLockedToken< CGenDescription >(mExplosionDesc),
                                   NParticleUtilsMP1::build_params(mgr, area, this, mParticleData.mData)),
                               mgr);
          break;
        }
      }
    }
    // The sound goes along with the explosions, up to the last piece.
    if (mExplosionSoundStarted && mExplosionSound.IsPlaying() && mTrailObjects.size() > 0) {
      int next = 1;
      while (next < mTrailObjects.size() && mTrailObjects[next].ExplosionStarted()) {
        ++next;
      }
      if (next < mTrailObjects.size()) {
        static const float skRate = ReciprocalEstimateF(skExplosionInterval);
        const CVector3f& from = mTrailObjects[next - 1].GetPosition();
        const CVector3f& to = mTrailObjects[next].GetPosition();
        const float t = mExplosionTimer * skRate;
        const CVector3f position = from * (1.f - t) + to * t;
        const CVector3f velocity = (to - from) * skRate;
        mExplosionSound.SetTransformAndVelocity(CTransform4f::Translate(position), velocity);
      } else {
        const CTransform4f last =
            mTrailObjects.size() == 1
                ? CTransform4f(CMatrix3f::skIdentity, mTrailObjects[0].GetPosition())
                : CTransform4f::Translate(mTrailObjects[mTrailObjects.size() - 1].GetPosition());
        mExplosionSound.SetTransform(last);
        mExplosionSound.Stop();
        mExplosionSound.SetNull();
      }
    }
  }
  const CPhysicsActorMP1* const owner =
      static_cast< const CPhysicsActorMP1* >(GameLogicMP1(mgr).GetObjectById(mOwnerId));
  for (int i = 0; i < mTrailObjects.size(); ++i) {
    mTrailObjects[i].Update(dt, mgr, owner, *this);
  }
}

bool CIceAttackProjectileMP1::CTrailObject::ExplosionStarted() const {
  return mExplosion.get() != nullptr || mExplosionStarted;
}

void CIceAttackProjectileMP1::CTrailObject::StartExplosion(CElementGen* gen, CStateManager& mgr) {
  mExplosion = rstl::auto_ptr< CElementGen >(gen);
  NParticleUtilsMP1::elementgen_set_orientation(*mExplosion, NParticleUtilsMP1::elementgen_get_orientation(*mTrail));
  NParticleUtilsMP1::elementgen_set_translation(
      *mExplosion, NParticleUtilsMP1::elementgen_get_translation(*mTrail) + CVector3f(-0.f, 0.5f, 0.f));
  mExplosionStarted = true;
  mExplosion->SetParticleEmission(true, CParticleGen::kR_Yes);
  DeleteCollisionObject(mgr);
}

void CIceAttackProjectileMP1::CTrailObject::Update(float dt, CStateManager& mgr, const CPhysicsActorMP1* owner,
                                                   CEntityMP1& projectile) {
  if (!mCollisionActive) {
    // It becomes solid once its owner is out of the way.
    if (CPhysicsActorMP1* const collision =
            static_cast< CPhysicsActorMP1* >(GameLogicMP1(mgr).ObjectById(mCollisionId))) {
      if (!NPhysicsCollision::GetCollision_Boolean(*collision->GetCollisionPrimitive(),
                                                   collision->GetPrimitiveTransform(), *owner->GetPhysicsObject(mgr),
                                                   CPassAllCollisionFilter())) {
        collision->SetActive(true);
        mCollisionActive = true;
      }
    }
  }
  if (mTrail.get() != nullptr && mCreatedParticles < 3) {
    CVector3f normal = mNormal;
    CRandom16& random = projectile.Area()->Random();
    normal.SetX(normal.GetX() + random.RangeF(-0.4f, 0.4f));
    normal.SetY(normal.GetY() + random.RangeF(-0.4f, 0.4f));
    normal.SetZ(normal.GetZ() + random.RangeF(-0.4f, 0.4f));
    const CVector3f up =
        CTransform4f::RotateY(CRelAngle::FromDegrees(random.RangeF(0.f, 360.f))) * CVector3f::skForwardVector;
    const CTransform4f orientation =
        CTransform4f::LookAt(CVector3f::skZeroVector, normal.AsNormalized(), up, 1.9073486e-06f);
    const float radius = mStep.Magnitude();
    const float x = random.RangeF(-radius, radius);
    const float z = random.RangeF(-radius, radius);
    NParticleUtilsMP1::elementgen_set_translation(*mTrail, mPosition + CVector3f(x, -1.f, z));
    NParticleUtilsMP1::elementgen_set_orientation(*mTrail, orientation);
    NParticleUtilsMP1::elementgen_force_particle_creation_after_external_transform_data_was_set(*mTrail, 1);
    NParticleUtilsMP1::elementgen_set_orientation(*mTrail, CTransform4f::skIdentity);
    ++mCreatedParticles;
    mPosition += mStep;
  }
  if (mTrail.get() != nullptr && (mElapsed < 0.3f || mExplosion.get() != nullptr)) {
    mTrail->SetParticleEmission(false, CParticleGen::kR_Yes);
    mTrail->Update(dt, NParticle::TUpdateFlags(1));
  }
  mElapsed += dt;
  if (mExplosion.get() != nullptr) {
    mExplosion->Update(dt, NParticle::TUpdateFlags(1));
    if (mExplosion->IsSystemDeletable()) {
      delete mExplosion.release();
      mExplosion = rstl::auto_ptr< CElementGen >();
    }
  }
  if (mTrail.get() != nullptr && mTrail->IsSystemDeletable()) {
    delete mTrail.release();
    mTrail = rstl::auto_ptr< CElementGen >();
  }
}

void CIceAttackProjectileMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!mFinishedMoving) {
    if (const CActorMP1* const owner = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mOwnerId))) {
      CVector3f delta = owner->GetTranslation() - GetTranslation();
      const CVector3f flatDelta(delta.GetX(), 0.f, delta.GetZ());
      if (flatDelta.MagSquared() < 25.f) {
        mTurnSpeed = 0.f;
      }
      if (delta.IsNormalizable()) {
        delta.Normalize();
        delta = GetTransform().TransposeRotate(delta);
        const float difference = CVector3f::GetAngleDiff(CVector3f::skForwardVector, delta);
        const float angle = delta.GetX() >= 0.f ? difference : -difference;
        const float turn = CMath::FastMin(CMath::FastMax(-mTurnSpeed * dt, angle), mTurnSpeed * dt);
        CTransform4f xf = GetTransform();
        xf.RotateLocalY(CRelAngle::FromRadians(turn));
        SetTransform(xf);
      }
    }
    mMoveTime += dt;
    CVector3f position = GetTransform() * CVector3f(-0.f, 0.f, mSpeed * dt);
    CRayCastResultMP1 floorResult;
    if (mUseWorldRay) {
      TUniqueId id = kInvalidUniqueId;
      TEntityList nearList;
      const CVector3f origin = position + CVector3f(-0.f, 2.75f, 0.f);
      const CVector3f direction = CVector3f::skDownVector;
      const CMaterialFilterMP1 filter = mStopsAtWalls ? skWallNearFilter : skNearFilter;
      const CIncludeExcludeCollisionFilterMP1& rayFilter = mStopsAtWalls ? skWallRayFilter : skRayFilter;
      logic.BuildNearList(nearList, origin, direction, 5.5f, filter, nullptr);
      floorResult = logic.RayWorldIntersection(id, origin, direction, 5.5f, rayFilter, nearList);
    } else {
      floorResult = logic.RayStaticIntersection(position, CVector3f::skDownVector, 4.f, skFloorFilter);
    }
    const bool hasFloor = floorResult.IsValid();
    if (hasFloor) {
      position = floorResult.GetPoint() + CVector3f(-0.f, 1.f, 0.f);
    }
    bool hasWall = false;
    if (mStopsAtWalls) {
      hasWall = logic.RayStaticIntersection(position, GetTransform().Rotate(CVector3f::skForwardVector), 3.f,
                                            skWallFilter)
                    .IsValid();
    }
    SetTranslation(position);
    if (mMovingSound.IsPlaying()) {
      const CTransform4f& xf = GetTransform();
      mMovingSound.SetTransformAndVelocity(xf, GetTransform().GetColumn(2) * mSpeed);
    }
    if (mMoveTime > 3.f || hasWall || !hasFloor) {
      mFinishedMoving = true;
      if (mMovingSound.IsPlaying()) {
        mMovingSound.Stop();
        mMovingSound.SetNull();
      }
    }
    mFrameCount += PORT_SIXTIETHS;
    if (PORT_SIXTIETHS != 0 && mFrameCount % 4 == 0 && hasFloor) {
      CreateTrailObject(mgr, floorResult.GetPlane().GetNormal(), dt);
    }
  }
  UpdateTrailObjects(dt, mgr);
  NParticleUtilsMP1::elementgen_set_orientation(*mMovingGen, GetTransform().GetRotation());
  NParticleUtilsMP1::elementgen_set_global_translation(
      *mMovingGen, GetTranslation() + GetTransform().GetColumn(2) - GetTransform().GetColumn(1));
  mMovingGen->Update(dt, NParticle::TUpdateFlags(1));
  if (mFinishedMoving) {
    mMovingGen->SetParticleEmission(false, CParticleGen::kR_Yes);
    bool finished = !mMovingGen->HasAnyParticlesRecursive();
    for (int i = 0; i < mTrailObjects.size(); ++i) {
      if (!mTrailObjects[i].ExplosionFinished()) {
        finished = false;
        break;
      }
    }
    if (finished) {
      logic.DeleteObjectRequest(GetUniqueId());
    }
  }
  mCurrentDamage = mDamage.MakeScaledForTime(dt);
}

bool CIceAttackProjectileMP1::CTrailObject::ExplosionFinished() const {
  return mExplosionStarted && mExplosion.get() == nullptr;
}

void CIceAttackProjectileMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Registered: {
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    SetActive(true);
    const CVector3f right =
        CVector3f::Cross(GetTransform().GetColumn(2), CVector3f::skUpVector).AsNormalized();
    const CVector3f forward = CVector3f::Cross(CVector3f::skUpVector, right).AsNormalized();
    SetTransform(CTransform4f::FromColumns(-right, CVector3f::skUpVector, forward, GetTranslation()));
    mMovingSound = NMP1AudioUtils::CSfxManager::AddEmitter(mMovingSoundId, *GetOwnerGOC(), GetTransform(),
                                                           CVector3f::skZeroVector, true, true, 0x7f, 0);
    break;
  }
  case kSM_Deleted:
    if (sender == kInvalidUniqueId) {
      for (int i = 0; i < mTrailObjects.size(); ++i) {
        mTrailObjects[i].DeleteCollisionObject(mgr);
      }
    }
    mMovingSound.Stop();
    mMovingSound.SetNull();
    mExplosionSound.Stop();
    mExplosionSound.SetNull();
    break;
  default:
    break;
  }
}

void CIceAttackProjectileMP1::CTrailObject::DeleteCollisionObject(CStateManager& mgr) {
  if (mCollisionId != kInvalidUniqueId) {
    GameLogicMP1(mgr).DeleteObjectRequest(mCollisionId);
    mCollisionId = kInvalidUniqueId;
  }
}

CIceAttackProjectileMP1::CTrailObject::CTrailObject(CElementGen* gen, TUniqueId collisionId, const CVector3f& position,
                                                    const CVector3f& normal, const CVector3f& step)
: mTrail(gen)
, mCollisionId(collisionId)
, mElapsed(0.f)
, mPosition(position)
, mNormal(normal)
, mStep(step)
, mCreatedParticles(0)
, mCollisionActive(false)
, mExplosionStarted(false) {}
