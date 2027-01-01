#include "MetroidPrime/CCollisionActorManagerMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CCollisionActorMP1GOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

static const float skEpsilon = 1.1920929e-07f;
static const float skLookAtEpsilon = 1.9073486e-06f;

static inline CTransform4f ModelScale(const CActorMP1& actor) {
  // The game takes the model's own for a CScale3f here.
  return CTransform4f::Scale(reinterpret_cast< const CScale3f& >(actor.GetModelData()->GetScale()));
}

SJointCollisionDescriptionMP1 SJointCollisionDescriptionMP1::SphereCollision(CSegId pivotId, float radius,
                                                                             const rstl::string& name, float mass) {
  return SJointCollisionDescriptionMP1(kCT_Sphere, pivotId, CSegId(), CVector3f::skZeroVector, CVector3f::skZeroVector,
                                       radius, 0.f, kOT_Zero, name, mass);
}

SJointCollisionDescriptionMP1
SJointCollisionDescriptionMP1::SphereSubdivideCollision(CSegId pivotId, CSegId nextId, float radius,
                                                        float maxSeparation, EOrientationType orientType,
                                                        const rstl::string& name, float mass) {
  return SJointCollisionDescriptionMP1(kCT_SphereSubdivide, pivotId, nextId, CVector3f::skZeroVector,
                                       CVector3f::skZeroVector, radius, maxSeparation, orientType, name, mass);
}

SJointCollisionDescriptionMP1 SJointCollisionDescriptionMP1::AABoxCollision(CSegId pivotId, const CVector3f& bounds,
                                                                            const rstl::string& name, float mass) {
  return SJointCollisionDescriptionMP1(kCT_AABox, pivotId, CSegId(), bounds, CVector3f::skZeroVector, 0.f, 0.f,
                                       kOT_Zero, name, mass);
}

SJointCollisionDescriptionMP1
SJointCollisionDescriptionMP1::OBBAutoSizeCollision(CSegId pivotId, CSegId nextId, const CVector3f& bounds,
                                                    EOrientationType orientType, const rstl::string& name,
                                                    float mass) {
  return SJointCollisionDescriptionMP1(kCT_OBBAutoSize, pivotId, nextId, bounds, CVector3f::skZeroVector, 0.f, 0.f,
                                       orientType, name, mass);
}

SJointCollisionDescriptionMP1 SJointCollisionDescriptionMP1::OBBCollision(CSegId pivotId, const CVector3f& bounds,
                                                                          const CVector3f& pivotPoint,
                                                                          const rstl::string& name, float mass) {
  return SJointCollisionDescriptionMP1(kCT_OBB, pivotId, CSegId(), bounds, pivotPoint, 0.f, 0.f, kOT_Zero, name, mass);
}

CCollisionActorManagerMP1::CCollisionActorManagerMP1(
    CStateManager& mgr, TUniqueId owner, TAreaId area,
    const rstl::vector< SJointCollisionDescriptionMP1 >& descriptions, bool active)
: mOwnerId(owner), mActive(active), mDestroyed(false), mPhysicsActive(true) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(owner));
  if (actor == nullptr) {
    return;
  }
  const CAnimDataMP1* const animData = actor->GetAnimationData();
  const CTransform4f worldXf = actor->GetTransform();
  const CVector3f scale = actor->GetModelData()->GetScale();
  const CTransform4f scaleXf = CTransform4f::Scale(scale);
  mDescriptions.reserve(descriptions.size());
  for (rstl::vector< SJointCollisionDescriptionMP1 >::const_iterator it = descriptions.begin();
       it != descriptions.end(); ++it) {
    SJointCollisionDescriptionMP1 desc = *it;
    desc.ScaleAllBounds(scale);
    const CTransform4f pivotXf = GetWRLocatorTransform(*animData, desc.mPivotId, worldXf, scaleXf);
    if (desc.mNextId == CSegId()) {
      TUniqueId id;
      if (desc.mType == SJointCollisionDescriptionMP1::kCT_OBB) {
        id = CCollisionActorMP1GOC::CreateCollisionActorGameObject(
            active, mgr, pivotXf.AsOrthonormalized(), area, mOwnerId, desc.mBounds, desc.mPivotPoint, desc.mMass);
      } else if (desc.mType == SJointCollisionDescriptionMP1::kCT_Sphere) {
        id = CCollisionActorMP1GOC::CreateCollisionActorGameObject(active, mgr, pivotXf.AsOrthonormalized(), area,
                                                                   mOwnerId, desc.mRadius, desc.mMass);
      } else {
        id = CCollisionActorMP1GOC::CreateCollisionActorGameObject(active, mgr, pivotXf.AsOrthonormalized(), area,
                                                                   mOwnerId, desc.mBounds, desc.mMass);
      }
      mDescriptions.push_back(*it);
      mDescriptions.back().mActorId = id;
    } else {
      const CTransform4f nextXf = GetWRLocatorTransform(*animData, desc.mNextId, worldXf, scaleXf);
      const float distance = (nextXf.GetTranslation() - pivotXf.GetTranslation()).Magnitude();
      if (desc.mType == SJointCollisionDescriptionMP1::kCT_OBBAutoSize) {
        if (!(distance <= skEpsilon)) {
          const TUniqueId id = CCollisionActorMP1GOC::CreateCollisionActorGameObject(
              active, mgr, CTransform4f::skIdentity, area, mOwnerId,
              CVector3f(desc.mBounds.GetX(), desc.mBounds.GetY(), distance + desc.mBounds.GetZ()),
              CVector3f(0.f, 0.f, distance * 0.5f), desc.mMass);
          if (CActorMP1* const box = static_cast< CActorMP1* >(logic.ObjectById(id))) {
            if (desc.mOrientationType == SJointCollisionDescriptionMP1::kOT_Zero) {
              box->SetTransform(pivotXf.AsOrthonormalized());
            } else {
              CVector3f up = pivotXf.GetColumn(1);
              const CVector3f delta = (nextXf.GetTranslation() - pivotXf.GetTranslation()).AsNormalized();
              if (__builtin_fabsf(1.f - __builtin_fabsf(CVector3f::Dot(delta, up))) < 100.f * skEpsilon) {
                up = pivotXf.GetColumn(2);
              }
              box->SetTransform(CTransform4f::LookAt(pivotXf.GetTranslation(), pivotXf.GetTranslation() + delta, up,
                                                     skLookAtEpsilon)
                                    .AsOrthonormalized());
            }
            mDescriptions.push_back(*it);
            mDescriptions.back().mActorId = id;
          }
        }
      } else {
        const TUniqueId id = CCollisionActorMP1GOC::CreateCollisionActorGameObject(
            active, mgr, pivotXf.AsOrthonormalized(), area, mOwnerId, desc.mRadius, desc.mMass);
        mDescriptions.push_back(
            SJointCollisionDescriptionMP1::SphereCollision(desc.mPivotId, desc.mRadius, desc.mName, 0.001f));
        mDescriptions.back().mActorId = id;
        const uint num = uint(distance / desc.mMaxSeparation);
        if (num != 0) {
          mDescriptions.reserve(mDescriptions.capacity() + num);
          const float pitch = distance / float(num + 1);
          for (uint i = 0; i < num; ++i) {
            const float separation = pitch * float(i + 1);
            mDescriptions.push_back(SJointCollisionDescriptionMP1::SphereSubdivideCollision(
                desc.mPivotId, desc.mNextId, desc.mRadius, separation, SJointCollisionDescriptionMP1::kOT_One,
                desc.mName, 0.001f));
            const TUniqueId newId = CCollisionActorMP1GOC::CreateCollisionActorGameObject(
                active, mgr, CTransform4f::skIdentity, area, mOwnerId, desc.mRadius, desc.mMass);
            if (CActorMP1* const sphere = static_cast< CActorMP1* >(logic.ObjectById(newId))) {
              if (desc.mOrientationType == SJointCollisionDescriptionMP1::kOT_Zero) {
                sphere->SetTransform(
                    CTransform4f::Translate(pivotXf.GetTranslation() + separation * pivotXf.GetColumn(2)));
              } else {
                CVector3f up = pivotXf.GetColumn(1);
                const CVector3f delta = (nextXf.GetTranslation() - pivotXf.GetTranslation()).AsNormalized();
                if (__builtin_fabsf(1.f - __builtin_fabsf(CVector3f::Dot(delta, up))) < 100.f * skEpsilon) {
                  up = pivotXf.GetColumn(2);
                }
                sphere->SetTransform(CTransform4f::Translate(
                    pivotXf.GetTranslation() +
                    separation *
                        CTransform4f::LookAt(CVector3f::skZeroVector, delta, up, skLookAtEpsilon).GetColumn(2)));
              }
              mDescriptions.back().mActorId = newId;
            }
          }
        }
      }
    }
  }
}

CTransform4f CCollisionActorManagerMP1::GetWRLocatorTransform(const CAnimDataMP1& anim, CSegId id,
                                                              const CTransform4f& world, const CTransform4f& scale) {
  CTransform4f xf = anim.GetLocatorTransform(id);
  const CVector3f origin = world * (scale * xf.GetTranslation());
  xf = world.MultiplyIgnoreTranslation(xf);
  xf.SetTranslation(origin);
  return xf;
}

CCollisionActorManagerMP1::~CCollisionActorManagerMP1() {}

void CCollisionActorManagerMP1::Update(float dt, CStateManager& mgr, EUpdateOptions options) {
  SetPhysicsActive(mgr, true);
  if (!mActive) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CActorMP1* const owner = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mOwnerId));
  if (owner == nullptr || !owner->HasAnimation()) {
    return;
  }
  const CAnimDataMP1* const animData = owner->GetAnimationData();
  const CTransform4f worldXf = owner->GetTransform();
  const CTransform4f scaleXf = ModelScale(*owner);
  for (int i = 0; i < mDescriptions.size(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mDescriptions[i];
    CCollisionActorMP1* const actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(desc.mActorId));
    if (actor == nullptr) {
      continue;
    }
    const CTransform4f pivotXf =
        GetWRLocatorTransform(*animData, desc.mPivotId, worldXf, scaleXf).AsOrthonormalized();
    CVector3f origin = pivotXf.GetTranslation();
    if (desc.mType == SJointCollisionDescriptionMP1::kCT_OBB ||
        desc.mType == SJointCollisionDescriptionMP1::kCT_OBBAutoSize) {
      if (desc.mOrientationType == SJointCollisionDescriptionMP1::kOT_Zero) {
        const CQuaternion rotation = CQuaternion::FromMatrix(pivotXf);
        actor->SetTransform(rotation.BuildTransform4f(actor->GetTranslation()));
      } else {
        const CTransform4f nextXf = GetWRLocatorTransform(*animData, desc.mNextId, worldXf, scaleXf);
        const CQuaternion rotation =
            CQuaternion::FromMatrix(CTransform4f::LookAt(pivotXf.GetTranslation(), nextXf.GetTranslation(),
                                                         pivotXf.GetColumn(1), skLookAtEpsilon)
                                        .AsOrthonormalized());
        actor->SetTransform(rotation.BuildTransform4f(actor->GetTranslation()));
      }
    } else if (desc.mType == SJointCollisionDescriptionMP1::kCT_SphereSubdivide) {
      if (desc.mOrientationType == SJointCollisionDescriptionMP1::kOT_Zero) {
        origin += pivotXf.GetColumn(2) * desc.mMaxSeparation;
      } else {
        const CTransform4f nextXf =
            GetWRLocatorTransform(*animData, desc.mNextId, worldXf, scaleXf).AsOrthonormalized();
        origin += CTransform4f::LookAt(origin, nextXf.GetTranslation(), pivotXf.GetColumn(1), skLookAtEpsilon)
                      .GetColumn(2) *
                  desc.mMaxSeparation;
      }
    }
    if (options == kUO_ObjectSpace && actor->GetActive()) {
      MoveActor(dt, mgr, *actor, origin);
    } else {
      actor->SetTranslation(origin);
      actor->Stop(mgr);
    }
  }
}

// New in Remastered: it stops where it meets the player, who is pushed.
[[gnu::always_inline]] inline void CCollisionActorManagerMP1::MoveActor(float dt, CStateManager& mgr, CCollisionActorMP1& actor,
                                                 const CVector3f& origin) {
  const CTransform4f& actorXf = actor.GetTransform();
  CVector3f movement = actorXf.TransposeRotate(origin - actorXf.GetTranslation());
  actor.MoveToOR(mgr, movement, dt);
  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  if (!actor.Ship1_ShouldResolveCollisionForObject(player)) {
    return;
  }
  if (!actor.GetMaterialFilter().Passes(player.GetMaterialList()) && !actor.Get_x475()) {
    return;
  }
  const CMotionStateMP1 motion = actor.PredictMotion(mgr, dt);
  const CPassAllCollisionFilter filter;
  const CAABox box = actor.GetCollisionPrimitive()->GetTransformedAABox(actor.GetTransform());
  const CAABox playerBox = player.GetCollisionPrimitive()->GetTransformedAABox(player.GetTransform());
  CAABox volume = actor.GetMotionVolume(mgr, dt);
  volume.AccumulateBounds(box.GetMinPoint());
  volume.AccumulateBounds(box.GetMaxPoint());
  if (!playerBox.DoBoundsOverlap(volume)) {
    return;
  }
  if (!motion.GetTranslation().IsNormalizable()) {
    movement = CVector3f::skZeroVector;
    return;
  }
  const float distance = motion.GetTranslation().Magnitude();
  const CVector3f direction = motion.GetTranslation() / distance;
  const CAABox own = actor.GetCollisionPrimitive()->GetAABox();
  const CVector3f size = own.GetMaxPoint() - own.GetMinPoint();
  const float step = CMath::FastMin(distance, size[size.GetSmallestMagnitudeDim()] * 0.5f);
  if (!(step > 0.f)) {
    return;
  }
  const int count = int(distance / step);
  bool collided = false;
  if (count < 10) {
    for (int i = 0; i <= count; ++i) {
      const float at = i != count ? step * float(i) : distance;
      const CTransform4f xf = CTransform4f::Translate(direction * at + actor.GetTranslation());
      if (CCollidableObject::GetCollision_Boolean(*actor.GetCollisionPrimitive(), xf, *player.GetCollisionPrimitive(),
                                                  player.GetTransform(), filter)) {
        const float reach = CMath::FastMax(at - step, 0.f) -
                            (playerBox.GetMaxPoint().GetX() - playerBox.GetMinPoint().GetX());
        const CVector3f way = direction * reach;
        movement = actor.GetTransform().TransposeRotate(way);
        collided = true;
        break;
      }
    }
  } else {
    const CTransform4f xf = CTransform4f::Translate(actor.GetTranslation() + motion.GetTranslation());
    if (CCollidableObject::GetCollision_Boolean(*actor.GetCollisionPrimitive(), xf, *player.GetCollisionPrimitive(),
                                                player.GetTransform(), filter)) {
      const float reach =
          distance - 2.f * step - (playerBox.GetMaxPoint().GetX() - playerBox.GetMinPoint().GetX());
      if (reach > 0.f) {
        const CVector3f way = direction * reach;
        movement = actor.GetTransform().TransposeRotate(way);
      } else {
        movement = CVector3f::skZeroVector;
      }
      collided = true;
    }
  }
  if (!collided) {
    return;
  }
  const CVector3f normal = -motion.GetTranslation().AsNormalizedOrZero();
  if (normal.GetX() != 0.f || normal.GetY() != 0.f || normal.GetZ() != 0.f) {
    const CVector3f before = actor.GetVelocityWR(mgr);
    actor.Ship1_ResolveCollisionVsObject((1.f / dt) * motion.GetTranslation(), player, normal, mgr, 0.f);
    const CVector3f change = (actor.GetVelocityWR(mgr) - before) * dt;
    movement += actor.GetTransform().TransposeRotate(change);
  }
  actor.MoveToOR(mgr, movement, dt);
}

void CCollisionActorManagerMP1::SetPhysicsActive(CStateManager& mgr, bool active) {
  if (mPhysicsActive != active) {
    mPhysicsActive = active;
    for (int i = 0; i < mDescriptions.size(); ++i) {
      CCollisionActorMP1* const actor =
          TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mDescriptions[i].mActorId));
      if (actor != nullptr && actor->GetActive()) {
        actor->SetPhysicsActive(mgr, mPhysicsActive);
        actor->SetUseInSortedLists(mPhysicsActive);
      }
    }
  }
}

void CCollisionActorManagerMP1::Destroy(CStateManager& mgr) {
  for (int i = 0; i < mDescriptions.size(); ++i) {
    GameLogicMP1(mgr).DeleteObjectRequest(mDescriptions[i].mActorId);
  }
  mDestroyed = true;
}

bool CCollisionActorManagerMP1::GetActive() const { return mActive; }

void CCollisionActorManagerMP1::SetActive(CStateManager& mgr, bool active) {
  mActive = active;
  for (int i = 0; i < mDescriptions.size(); ++i) {
    CEntityMP1* const entity = GameLogicMP1(mgr).ObjectById(mDescriptions[i].mActorId);
    if (entity != nullptr && entity->GetActive() != active) {
      entity->SetActive(active);
    }
  }
  if (active) {
    Update(0.f, mgr, kUO_WorldSpace);
  }
}

void CCollisionActorManagerMP1::AddMaterialList(CStateManager& mgr, const CMaterialListMP1& list) {
  for (int i = 0; i < mDescriptions.size(); ++i) {
    if (CActorMP1* const actor =
            TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mDescriptions[i].mActorId))) {
      actor->SetMaterialList(mgr, actor->GetMaterialList().Union(list));
    }
  }
}

// Unlike the other it leaves the physics world's copy alone.
void CCollisionActorManagerMP1::RemoveMaterialList(CStateManager& mgr, const CMaterialListMP1& list) {
  for (int i = 0; i < mDescriptions.size(); ++i) {
    if (CActorMP1* const actor =
            TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mDescriptions[i].mActorId))) {
      actor->MaterialList().Remove(list);
    }
  }
}

uint CCollisionActorManagerMP1::GetNumCollisionActors() const { return mDescriptions.size(); }

const SJointCollisionDescriptionMP1& CCollisionActorManagerMP1::GetCollisionDescFromIndex(uint index) const {
  return mDescriptions[index];
}

int CCollisionActorManagerMP1::GetCollisionDescIndexFromUniqueId(TUniqueId id) const {
  for (int i = 0; i < mDescriptions.size(); ++i) {
    if (mDescriptions[i].mActorId == id) {
      return i;
    }
  }
  return -1;
}

rstl::optional_object< CVector3f >
CCollisionActorManagerMP1::GetCollisionActorOffsetFromLocatorPosition(const CStateManager& mgr, CSegId id) const {
  for (int i = 0; i < mDescriptions.size(); ++i) {
    const SJointCollisionDescriptionMP1& desc = mDescriptions[i];
    if (desc.mPivotId != id) {
      continue;
    }
    const CActorMP1* const owner = TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mOwnerId));
    if (owner == nullptr) {
      continue;
    }
    const CCollisionActorMP1* const actor =
        TCastToConstPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).GetObjectById(desc.mActorId));
    if (actor == nullptr) {
      continue;
    }
    const CAnimDataMP1* const animData = owner->GetAnimationData();
    const CTransform4f worldXf = owner->GetTransform();
    const CTransform4f scaleXf = ModelScale(*owner);
    const CTransform4f locatorXf = GetWRLocatorTransform(*animData, desc.mPivotId, worldXf, scaleXf);
    return actor->GetTranslation() - locatorXf.GetTranslation();
  }
  return rstl::optional_object< CVector3f >();
}

void CCollisionActorManagerMP1::ProcessAIUpdateDisabled(CStateManager& mgr) {
  for (int i = 0; i < mDescriptions.size(); ++i) {
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(mDescriptions[i].mActorId))) {
      actor->Stop(mgr);
    }
  }
}

bool CCollisionActorManagerMP1::GetPhysicsActive() const { return mPhysicsActive; }

CMaterialFilterMP1 CCollisionActorManagerMP1::GetMaterialFilter(const CStateManager& mgr) const {
  if (!mDescriptions.empty()) {
    if (const CActorMP1* const actor =
            TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mDescriptions[0].mActorId))) {
      return actor->GetMaterialFilter();
    }
  }
  return CCollisionActorMP1::skDefaultMaterialFilter;
}

void CCollisionActorManagerMP1::SetMaterialFilter(CStateManager& mgr, const CMaterialFilterMP1& filter) {
  for (int i = 0; i < mDescriptions.size(); ++i) {
    if (CActorMP1* const actor =
            TCastToPtr< CActorMP1 >(GameLogicMP1(mgr).ObjectById(mDescriptions[i].mActorId))) {
      actor->SetMaterialFilter(mgr, filter);
    }
  }
}
