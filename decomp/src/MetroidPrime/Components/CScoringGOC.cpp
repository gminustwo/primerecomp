#include "MetroidPrime/Components/CScoringGOC.hpp"

#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CScorableTargetGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScorableTarget.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScoring.hpp"

COMPONENT_CASTS_SOURCE(CScoringGOC, 0x7d3512d7)

COMPONENT_TYPE_SOURCE(CScoringGOC, 0x7d3512d7)

COMPONENT_INTERFACE_SOURCE(CScoringGOC, 0x7d3512d7)

static const float skNoScore = 3.4028235e38f; // the name is a guess

// The part of v along the axis, and what is left without it.
static inline CVector3f ProjectOnto(const CVector3f& v, const CVector3f& axis) {
  const float magSquared = axis.MagSquared();
  return magSquared == 0.f ? CVector3f::skZeroVector : axis * (CVector3f::Dot(v, axis) / magSquared);
}

static inline CVector3f Flatten(const CVector3f& v, const CVector3f& unitNormal) {
  return v - unitNormal * CVector3f::Dot(v, unitNormal);
}

static inline bool IsLimit(float degrees) { return degrees > 0.f && degrees < 180.f; }

static inline bool IsWithin(const CVector3f& a, const CVector3f& b, float degrees) {
  return CVector3f::IsAngleBetweenLessThanUsingCos(a, b, CMath::FastCosR(degrees * 0.017453292f));
}

CScoringGOC::CScoringData::CScoringData(const CDataEnumValue& type, const CDataEnumBitField& factions,
                                        TUniqueId component, TUniqueId entity, const CVector3f& position, float score,
                                        float radius)
: mType(type)
, mFactions(factions)
, mComponentId(component)
, mEntityId(entity)
, mPosition(position)
, mScore(score)
, mRadius(radius) {}

CScoringGOC::CScoringGOC(SGOComponentInfo& info) : CGameObjectComponent(info), mJointIndex(-1) {
  const SLdrScoring& properties = Properties< SLdrScoring >();
  mLineOfSightFilter = NCollisionFilterUtils::build_collision_filter(properties.x70_, properties.x86_);
}

CScoringGOC::~CScoringGOC() {}

void CScoringGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  InitializeShapesList();
  InitializeScoringJointIndex(mgr);
}

void CScoringGOC::InitializeShapesList() {
  NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrScoring >().x8_, *EntityGOC(),
                                           EntityGOC()->Placement().mScale, mShapes);
}

void CScoringGOC::InitializeScoringJointIndex(CStateManager& mgr) {
  mJointIndex = -1;
  const rstl::string& joint = Properties< SLdrScoring >().x30_;
  if (!joint.empty()) {
    const CChar* const character = NEntityUtils::CharacterFromEntity(mgr, *EntityGOC());
    if (character != nullptr) {
      mJointIndex = character->GetNodeId(joint, static_cast< NAnim::EAttrSpace >(3));
    }
  }
}

void CScoringGOC::ConnectTargetableRadiusMaxBonus(const TRadiusBonus& functor) {
  MakeRoomForOne(mRadiusBonuses);
  mRadiusBonuses.push_back(functor);
}

float CScoringGOC::GetTargetableRadiusMaxContextBonus(const CStateManager& mgr, const CDataEnumValue& type) const {
  float bonus = 0.f;
  for (const TRadiusBonus& functor : mRadiusBonuses) {
    bonus += functor(mgr, type);
  }
  return bonus;
}

CTransform4f CScoringGOC::GetBaseScoringTransform(const CStateManager& mgr) const {
  CTransform4f xf = EntityGOC()->Placement().mTransform;
  if (mJointIndex != -1) {
    const CChar* const character = NEntityUtils::GetCharacterFromEntity(mgr, *EntityGOC());
    if (character != nullptr) {
      xf = character->GetTransform(mJointIndex);
    }
  }
  return xf;
}

CTransform4f CScoringGOC::GetScoringTransform(const CStateManager& mgr) const {
  return mTransformOverride.valid() ? *mTransformOverride : GetBaseScoringTransform(mgr);
}

bool CScoringGOC::IsTargetPositionVisible(const CStateManager& mgr, const CScorableTargetGOC& target, CVector3f from,
                                          CVector3f to, TPhysicsObjectId ignored) const {
  if (target.GetCheckLineOfSight(mgr) && mLineOfSightFilter.get() != nullptr) {
    const CFixedLengthRay ray(from, to);
    NPhysicsTypes::CPhysicsNearList nearList;
    NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), ray, ignored, nearList);
    for (TPhysicsObjectId* it = nearList.begin(); it != nearList.end();) {
      const CEntityGOC* const entity = NGOCUtils::GetEntityGOCByPhysicsId(*it, mgr);
      if (entity != nullptr && target.GetIgnoringEntityForLineOfSight(mgr, entity->GetUniqueId())) {
        it = nearList.erase(it, it + 1);
      } else {
        ++it;
      }
    }
    if (nearList.size() != 0 &&
        NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), nearList, ray, *mLineOfSightFilter) !=
            NCollisionRayCast::kRR_Miss) {
      return false;
    }
  }
  return true;
}

bool CScoringGOC::IsScorableShapeValid(const CStateManager& mgr, const CScorableTargetGOC* target,
                                       const CTransform4f& xf, const CTransform4f& targetXf,
                                       const CVector3f& position) const {
  const CVector3f forward = xf.GetColumn(2);
  const CVector3f origin = xf.GetTranslation();
  const CVector3f delta = position - origin;
  const float distanceSquared = delta.MagSquared();
  const float radiusMin = target->GetTargetableRadiusMin(mgr);
  if (distanceSquared < radiusMin * radiusMin) {
    return false;
  }
  const float ownRadiusMax = target->GetTargetableRadiusMax(mgr);
  const float radiusMax = ownRadiusMax + GetTargetableRadiusMaxContextBonus(mgr, target->GetScorableType(mgr));
  if (distanceSquared > radiusMax * radiusMax) {
    return false;
  }

  // Seen from here.
  const float viewerLateral = target->GetViewerMaxLateralAngle(mgr);
  if (IsLimit(viewerLateral) && !IsWithin(forward, Flatten(delta, xf.GetColumn(1)), viewerLateral)) {
    return false;
  }
  const float viewerVertical = target->GetViewerMaxVerticalAngle(mgr);
  if (IsLimit(viewerVertical) && !IsWithin(forward, Flatten(delta, -xf.GetColumn(0)), viewerVertical)) {
    return false;
  }

  // Seen from the target.
  const float targetLateral = target->GetTargetMaxLateralAngle(mgr);
  if (IsLimit(targetLateral)) {
    const CTransform4f unscaled = targetXf.AsOrthonormalized();
    if (!IsWithin(unscaled.GetColumn(2), Flatten(origin - unscaled.GetTranslation(), unscaled.GetColumn(1)),
                  targetLateral)) {
      return false;
    }
  }
  const float targetVertical = target->GetTargetMaxVerticalAngle(mgr);
  if (IsLimit(targetVertical)) {
    const CTransform4f unscaled = targetXf.AsOrthonormalized();
    const CVector3f toViewer = origin - unscaled.GetTranslation();
    if (!IsWithin(toViewer, Flatten(toViewer, unscaled.GetColumn(1)), targetVertical)) {
      return false;
    }
  }
  return true;
}

void CScoringGOC::GatherTargetsInBounds(CStateManager& mgr,
                                        rstl::growable_reserved_vector< TUniqueId, 128 >& out) const {
  const CComponentSpatialLookupManager& lookup = *mgr.GameData()->GetComponentSpatialLookupManager();
  if (Properties< SLdrScoring >().xd0_) {
    const CFrustumPlanes frustum = BuildScoringFrustum(GetScoringTransform(mgr));
    lookup.GetComponentsInAABox(mgr, skScorableTargetLookup, CGraphicsMath::BuildBoundsFromFrustum(frustum), out);
    for (auto it = out.begin(); it != out.end();) {
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(*it);
      if (component != nullptr && component->EntityGOC() != nullptr &&
          frustum.PointInFrustumPlanes(
              NEntityUtils::CalculateAimTargetPosition(mgr, *component->EntityGOC(), -1, 0.f))) {
        ++it;
      } else if (it != out.end()) {
        // The last one takes its place.
        *it = out.back();
        out.pop_back();
      }
    }
  } else if (!mShapes.empty()) {
    lookup.GetComponentsInBounds(mgr, skScorableTargetLookup, mShapes, GetScoringTransform(mgr),
                                 EntityGOC()->Placement().mScale, out);
  }
}

CFrustumPlanes CScoringGOC::BuildScoringFrustum(const CTransform4f& xf) const {
  const SLdrScoring& properties = Properties< SLdrScoring >();
  CFrustumPlanes::TCorners corners;
  const float nearLeft = properties.xb0_ * -0.5f;
  const float nearRight = properties.xb0_ * 0.5f;
  const float nearTop = properties.xb4_ * 0.5f;
  const float nearBottom = properties.xb4_ * -0.5f;
  corners.push_back(CVector3f(nearLeft, nearTop, properties.xac_));
  corners.push_back(CVector3f(nearLeft, nearBottom, properties.xac_));
  corners.push_back(CVector3f(nearRight, nearBottom, properties.xac_));
  corners.push_back(CVector3f(nearRight, nearTop, properties.xac_));
  const float farLeft = properties.xbc_ * -0.5f;
  const float farRight = properties.xbc_ * 0.5f;
  const float farTop = properties.xc0_ * 0.5f;
  const float farBottom = properties.xc0_ * -0.5f;
  corners.push_back(CVector3f(farLeft, farTop, properties.xb8_));
  corners.push_back(CVector3f(farLeft, farBottom, properties.xb8_));
  corners.push_back(CVector3f(farRight, farBottom, properties.xb8_));
  corners.push_back(CVector3f(farRight, farTop, properties.xb8_));
  for (int i = 0; i < corners.size(); ++i) {
    corners[i] = xf * corners[i];
  }
  return CFrustumPlanes::BuildFromWorldCorners(corners, CFrustumPlanes::TPlaneMask(uchar(0xff)));
}

float CScoringGOC::GetMotionPredictionTime() const {
  return mMotionPredictionTimeOverride.valid() ? *mMotionPredictionTimeOverride : AsReal(Properties< SLdrScoring >().xcc_);
}

void CScoringGOC::Score(CStateManager& mgr, const CDataEnumBitField& types, TScores& valid, TScores& others,
                        TScores& all) const {
  if (mShapes.empty() && !Properties< SLdrScoring >().xd0_) {
    return;
  }
  if (mJointIndex != -1) {
    CChar* const character = NEntityUtils::CharacterFromEntity(mgr, *EntityGOC());
    if (character != nullptr) {
      character->BuildPose();
    }
  }
  const CTransform4f xf = GetScoringTransform(mgr);
  const CVector3f origin = xf.GetTranslation();
  const CVector3f forward = xf.GetColumn(2);
  rstl::growable_reserved_vector< TUniqueId, 128 > ids;
  GatherTargetsInBounds(mgr, ids);
  TPhysicsObjectId self = kInvalidPhysicsObjectId;
  const CPhysicsObject* const physicsObject = NEntityUtils::GetPhysicsObject(mgr, *EntityGOC());
  if (physicsObject != nullptr) {
    self = physicsObject->GetId();
  }
  valid.clear();
  others.clear();
  all.clear();
  valid.reserve(ulong(long(ids.size())));
  others.reserve(ulong(long(ids.size())));
  all.reserve(ulong(long(ids.size())));

  for (const TUniqueId& id : ids) {
    const CScorableTargetGOC* const target =
        CScorableTargetGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
    if (target == nullptr) {
      continue;
    }
    const CDataEnumValue& type = target->GetScorableType(mgr);
    const CDataEnumBitField& factions = NFaction::GetFactions(mgr.GetObjectManager(), *target->EntityGOC());
    const float radius = NActorTargeting::GetEntityRadius(mgr, *target->EntityGOC());
    all.emplace_back(type, factions, target->GetUniqueId(), target->GetEntityUniqueId(),
                     target->EntityGOC()->Placement().mTranslation, skNoScore, radius);
    if (!types.IsBitSet(type)) {
      continue;
    }

    // Where the shapes will be in a moment.
    const CEntityGOC* const entity = target->EntityGOC();
    const CVector3f predicted = target->GetScorablePositionWithMotionPrediction(mgr, GetMotionPredictionTime());
    const CEntityGOC::SPlacement& placement = entity->Placement();
    const CTransform4f& entityXf = placement.mTransform;
    const CTransform4f targetXf = CTransform4f::FromColumns(
        entityXf.GetColumn(0) * placement.mScale.GetX(), entityXf.GetColumn(1) * placement.mScale.GetY(),
        entityXf.GetColumn(2) * placement.mScale.GetZ(),
        entityXf.GetTranslation() + (predicted - placement.mTranslation));
    const NTouchableUtils::SShapeTransformData shapeXf(targetXf);
    CVector3f best = CVector3f::skZeroVector;
    float bestValid = skNoScore;
    float bestOther = skNoScore;
    const rstl::ncrc_ptr< TPrimitiveShapeList > shapes = target->GetShapes();
    if (shapes.get() == nullptr || shapes->empty()) {
      continue;
    }
    for (const rstl::ncrc_ptr< IPrimitiveShapeData >& shape : *shapes) {
      if (shape.get() == nullptr) {
        continue;
      }
      const CVector3f closest = NTouchableUtils::ClampPointToShape(origin, shape.get(), shapeXf);
      const bool isValid = IsScorableShapeValid(mgr, target, xf, targetXf, closest);
      if (!isValid && !static_cast< const SLdrScorableTarget& >(target->GetProperties()).x35_) {
        continue;
      }
      if (!IsTargetPositionVisible(mgr, *target, origin, closest, self)) {
        continue;
      }
      // The angle is to the shape's point closest to the line of sight at the distance of its center.
      const CVector3f center = NTouchableUtils::GetShapeCenter(*shape, shapeXf);
      const CVector3f onLine = origin + ProjectOnto(center - origin, forward);
      const CVector3f aimAt = NTouchableUtils::PointInside(onLine, shape.get(), shapeXf)
                                  ? onLine
                                  : NTouchableUtils::ClampPointToShape(onLine, shape.get(), shapeXf);
      const float angle = CVector3f::GetAngleDiff(forward, aimAt - origin);
      const SLdrScoring& properties = Properties< SLdrScoring >();
      const float distance = FastSqrtF((closest - origin).MagSquared());
      const float base = angle * properties.xc4_ + properties.xc8_ * distance;
      float score = target->GetScoreMultiplier() * base;
      for (const SLdrScorableTypeScoreBonus& bonus : Properties< SLdrScoring >().x48_) {
        if (bonus.x0_ == type) {
          score *= bonus.x4_;
          break;
        }
      }
      score -= target->GetScoreBonus();
      if (!isValid) {
        if (bestValid == skNoScore && score < bestOther) {
          best = closest;
          bestOther = score;
        }
      } else if (score < bestValid) {
        best = closest;
        bestValid = score;
      }
    }
    if (bestValid != skNoScore) {
      valid.emplace_back(type, factions, target->GetUniqueId(), target->GetEntityUniqueId(), best, bestValid, radius);
    } else if (bestOther != skNoScore) {
      others.emplace_back(type, factions, target->GetUniqueId(), target->GetEntityUniqueId(), best, bestOther, radius);
    }
  }
}

void CScoringGOC::Score(CStateManager& mgr, const rstl::vector< CDataEnumValue >& types, TScores& valid,
                        TScores& others, TScores& all) const {
  const CDataEnumBitField bits(types, Properties< SLdrScoring >().x9c_);
  Score(mgr, bits, valid, others, all);
}

void CScoringGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  }
}

void CScoringGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CScoringGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CScoringGOC)
COMPONENT_SIZE(CScoringGOC)
