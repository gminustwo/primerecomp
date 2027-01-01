#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAbsAngle;
class CStateManager;
struct SCameraState;

// What the behaviors that watch over targets share. A target is its position with its priority as
// the fourth part.
namespace NCameraBehaviorUtils {

// Which targets are near, from one distance to another.
struct SEnemyProximityData {
  SEnemyProximityData(float minDistance, float maxDistance);

  void UpdateProximityData(const CStateManager& mgr, const CVector3f& position,
                           const TSLdrVector< CDataEnumValue >& types,
                           rstl::vector< CVector4f >& targets);
  // The lowest bit of the flags is for those closest to the camera, the next for those closest to
  // the edges of the screen.
  void ComputePriority(const CStateManager& mgr, rstl::vector< CVector4f >& targets, int flags,
                       const CVector3f& cameraPosition, const CVector3f& position,
                       const SCameraState& state) const;

  float mMinDistanceSquared;
  float mMaxDistanceSquared;
  float mMaxDistance;
  float mDistanceSquaredRange;
  int mNearest; // in the list of targets
  int mFarthest;
};
CHECK_SIZEOF(SEnemyProximityData, 0x18);

struct SSortLargeToSmallW {
  inline bool operator()(const CVector4f& a, const CVector4f& b) const {
    return a.GetW() > b.GetW();
  }
};

float get_priority_from_projected_magnitude(const CVector4f& target, const CVector3f& position,
                                            const CVector3f& axis, float size);
void compute_priority_closest_to_camera(rstl::vector< CVector4f >& targets,
                                        const SCameraState& state, const CVector3f& cameraPosition,
                                        const CVector3f& position);
void compute_priority_closest_to_edges(const CStateManager& mgr, rstl::vector< CVector4f >& targets,
                                       const SCameraState& state, const CVector3f& cameraPosition,
                                       const CVector3f& position);
void sort_target_priorites(rstl::vector< CVector4f >& targets);
// The middle of the first ones.
CVector3f get_target_position_from_priorities(rstl::vector< CVector4f >& targets,
                                              CVector3f position, int count);
CVector2f remap_circular_stick_range_to_square(const CVector2f& stick);
// In degrees, the short way around.
float update_yaw_convergence(rstl::single_ptr< CConvergence >& convergence, float yaw, float dt);
CVector3f get_flat_heading_from_yaw_angle(const CAbsAngle& yaw);

} // namespace NCameraBehaviorUtils
