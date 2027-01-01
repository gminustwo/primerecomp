#include "MetroidPrime/NGameSpline.hpp"

#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/NSplineMotionUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaypoint.hpp"
#include "rstl/algorithm.hpp"

static const float kLookAtEpsilon = 1.9073486e-06f;

static inline const CWaypointGOC* FindWaypoint(const CStateManagerObject& objects, const CGameObjectComponent& component) {
  return static_cast< const CWaypointGOC* >(
      objects.GetComponentById(component.EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Waypoint))));
}

void NGameSpline::calculate_knots(const CStateManager& mgr, const CGameObjectComponent& component,
                                  NScriptMsg::EScriptLink link, rstl::vector< CVector3f >* positions,
                                  rstl::vector< CQuaternion >* rotations, rstl::vector< TUniqueId >* waypoints,
                                  ECalculateKnots how) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* found;
  int next = 0;
  if (how == kCK_FromWaypoints) {
    if (waypoints == nullptr || waypoints->empty()) {
      return;
    }
    found = objects.GetComponentById((*waypoints)[0]);
    next = 1;
  } else {
    const TUniqueId id = component.FindLinkedObject_if(objects, link, CWaypointGOC::CCheckWaypointPredicateActive());
    found = objects.GetComponentById(id);
  }
  if (found == nullptr || found->EntityGOC() == nullptr) {
    return;
  }
  const CWaypointGOC* waypoint = FindWaypoint(objects, *found);
  if (waypoint == nullptr) {
    return;
  }
  rstl::vector< TUniqueId > ids;
  ids.reserve(10);
  while (rstl::find(ids.begin(), ids.end(), waypoint->GetUniqueId()) == ids.end()) {
    ids.push_back(waypoint->GetUniqueId());
    if (how == kCK_FromWaypoints) {
      if (next >= waypoints->size()) {
        break;
      }
      found = objects.GetComponentById((*waypoints)[ulong(next)]);
      if (found == nullptr || found->EntityGOC() == nullptr) {
        break;
      }
      ++next;
      waypoint = FindWaypoint(objects, *found);
    } else {
      waypoint = CWaypointGOC::CastToConstPtr(objects.GetComponentById(waypoint->GetNextActiveWaypoint(objects)));
    }
    if (waypoint == nullptr || waypoint->GetUniqueId() == ids[0]) {
      break;
    }
  }
  if (positions != nullptr) {
    positions->clear();
    positions->reserve(ulong(ids.size()));
    for (const TUniqueId& id : ids) {
      positions->push_back(CWaypointGOC::CastToConstPtr(objects.GetComponentById(id))->GetTranslation(objects));
    }
  }
  if (rotations != nullptr) {
    rotations->clear();
    rotations->reserve(ulong(ids.size()));
    for (const TUniqueId& id : ids) {
      rotations->push_back(
          CQuaternion::FromMatrix(CWaypointGOC::CastToConstPtr(objects.GetComponentById(id))->GetTransform(objects)));
    }
  }
  if (waypoints != nullptr && how != kCK_FromWaypoints) {
    waypoints->assign(ids.begin(), ids.end());
  }
}

void NGameSpline::calculate_speed_knots_from_waypoints(const CStateManagerObject& objects,
                                                       const rstl::vector< TUniqueId >& waypoints,
                                                       const CMotionSpline& path, CMayaSpline::KnotVector& knots,
                                                       CMayaSplineKnot::ETangentType tangentType) {
  if (uint(waypoints.size()) != path.GetKnotCount()) {
    return;
  }
  knots.clear();
  knots.reserve(ulong(waypoints.size()));
  float speed = 0.f;
  uint index = 0;
  for (const TUniqueId& id : waypoints) {
    if (const CWaypointGOC* waypoint = CWaypointGOC::CastToConstPtr(objects.GetComponentById(id))) {
      const float length = path.GetKnotLength(index);
      // One that doesn't say keeps the speed of the one before.
      if (waypoint->GetProperties()->x8_ >= 0.f) {
        speed = waypoint->GetProperties()->x8_;
      }
      knots.push_back(CMayaSplineKnot(length, speed, tangentType, tangentType));
    }
    ++index;
  }
}

float NGameSpline::find_length_matching_position(const CMotionSpline& spline, const CVector3f& position, float length) {
  return NSplineMotionUtils::find_matching_position_and_tangent(spline, position, length, CVector3f::skZeroVector)
      .mLength;
}

float NGameSpline::find_length_matching_position_and_tangent(const CMotionSpline& spline, const CVector3f& position,
                                                             float length, const CVector3f& direction) {
  return NSplineMotionUtils::find_matching_position_and_tangent(spline, position, length, direction).mLength;
}

CVector3f NGameSpline::find_nearest_position_on_spline(const CMotionSpline& path, const CVector3f& position,
                                                       const CVector3f& direction) {
  return NSplineMotionUtils::find_matching_position_and_tangent(path, position, 0.f, direction).mPosition;
}

CTransform4f NGameSpline::calculate_tangent_transform(const CMotionSpline& path, float length) {
  return calculate_tangent_transform(path, length, CVector3f::skUpVector);
}

CTransform4f NGameSpline::calculate_tangent_transform(const CMotionSpline& path, float length, const CVector3f& up) {
  CVector3f point = CVector3f::skZeroVector;
  CVector3f tangent = CVector3f::skForwardVector;
  path.GetPointAndTangentByLength(length, point, tangent);
  return CTransform4f::LookAt(point, point + tangent, up, kLookAtEpsilon);
}

CTransform4f NGameSpline::calculate_tangent_transform_at_length(const CMotionSpline& path, float length) {
  CVector3f point = CVector3f::skZeroVector;
  CVector3f tangent = CVector3f::skForwardVector;
  path.GetPointAndTangentByLength(length, point, tangent);
  tangent.SetY(0.f);
  const CVector3f forward = tangent.AsNormalized();
  return CTransform4f::FromColumns(-CVector3f::Cross(forward, CVector3f::skUpVector), CVector3f::skUpVector, forward,
                                   point);
}

CTransform4f NGameSpline::calculate_tangent_transform_using_direction(const CMotionSpline& path, float length,
                                                                      const CVector3f& direction) {
  CVector3f point = CVector3f::skZeroVector;
  CVector3f tangent = CVector3f::skForwardVector;
  path.GetPointAndTangentByLength(length, point, tangent);
  if (tangent.IsNormalizable()) {
    if (CVector3f::Dot(tangent, direction) < 0.f) {
      tangent = -tangent;
    }
  } else if (direction.IsNormalizable()) {
    tangent = direction;
  } else {
    tangent = CVector3f::skForwardVector;
  }
  return CTransform4f::LookAt(point, point + tangent, CVector3f::skUpVector, kLookAtEpsilon);
}

CVector3f NGameSpline::calculate_tangent_using_direction(const CMotionSpline& path, float length,
                                                         const CVector3f& direction) {
  CVector3f tangent = path.GetTangentByLength(length);
  if (tangent.IsNormalizable()) {
    tangent.Normalize();
    if (CVector3f::Dot(tangent, direction) < 0.f) {
      tangent = -tangent;
    }
  } else if (direction.IsNormalizable()) {
    tangent = direction.AsNormalized();
  } else {
    tangent = CVector3f::skForwardVector;
  }
  return tangent;
}

CVector3f NGameSpline::calculate_tangent(const CMotionSpline& path, float length) {
  return path.GetTangentByLength(length);
}

CVector3f NGameSpline::calculate_position_at_length(const CMotionSpline& path, float length) {
  return path.GetInterpolatedSplinePointByLength(length);
}

float NGameSpline::find_closest_end(const CMotionSpline& path, const CVector3f& position) {
  if (path.GetKnotCount() == 0 || path.IsClosed()) {
    return 0.f;
  }
  const CVector3f& start = path.GetKnotPosition(0);
  const CVector3f& end = path.GetKnotPosition(path.GetKnotCount() - 1);
  const CVector3f fromStart = position - start;
  const CVector3f fromEnd = position - end;
  if (!fromStart.IsNormalizable()) {
    return 0.f;
  }
  if (!fromEnd.IsNormalizable()) {
    return path.GetLength();
  }
  return fromStart.MagSquared() < fromEnd.MagSquared() ? 0.f : path.GetLength();
}

void NGameSpline::wrap_motion_percent_direction(float& percent, EDirection& direction, bool closed) {
  if (direction == kD_Forward) {
    if (!(percent >= 1.f)) {
      return;
    }
    if (closed) {
      percent -= float(int(percent));
    } else {
      percent = 2.f - percent;
      direction = kD_Backward;
    }
  } else {
    if (!(percent <= 0.f)) {
      return;
    }
    if (closed) {
      const float next = percent + 1.f;
      percent = next - float(int(next));
    } else {
      percent = -percent;
      direction = kD_Forward;
    }
  }
}

// The way from one point past the next to the one after it, half of each.
static inline CVector3f SmoothTangent(const CVector3f& in, const CVector3f& point, const CVector3f& out) {
  return ((out + point) - (point - in)).AsNormalizedOrZero();
}

void NGameSpline::calculate_bezier_control_points(const rstl::vector< CVector3f >& points,
                                                  rstl::vector< CVector3f >& controls) {
  controls.clear();
  const int count = points.size();
  if (count == 0) {
    return;
  }
  if (count == 1) {
    const CVector3f& point = points[0];
    controls.reserve(4);
    controls.push_back(point);
    controls.push_back(point);
    controls.push_back(point);
    controls.push_back(point);
    return;
  }
  if (count == 2) {
    const CVector3f& from = points[0];
    const CVector3f& to = points[1];
    CVector3f direction = to - from;
    const float length = direction.NormalizeOrZeroWithMagnitude();
    controls.reserve(4);
    controls.push_back(from);
    controls.push_back(length / 3.f * direction + from);
    controls.push_back(length * 2.f / 3.f * direction + from);
    controls.push_back(to);
    return;
  }

  const int segments = count - 1;
  controls.reserve((ulong(long(count)) - 2) * 3 + 4);
  const ulong last = ulong(long(count) - 2);
  for (ulong i = 0; i < ulong(long(segments)); ++i) {
    if (i == 0) {
      controls.push_back(points[0]);
      CVector3f direction = points[1] - points[0];
      const float length = direction.NormalizeOrZeroWithMagnitude();
      const CVector3f next = (points[2] - points[1]).AsNormalizedOrZero();
      const CVector3f tangent = SmoothTangent(direction, points[1], next);
      const CVector3f middle = points[1] - length * 0.5f * tangent;
      const CVector3f start = (middle - points[0]).AsNormalizedOrZero();
      const float third = length / 3.f;
      const CVector3f control = points[1] - third * tangent;
      controls.push_back(points[0] + third * start);
      controls.push_back(control);
      controls.push_back(points[1]);
    } else if (i == last) {
      const ulong at = ulong(long(int(i) * 3));
      CVector3f direction = points[i + 1] - points[i];
      const float length = direction.NormalizeOrZeroWithMagnitude();
      const CVector3f tangent = (controls[at] - controls[at - 1]).AsNormalizedOrZero();
      const float third = length / 3.f;
      controls.push_back(points[i] + third * tangent);
      const CVector3f end = (length * 0.5f * tangent + points[i] - points[i + 1]).AsNormalizedOrZero();
      controls.push_back(points[i + 1] + third * end);
      controls.push_back(points[i + 1]);
    } else {
      const ulong at = ulong(long(int(i) * 3));
      CVector3f direction = points[i + 1] - points[i];
      const float length = direction.NormalizeOrZeroWithMagnitude();
      const CVector3f next = (points[i + 2] - points[i + 1]).AsNormalizedOrZero();
      const CVector3f tangent = SmoothTangent(direction, points[i + 1], next);
      const float third = length / 3.f;
      const CVector3f control = points[i + 1] - third * tangent;
      const CVector3f start = (controls[at] - controls[at - 1]).AsNormalizedOrZero();
      controls.push_back(points[i] + third * start);
      controls.push_back(control);
      controls.push_back(points[i + 1]);
    }
  }
}
