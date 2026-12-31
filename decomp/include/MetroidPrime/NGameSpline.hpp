#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameObjectComponent;
class CMotionSpline;
class CQuaternion;
class CStateManager;
class CStateManagerObject;

namespace NGameSpline {
enum EDirection { kD_Backward, kD_Forward }; // names are guesses
enum ECalculateKnots { kCK_Unknown0, kCK_FromWaypoints }; // the second takes the waypoints it is given

// The places, turns and ids of the waypoints a link leads to, one after the other; any of them may be left out.
void calculate_knots(const CStateManager& mgr, const CGameObjectComponent& component, NScriptMsg::EScriptLink link,
                     rstl::vector< CVector3f >* positions, rstl::vector< CQuaternion >* rotations,
                     rstl::vector< TUniqueId >* waypoints, ECalculateKnots how);

// How fast to go along a path, from what its waypoints say.
void calculate_speed_knots_from_waypoints(const CStateManagerObject& objects,
                                          const rstl::vector< TUniqueId >& waypoints, const CMotionSpline& path,
                                          CMayaSpline::KnotVector& knots, CMayaSplineKnot::ETangentType tangentType);
// The length at the nearer end: 0 or all of it.
float find_closest_end(const CMotionSpline& path, const CVector3f& position);
CVector3f calculate_position_at_length(const CMotionSpline& path, float length);
CVector3f calculate_tangent(const CMotionSpline& path, float length);
// Of a path's two directions the one that goes along with another; without a tangent it's the other itself.
CVector3f calculate_tangent_using_direction(const CMotionSpline& path, float length, const CVector3f& direction);
// A place on the path that looks along it.
CTransform4f calculate_tangent_transform(const CMotionSpline& path, float length);
CTransform4f calculate_tangent_transform(const CMotionSpline& path, float length, const CVector3f& up);
CTransform4f calculate_tangent_transform_at_length(const CMotionSpline& path, float length); // stays level
CTransform4f calculate_tangent_transform_using_direction(const CMotionSpline& path, float length,
                                                         const CVector3f& direction);
// The direction tells how to look at it.
CVector3f find_nearest_position_on_spline(const CMotionSpline& path, const CVector3f& position,
                                          const CVector3f& direction);
// Keeps a part of a path within 0 and 1: a closed path starts over, on others the direction turns.
void wrap_motion_percent_direction(float& percent, EDirection& direction, bool closed);
// From a length on.
float find_length_matching_position(const CMotionSpline& spline, const CVector3f& position,
                                    float length);
float find_length_matching_position_and_tangent(const CMotionSpline& spline, const CVector3f& position, float length,
                                                const CVector3f& direction);
// Three points for each part of a path through the given ones, and one more.
void calculate_bezier_control_points(const rstl::vector< CVector3f >& points, rstl::vector< CVector3f >& controls);
} // namespace NGameSpline
