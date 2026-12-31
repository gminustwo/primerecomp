#include "MetroidPrime/Cameras/NCameraBehaviorUtils.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Cameras/SCameraState.hpp"
#include "MetroidPrime/Components/CScorableTargetGOC.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"

namespace NCameraBehaviorUtils {

typedef rstl::vector< CVector4f > TTargets;

static inline CVector3f GetTargetPosition(const CVector4f& target) {
  return CVector3f(target.GetX(), target.GetY(), target.GetZ());
}

static inline void AddPriority(CVector4f& target, float priority) {
  target.SetW(target.GetW() + priority);
}

float get_priority_from_projected_magnitude(const CVector4f& target, const CVector3f& position,
                                            const CVector3f& axis, float size) {
  const float along = CVector3f::Dot(GetTargetPosition(target) - position, axis);
  return CMath::Clamp(-1.f, along / CMath::FastMax(size, 1.f), 1.f);
}

void compute_priority_closest_to_camera(TTargets& targets, const SCameraState& state,
                                        const CVector3f& cameraPosition,
                                        const CVector3f& position) {
  if (targets.empty()) {
    return;
  }
  const CVector3f forward = state.mTransform.GetColumn(2);
  const float distance = CVector3f::Dot(forward, cameraPosition - position);
  for (TTargets::iterator it = targets.begin(); it != targets.end(); ++it) {
    AddPriority(*it, get_priority_from_projected_magnitude(*it, position, -forward, distance));
  }
}

void compute_priority_closest_to_edges(const CStateManager& mgr, TTargets& targets,
                                       const SCameraState& state, const CVector3f& cameraPosition,
                                       const CVector3f& position) {
  const float distance =
      CVector3f::Dot(position - cameraPosition, state.mTransform.GetColumn(2));
  const float size =
      NCameraData::get_horizontalscreensize_at_distance(mgr, state.mVerticalFov, distance) * 0.5f;
  for (TTargets::iterator it = targets.begin(); it != targets.end(); ++it) {
    AddPriority(*it, __builtin_fabsf(get_priority_from_projected_magnitude(
                         *it, position, -state.mTransform.GetColumn(0), size)));
  }
}

void sort_target_priorites(TTargets& targets) {
  if (targets.size() > 1) {
    rstl::sort(targets.begin(), targets.end(), SSortLargeToSmallW());
  }
}

CVector3f get_target_position_from_priorities(TTargets& targets, CVector3f position, int count) {
  const int used = targets.size() > count ? count : targets.size();
  if (used < 1) {
    return position;
  }
  CVector3f sum = CVector3f::skZeroVector;
  for (int i = 0; i < used; ++i) {
    sum = sum + GetTargetPosition(targets[i]);
  }
  return sum * (1.f / float(used));
}

CVector2f remap_circular_stick_range_to_square(const CVector2f& stick) {
  if (!stick.IsNormalizable()) {
    return stick;
  }
  const CVector2f direction = stick.AsNormalized();
  const float x = __builtin_fabsf(direction.GetX());
  const float y = __builtin_fabsf(direction.GetY());
  const float scale = x > y ? x : y;
  return CVector2f(CMath::Clamp(-1.f, stick.GetX() / scale, 1.f),
                   CMath::Clamp(-1.f, stick.GetY() / scale, 1.f));
}

SEnemyProximityData::SEnemyProximityData(float minDistance, float maxDistance)
: mMinDistanceSquared(minDistance * minDistance)
, mMaxDistanceSquared(maxDistance * maxDistance)
, mMaxDistance(maxDistance)
, mDistanceSquaredRange(mMaxDistanceSquared - mMinDistanceSquared)
, mNearest(-1)
, mFarthest(-1) {}

// Finds the scorable targets of these types that are neither too near nor too far.
void SEnemyProximityData::UpdateProximityData(const CStateManager& mgr, const CVector3f& position,
                                              const TSLdrVector< CDataEnumValue >& types,
                                              TTargets& targets) {
  targets.clear();
  mNearest = -1;
  mFarthest = -1;
  float farthest = mMinDistanceSquared;
  float nearest = mMaxDistanceSquared;
  const CAABox box = CSphere(position, mMaxDistance).CalculateAABox();
  rstl::growable_reserved_vector< TUniqueId, 128 > ids;
  mgr.GameData()->GetComponentSpatialLookupManager()->GetComponentsInAABox(
      mgr, skScorableTargetLookup, box, ids);
  for (const TUniqueId& id : ids) {
    const CScorableTargetGOC* target =
        CScorableTargetGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
    if (target == nullptr) {
      continue;
    }
    const CDataEnumValue& type = target->GetScorableType(mgr);
    if (rstl::find(types.begin(), types.end(), type) == types.end()) {
      continue;
    }
    const rstl::ncrc_ptr< TPrimitiveShapeList > shapes = target->GetShapes();
    if (shapes.get() == nullptr) {
      continue;
    }
    const NTouchableUtils::SShapeTransformData xf(target->GetShapesTransform(mgr));
    for (const rstl::ncrc_ptr< IPrimitiveShapeData >& shape : *shapes) {
      if (shape.get() == nullptr) {
        continue;
      }
      const CVector3f point = NTouchableUtils::ClampPointToShape(position, shape.get(), xf);
      const float distance = (point - position).MagSquared();
      if (distance <= mMaxDistanceSquared && distance >= mMinDistanceSquared) {
        if (distance > farthest) {
          farthest = distance;
          mFarthest = targets.size();
        }
        if (distance < nearest) {
          nearest = distance;
          mNearest = targets.size();
        }
        if (uint(targets.size() + 1) > uint(targets.capacity())) {
          targets.reserve(ulong(long(targets.capacity()) + 4));
        }
        targets.push_back(CVector4f(point.GetX(), point.GetY(), point.GetZ(), 0.f));
      }
    }
  }
}

void SEnemyProximityData::ComputePriority(const CStateManager& mgr, TTargets& targets, int flags,
                                          const CVector3f& cameraPosition,
                                          const CVector3f& position,
                                          const SCameraState& state) const {
  if ((flags & 1) != 0) {
    compute_priority_closest_to_camera(targets, state, cameraPosition, position);
  }
  if ((flags & 2) != 0) {
    compute_priority_closest_to_edges(mgr, targets, state, cameraPosition, position);
  }
  sort_target_priorites(targets);
}

float update_yaw_convergence(rstl::single_ptr< CConvergence >& convergence, float yaw, float dt) {
  if (convergence.get() == nullptr) {
    return 0.f;
  }
  convergence->SetTarget(yaw);
  if (convergence->GetTarget() < 0.f && convergence->GetValue() < 0.f) {
    convergence->SetTarget(convergence->GetTarget() + 360.f);
    convergence->SetValue(convergence->GetValue() + 360.f);
  } else if (convergence->GetTarget() > 360.f && convergence->GetValue() > 360.f) {
    convergence->SetTarget(convergence->GetTarget() - 360.f);
    convergence->SetValue(convergence->GetValue() - 360.f);
  }
  const float target = convergence->GetTarget();
  if (__builtin_fabsf(target - convergence->GetValue()) > 180.f) {
    if (convergence->GetTarget() < 0.f) {
      convergence->SetTarget(convergence->GetTarget() + 360.f);
    } else if (convergence->GetTarget() > 360.f) {
      convergence->SetTarget(convergence->GetTarget() - 360.f);
    }
    if (convergence->GetValue() < 0.f) {
      convergence->SetValue(convergence->GetValue() + 360.f);
    } else if (convergence->GetValue() > 360.f) {
      convergence->SetValue(convergence->GetValue() - 360.f);
    } else {
      const float changed = convergence->GetTarget();
      if (changed > convergence->GetValue()) {
        convergence->SetTarget(convergence->GetTarget() - 360.f);
      } else {
        convergence->SetValue(convergence->GetValue() - 360.f);
      }
    }
  }
  return convergence->Update(dt);
}

CVector3f get_flat_heading_from_yaw_angle(const CAbsAngle& yaw) {
  const CQuaternion turn = CQuaternion::AxisAngle(CUnitVector3f(CVector3f::skUpVector),
                                                  CRelAngle::FromRadians(yaw.AsRadians()));
  return turn.Transform(CVector3f::skForwardVector);
}

} // namespace NCameraBehaviorUtils
