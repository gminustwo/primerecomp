#include "MetroidPrime/Components/CCollisionProbeGOC.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CPhaseRelayGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionProbe.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skHit = {0x4d2376c8};
static const NScriptMsg::EScriptEvent skMissed = {0xa1b2bc34};
static const NScriptMsg::EScriptEvent skNothingToCheck = {0xe997281b};
static const NScriptMsg::EScriptEvent skHitStarted = {0x4c660d22};
static const NScriptMsg::EScriptEvent skHitEnded = {0x8d942347};
static const NScriptMsg::EScriptLink skTargetLink = {0xcfd28b86};
static const NScriptMsg::EScriptLink skIgnoredLink = {0x8217f976};
static const NScriptMsg::EScriptLink skDrivenLink = {0x53db6563};
static const NScriptMsg::EScriptLink skPhaseRelayLink = {0x2c77f996};
static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);

// The physics object of what is behind a link, if there is one.
static inline const CPhysicsObject* PhysicsObjectOf(const CEntityGOC& entity, const CStateManager& mgr) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(
      entity.GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPhysicsInterface));
  if (component == nullptr || component->GetInterfaceType() != skPhysicsInterface) {
    return nullptr;
  }
  return static_cast< const IPhysicsGOC* >(component)->GetPhysicsObject(mgr);
}

COMPONENT_CASTS_SOURCE(CCollisionProbeGOC, 0xa3b90913)

COMPONENT_TYPE_SOURCE(CCollisionProbeGOC, 0xa3b90913)

COMPONENT_INTERFACE_SOURCE(CCollisionProbeGOC, 0xa3b90913)

void CCollisionProbeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1d8fc8a5:
    OnAction_CheckCollision(mgr, msg);
    break;
  case 0x2e588791:
    OnAction_StartContinualCollsionProbe(mgr, msg);
    break;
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
  case 0x93121450:
    OnAction_StopContinualCollisionProbe(mgr, msg);
    break;
  }
}

void CCollisionProbeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

CCollisionProbeGOC::CCollisionProbeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CCollisionProbeGOC::Think)
, mPhaseRelayId(kInvalidUniqueId)
, mTimeToCheck(0.f)
, mHasTargets(false)
, mHasIgnored(false)
, mContinual(false)
, mWasHit(false) {}

CCollisionProbeGOC::~CCollisionProbeGOC() {}

void CCollisionProbeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  LoadFilter();
  for (const SScriptLink& link : GetInstanceData().mLinks) {
    if (link.mLink == skTargetLink) {
      mHasTargets = true;
    } else if (link.mLink == skIgnoredLink) {
      mHasIgnored = true;
    }
    if (mHasTargets && mHasIgnored) {
      break;
    }
  }
}

void CCollisionProbeGOC::LoadFilter() {
  const rstl::rc_ptr< STypedefInterfaceProperties >& filter = Properties< SLdrCollisionProbe >().x18_;
  if (filter.get() == nullptr) {
    mFilter = rstl::rc_ptr< ICollisionFilter >(NEW CPassAllCollisionFilter());
  } else {
    const rstl::auto_ptr< ICollisionFilterType > type =
        ICollisionFilterType::BuildFromScriptData(InterfaceOf< SLdrICollisionFilterType >(filter));
    mFilter = type->BuildFilter();
  }
}

void CCollisionProbeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mPhaseRelayId = FindLinkedComponent(mgr.GetObjectManager(), skPhaseRelayLink, EComponentInterfaceType(0x25d40ac3));
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_CollisionProbes)
        ->UpdateObjectInList(mgr.ObjectManager(), *this, NGameObjectList::EUpdate(1));
  }
}

void CCollisionProbeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  IGameObjectSmallList* const probes =
      EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_CollisionProbes);
  if (active) {
    probes->UpdateObjectInList(mgr.ObjectManager(), *this, NGameObjectList::EUpdate(1));
    mThinkSlot.SetActive(mContinual);
  } else {
    probes->RemoveObject(*this);
    mThinkSlot.SetActive(false);
  }
}

void CCollisionProbeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_CollisionProbes)->RemoveObject(*this);
  mThinkSlot.Disconnect();
}

void CCollisionProbeGOC::OnAction_CheckCollision(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CheckCollision(mgr);
  }
}

void CCollisionProbeGOC::OnAction_StartContinualCollsionProbe(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mThinkSlot.SetActive(true);
    mTimeToCheck = 0.f;
    mContinual = true;
    mWasHit = false;
    if (CPhaseRelayGOC* const relay = CPhaseRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPhaseRelayId))) {
      relay->SetExternallyDriven(mgr, IPhaseResponderGOC::EExternallyDriven(1), CDataEnumValue::Invalid(), -1,
                                 IPhaseResponderGOC::TTags());
    }
  }
}

void CCollisionProbeGOC::OnAction_StopContinualCollisionProbe(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mThinkSlot.SetActive(false);
    mContinual = false;
    if (CPhaseRelayGOC* const relay = CPhaseRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPhaseRelayId))) {
      relay->SetExternallyDriven(mgr, IPhaseResponderGOC::EExternallyDriven(0), CDataEnumValue::Invalid(), -1,
                                 IPhaseResponderGOC::TTags());
    }
  }
}

void CCollisionProbeGOC::Think(CStateManager& mgr, float dt) {
  mTimeToCheck -= dt;
  if (mTimeToCheck <= 0.f) {
    mTimeToCheck = Properties< SLdrCollisionProbe >().mPeriod;
    CheckCollision(mgr);
  }
}

// Where it looks without targets.
inline CVector3f CCollisionProbeGOC::GetDirection() const {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  CVector3f direction = Properties< SLdrCollisionProbe >().mDirection;
  direction = xf.Rotate(direction);
  if (!(__builtin_fabsf(direction.MagSquared() - 1.f) < 1e-5f)) {
    if (direction.IsNormalizable()) {
      direction.Normalize();
    } else {
      direction = xf.GetColumn(2);
    }
  }
  return direction;
}

// Whether a target is near enough and within the angles.
inline bool CCollisionProbeGOC::IsInView(const CVector3f& eye, const CVector3f& target) const {
  const SLdrCollisionProbe& properties = Properties< SLdrCollisionProbe >();
  if (properties.mCheckTargetDistance) {
    const float distance = (eye - target).MagSquared();
    if (distance > properties.mMaxTargetDistance * properties.mMaxTargetDistance ||
        distance < properties.mMinTargetDistance * properties.mMinTargetDistance) {
      return false;
    }
  }
  if (close_enough(eye, target, 0.0001f)) {
    return false;
  }
  if (properties.mCheckYaw) {
    const CTransform4f& xf = EntityGOC()->Placement().mTransform;
    CVector3f local = xf.TransposeRotate(target - xf.GetTranslation());
    local.SetY(0.f);
    if (!CVector3f::IsAngleBetweenLessThan(CVector3f::skForwardVector, local,
                                           CRelAngle::FromRadians(properties.mMaxYaw * 0.017453292f))) {
      return false;
    }
  }
  if (properties.mCheckPitch) {
    const CTransform4f& xf = EntityGOC()->Placement().mTransform;
    CVector3f local = xf.TransposeRotate(target - xf.GetTranslation());
    local.SetX(0.f);
    if (!CVector3f::IsAngleBetweenLessThan(CVector3f::skForwardVector, local,
                                           CRelAngle::FromRadians(properties.mMaxPitch * 0.017453292f))) {
      return false;
    }
  }
  return true;
}

// Calls visit with what to ignore, the start, the direction and the length for each target in view.
template < typename F >
inline bool CCollisionProbeGOC::VisitTargets(const CStateManager& mgr, const rstl::vector< TUniqueId >& targets,
                                             F visit) const {
  const SLdrCollisionProbe& properties = Properties< SLdrCollisionProbe >();
  const CVector3f eye = EntityGOC()->Placement().mTransform.GetTranslation();
  bool any = false;
  for (const TUniqueId& id : targets) {
    const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
    if (entity == nullptr || !entity->IsReallyActive()) {
      continue;
    }
    const CPhysicsObject* const object = PhysicsObjectOf(*entity, mgr);
    const TPhysicsObjectId ignored = object != nullptr ? object->GetId() : kInvalidPhysicsObjectId;
    const CVector3f target = entity->Placement().mTranslation;
    if (!IsInView(eye, target)) {
      continue;
    }
    CVector3f direction = target - eye;
    const float length = direction.NormalizeWithMagnitude() + properties.mTargetExtraLength;
    if (length > properties.mStartOffset) {
      visit(ignored, eye + properties.mStartOffset * direction, direction, length - properties.mStartOffset);
      any = true;
    }
  }
  return any;
}

void CCollisionProbeGOC::CheckCollision(CStateManager& mgr) {
  const SLdrCollisionProbe& properties = Properties< SLdrCollisionProbe >();
  if (!mHasTargets) {
    const CVector3f direction = GetDirection();
    TPhysicsObjectId ignored = kInvalidPhysicsObjectId;
    if (mHasIgnored) {
      rstl::vector< TUniqueId > ids;
      FindLinkedObjects(mgr.GetObjectManager(), skIgnoredLink, ids);
      for (const TUniqueId& id : ids) {
        const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
        if (entity != nullptr && entity->IsReallyActive()) {
          if (const CPhysicsObject* const object = PhysicsObjectOf(*entity, mgr)) {
            ignored = object->GetId();
            break;
          }
        }
      }
    }
    DoCollisionCheck(mgr, ignored,
                     EntityGOC()->Placement().mTransform.GetTranslation() + properties.mStartOffset * direction,
                     direction, properties.mLength);
  } else {
    rstl::vector< TUniqueId > targets;
    FindLinkedObjects(mgr.GetObjectManager(), skTargetLink, targets);
    if (!VisitTargets(mgr, targets,
                      [this, &mgr](TPhysicsObjectId ignored, const CVector3f& start, const CVector3f& direction,
                                   float length) { DoCollisionCheck(mgr, ignored, start, direction, length); })) {
      NotifyCollisionFail(mgr);
    }
  }
}

CAABox CCollisionProbeGOC::CalculateCollisionBounds(const CStateManager& mgr) const {
  CAABox box = CAABox::skInvertedBox;
  if (mHasTargets) {
    rstl::vector< TUniqueId > targets;
    FindLinkedObjects(mgr.GetObjectManager(), skTargetLink, targets);
    VisitTargets(mgr, targets, [&box](TPhysicsObjectId, const CVector3f& start, const CVector3f& direction, float length) {
      box.AccumulateBounds(start);
      box.AccumulateBounds(start + length * direction);
    });
  } else {
    const SLdrCollisionProbe& properties = Properties< SLdrCollisionProbe >();
    const CVector3f direction = GetDirection();
    if (mHasIgnored) { // the game looks for it here too, for nothing
      rstl::vector< TUniqueId > ids;
      FindLinkedObjects(mgr.GetObjectManager(), skIgnoredLink, ids);
      for (const TUniqueId& id : ids) {
        const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
        if (entity != nullptr && entity->IsReallyActive() && PhysicsObjectOf(*entity, mgr) != nullptr) {
          break;
        }
      }
    }
    const CVector3f start = EntityGOC()->Placement().mTransform.GetTranslation() + properties.mStartOffset * direction;
    box.AccumulateBounds(start);
    box.AccumulateBounds(start + properties.mLength * direction);
  }
  return box;
}

inline bool CCollisionProbeGOC::IsWantedMaterial(const CCollisionMaterial& material) const {
  const SLdrCollisionProbe& properties = Properties< SLdrCollisionProbe >();
  const int wanted = int(properties.mMaterialTypeEnum);
  return (int(material.GetMaterialType()) == wanted && !properties.mExcludeMaterial) ||
         (int(material.GetMaterialType()) != wanted && properties.mExcludeMaterial);
}

void CCollisionProbeGOC::DoCollisionCheck(CStateManager& mgr, TPhysicsObjectId ignored, const CVector3f& start,
                                          const CVector3f& direction, float length) {
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  const SLdrCollisionProbe& properties = Properties< SLdrCollisionProbe >();
  const CUnitVector3f unitDirection(direction.GetX(), direction.GetY(), direction.GetZ());
  if (!(__builtin_fabsf(properties.mRadius) < 1e-5f)) {
    CCollisionInfoList list;
    float distance = length;
    const NCollisionRayCast::ERayResult hit = NPhysicsCollision::GetSweptCollision(
        world, CSphere(start, properties.mRadius), *mFilter, unitDirection, distance, list);
    const CCollisionImpact* impact = nullptr;
    if (hit != NCollisionRayCast::kRR_Miss) {
      if (int(properties.mMaterialTypeEnum) == 0) {
        if (list.GetPointCount() > 0) {
          impact = &list.GetImpact(0);
        }
      } else {
        for (int i = 0; i < list.GetImpacts().size(); ++i) {
          if (IsWantedMaterial(list.GetImpact(i).GetOtherContact(kInvalidPhysicsObjectId).GetMaterial())) {
            impact = &list.GetImpact(i);
            break;
          }
        }
      }
    }
    if (impact != nullptr) {
      const CUnitVector3f normal = impact->GetOtherContact(kInvalidPhysicsObjectId).GetNormal();
      const CVector3f point = impact->GetContact(kInvalidPhysicsObjectId).GetCollisionPoint(list);
      const CTransform4f xf = BuildTransform(point + properties.mHitOffset * normal, normal);
      NotifyCollisionHit(mgr, xf, distance / (__builtin_fabsf(length) + __builtin_fabsf(properties.mRadius)));
    } else {
      NotifyCollisionMiss(mgr, CTransform4f::Translate(start + (properties.mRadius + length) * direction));
    }
  } else {
    NPhysicsCollision::SRayResult result;
    const CFixedLengthRay ray(start, unitDirection, length);
    const NCollisionRayCast::ERayResult hit = NPhysicsCollision::RayIntersection(world, ray, *mFilter, ignored, result);
    const bool wanted = int(properties.mMaterialTypeEnum) == 0 || IsWantedMaterial(result.mMaterial);
    if (hit != NCollisionRayCast::kRR_Miss && wanted) {
      const CTransform4f xf = BuildTransform(ray.GetStart() + result.mDistance * ray.GetDirection() +
                                                 properties.mHitOffset * result.mNormal,
                                             AsUnitVector(result.mNormal));
      NotifyCollisionHit(mgr, xf, __builtin_fabsf(length) < 1e-5f ? 0.f : result.mDistance / length);
    } else {
      NotifyCollisionMiss(mgr, CTransform4f::Translate(ray.GetEnd()));
    }
  }
}

CTransform4f CCollisionProbeGOC::BuildTransform(const CVector3f& position, const CUnitVector3f& direction) const {
  const int orientation = int(Properties< SLdrCollisionProbe >().mCollisionProbeOrientation);
  if (orientation == 0) {
    return CTransform4f::Translate(position);
  }
  const CVector3f worldUp(0.f, 1.f, 0.f);
  const CVector3f worldRight(1.f, 0.f, 0.f);
  const CVector3f forward = direction;
  CVector3f right = CVector3f::Cross(worldUp, forward);
  if (close_enough(direction, worldUp, 0.0001f) || !right.IsNormalizable()) {
    right = worldRight;
  } else {
    right.Normalize();
  }
  CVector3f up = CVector3f::Cross(forward, right);
  if (up.IsNormalizable()) {
    up.Normalize();
  }
  switch (orientation) {
  case 1:
    return CTransform4f::FromColumns(right, forward, -up, position);
  case 2:
    return CTransform4f::FromColumns(right, -forward, up, position);
  case 3:
    return CTransform4f::FromColumns(right, up, forward, position);
  case 4:
    return CTransform4f::FromColumns(-right, up, -forward, position);
  case 5:
    return CTransform4f::FromColumns(forward, up, -right, position);
  case 6:
    return CTransform4f::FromColumns(-forward, up, right, position);
  default:
    return CTransform4f::Translate(position);
  }
}

void CCollisionProbeGOC::NotifyCollisionFail(CStateManager& mgr) {
  if (mContinual) {
    const SLdrCollisionProbe& properties = Properties< SLdrCollisionProbe >();
    const CVector3f direction = EntityGOC()->Placement().mTransform.Rotate(properties.mDirection).AsNormalizedOrZero();
    NotifyCollisionMiss(
        mgr, CTransform4f::Translate(EntityGOC()->Placement().mTranslation +
                                     direction * (properties.mStartOffset + properties.mLength + properties.mRadius)));
  } else {
    QueueScriptMsgs(skNothingToCheck, mgr);
  }
}

void CCollisionProbeGOC::NotifyCollisionHit(CStateManager& mgr, const CTransform4f& xf, float phase) {
  const NScriptMsg::SOriginator originator(EntityGOC()->GetUniqueId(), xf);
  if (!mContinual) {
    QueueScriptMsgs(skHit, mgr, originator);
  } else {
    if (!mWasHit) {
      mWasHit = true;
      QueueScriptMsgs(skHitStarted, mgr, originator);
    }
    SetPhaseAndDrivenTransforms(mgr, phase, xf, originator);
  }
}

void CCollisionProbeGOC::NotifyCollisionMiss(CStateManager& mgr, const CTransform4f& xf) {
  const NScriptMsg::SOriginator originator(EntityGOC()->GetUniqueId(), xf);
  if (!mContinual) {
    QueueScriptMsgs(skMissed, mgr, originator);
  } else {
    if (mWasHit) {
      mWasHit = false;
      QueueScriptMsgs(skHitEnded, mgr, originator);
    }
    SetPhaseAndDrivenTransforms(mgr, 1.f, xf, originator);
  }
}

void CCollisionProbeGOC::SetPhaseAndDrivenTransforms(CStateManager& mgr, float phase, const CTransform4f& xf,
                                                     const NScriptMsg::SOriginator& originator) {
  if (CPhaseRelayGOC* const relay = CPhaseRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPhaseRelayId))) {
    relay->SetPhase(mgr, phase, originator, CDataEnumValue::Invalid(), -1, IPhaseResponderGOC::TTags());
  }
  const NGOCUtils::CIsActiveGOCPredicate isActive;
  for (const TUniqueId& id : LinkedObjectRange(mgr.GetObjectManager(), skDrivenLink, &isActive)) {
    if (CEntityGOC* const entity = NGOCUtils::RepresentativeEntity(id, mgr)) {
      entity->SetTransform(xf);
    }
  }
}

COMPONENT_CONSTRUCT(CCollisionProbeGOC)
COMPONENT_SIZE(CCollisionProbeGOC)
