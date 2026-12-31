#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionUnobstructedPath.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureObstruction.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"
#include "rstl/optional_object.hpp"

// False when there is no mesh near enough. The name is a guess.
static inline bool PutOnMesh(const CPathFindSearch& search, CVector3f& point, uint flags, float maxDistance) {
  float height = 0.f;
  if (search.GetHeightOfPointAboveMesh(point, height, 0.f, flags, 0) == 0) {
    point = CVector3f(point.GetX(), point.GetY() - height, point.GetZ());
  } else if (CPFArea* area = search.Area()) {
    const CPFRegion* region = area->FindClosestRegionWR(
        point, flags, search.GetCreatureMask(), search.GetXC87(), maxDistance, search.GetObstructions(),
        search.GetObstructionEntities(), search.GetNearGroundCheckFilter(), CPFArea::kDR_Unknown1);
    if (!region) {
      return false;
    }
    point = area->GetTransform() * region->Data()->GetBestPoint();
  }
  return true;
}

CCreatureConditionUnobstructedPath::CCreatureConditionUnobstructedPath(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties)
, mRegionFlags(NPathFind::build_region_flags(GetData().mPathFindRegionFlags))
, mFactions(GetData().mFactionFlags.mFactions) {}

CCreatureConditionUnobstructedPath::~CCreatureConditionUnobstructedPath() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionUnobstructedPath, 0x28d5a413)
TYPEDEF_CLASS_BUILDS(CreatureConditionUnobstructedPath, CreatureCondition)

void CCreatureConditionUnobstructedPath::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionUnobstructedPath::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  const int towards = int(GetData().mCreatureCondition_Direction);
  if (GetData().mCheckCreatures) { // creatures in the way
    const CVector3f from = evaluator.GetTransform().GetTranslation();
    CVector3f movement;
    bool moves = false;
    if (towards == NCreatureCondition::kD_SelfDirection) {
      movement = evaluator.GetTransform().Rotate(GetData().mDirection.AsNormalizedOrZero()) * GetData().mDistance;
      moves = true;
    } else {
      const CVector3f offset = target->GetTransform().GetTranslation() - from;
      if (offset.IsNormalizable()) {
        const float length = offset.Magnitude();
        float distance = length - NActorTargeting::GetEntityRadius(mgr, *target->GetEntityGOC());
        if (distance > 0.f) {
          const CVector3f direction = offset * (1.f / length);
          if (!GetData().mUpToTarget) {
            distance = GetData().mDistance * GetData().mDistance; // squared, though it is used as the distance
          }
          movement = direction * distance;
          moves = true;
        }
      }
    }
    if (moves) {
      NCreatureObstruction::SObstructedPathQueryOptions options(from, from + movement, GetData().mRadius);
      options.mFactions = mFactions;
      options.mIgnored.push_back(evaluator.GetEntityGOC().GetUniqueId());
      if (GetData().mCreatureCondition_Direction != NCreatureCondition::kD_SelfDirection) {
        options.mIgnored.push_back(target->GetEntityGOC()->GetUniqueId());
      }
      if (NCreatureObstruction::IsPathObstructed(mgr, options)) {
        return false;
      }
    }
  }
  if (!GetData().mCheckMesh || !evaluator.HasPathFindSearch()) {
    return true;
  }
  const CPathFindSearch* search = evaluator.GetPathFindSearch(mgr);
  if (!search) {
    return false;
  }
  CVector3f goal = target->GetTransform().GetTranslation();
  if (GetData().mCreatureCondition_Direction != NCreatureCondition::kD_SelfDirection &&
      !PutOnMesh(*search, goal, mRegionFlags, GetData().mMaxDistanceFromMesh)) {
    return false;
  }
  CVector3f from;
  CVector3f movement;
  float distance;
  switch (int(GetData().mCreatureCondition_Direction)) {
  case NCreatureCondition::kD_SelfToTarget:
  case NCreatureCondition::kD_AimToTarget:
    from = evaluator.GetTransform().GetTranslation();
    if (!PutOnMesh(*search, from, mRegionFlags, GetData().mMaxDistanceFromMesh)) {
      return false;
    }
    movement = goal - from;
    distance = GetData().mUpToTarget ? movement.Magnitude() : GetData().mDistance;
    break;
  case NCreatureCondition::kD_TargetToSelf:
    from = goal;
    movement = evaluator.GetTransform().GetTranslation() - from;
    distance = GetData().mUpToTarget ? movement.Magnitude() : GetData().mDistance;
    break;
  case NCreatureCondition::kD_SelfDirection:
    from = evaluator.GetTransform().GetTranslation();
    if (!PutOnMesh(*search, from, mRegionFlags, GetData().mMaxDistanceFromMesh)) {
      return false;
    }
    movement =
        from + evaluator.GetTransform().Rotate(GetData().mDirection.AsNormalizedOrZero()) * GetData().mDistance - from;
    distance = GetData().mDistance;
    break;
  case NCreatureCondition::kD_TargetDirection:
    from = goal;
    movement =
        from + target->GetTransform().Rotate(GetData().mDirection.AsNormalizedOrZero()) * GetData().mDistance - from;
    distance = GetData().mDistance;
    break;
  default:
    return false;
  }
  if (__builtin_fabsf(distance) < 0.00001f) {
    return true;
  }
  const CUnitVector3f direction(movement);
  const CPathFindSearch::SRayCastResult hit = search->NavMeshRayCast(
      from, direction, distance, GetData().mMaxDistanceFromMesh, GetData().x90_, search->GetHeight(), mRegionFlags,
      search->GetObstructions(), search->GetObstructionEntities(), search->GetNearGroundCheckFilter(), -1);
  if (!hit.mHit) {
    return true;
  }
  const float reached =
      direction.GetX() * (hit.mPoint.GetX() - from.GetX()) + direction.GetZ() * (hit.mPoint.GetZ() - from.GetZ());
  return __builtin_fabsf(reached - distance) <= GetData().mTolerance;
}
