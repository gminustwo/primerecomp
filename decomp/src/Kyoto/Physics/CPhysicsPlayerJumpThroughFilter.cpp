#include "Kyoto/Physics/CPhysicsPlayerJumpThroughFilter.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"

#include <float.h>

static const CFourCC kType('J', 'M', 'P', 'T');

// Who asks. The names are guesses.
enum EFilterFlags {
  kFF_FloorsOnly = 1 << 0,
  kFF_Everything = 1 << 1, // the failsafe
  kFF_Kinematic = 1 << 2,  // something that moves by itself met the player
  kFF_KeepLeaving = 1 << 3,
  kFF_NoPlatforms = 1 << 4,
};
static const uint kPlatformBehavior = 1 << 5;
static const float kTolerance = 0.02f;

// The object was hardly in it yet and was moving into it.
static inline bool is_shallow(float leaving, const CCollisionContact& own) {
  return leaving <= 0.f && own.GetDepth() < kTolerance - leaving;
}

static inline bool are_points_below(const CCollisionContact& contact, const CCollisionInfoList& list, float height) {
  for (int i = 0; i < contact.GetPointCount(); ++i) {
    if (contact.GetContactPoint(list, i).GetY() > height) {
      return false;
    }
  }
  return true;
}

static inline bool is_near_feet(const CCollisionContact& contact, const CCollisionContact& own,
                                const CCollisionInfoList& list, float feet) {
  for (int i = 0; i < contact.GetPointCount(); ++i) {
    if (contact.GetContactPoint(list, i).GetY() - own.GetDepth() * contact.GetNormal().GetY() < feet + kTolerance) {
      return true;
    }
  }
  return false;
}

static inline bool share_point(const CCollisionContact& a, const CCollisionContact& b, const CCollisionInfoList& list) {
  bool found = false;
  for (int i = 0; i < a.GetPointCount(); ++i) {
    const CVector3f& point = a.GetContactPoint(list, i);
    for (int j = 0; j < b.GetPointCount(); ++j) {
      if (close_enough(b.GetContactPoint(list, j), point, 0.0001f)) {
        found = true;
        break;
      }
    }
  }
  return found;
}

// A platform counts when the object comes down on it from above, with what it stood on before in mind.
bool CPhysicsPlayerJumpThroughFilter::Filter(const CPhysicsWorld& world, int x, const CPhysicsMotionState& state,
                                             const TPhysicsObjectId& id, const CCollisionInfoList& in,
                                             CCollisionInfoList& out) const {
  const CPhysicsState& simulationState =
      static_cast< const CPhysicsSimulationObject* >(world.GetPhysicsObjectById(id))->GetSimulationState();
  const CVector3f start = simulationState.GetTranslation();
  CVector3f riddenStart = start;
  if (simulationState.GetRiderController() != kInvalidPhysicsObjectId) {
    riddenStart = NPhysicsUtils::get_rider_controller_offset(world, simulationState) + riddenStart;
  }
  const CVector3f riddenMove = state.GetTranslation() - riddenStart;
  const CVector3f move = state.GetTranslation() - start;
  out.SetPhysicsObjectId(in.GetPhysicsObjectId());
  for (const CCollisionInfo& info : in.GetInfos()) {
    CCollisionInfo kept;
    for (int i = 0; i < info.GetImpactCount(); ++i) {
      const CCollisionImpact& impact = info.GetImpact(in, i);
      const CCollisionContact& theirs = impact.GetOtherContact(id);
      const CCollisionContact& own = impact.GetContact(id);
      const CVector3f step =
          simulationState.GetRiderController() == theirs.GetPhysicsObjectId() ? riddenMove : move;
      const bool isPlatform = (theirs.GetMaterial().GetBehaviors() & kPlatformBehavior) != 0;
      if ((x & kFF_NoPlatforms) != 0 && isPlatform) {
        continue;
      }
      if ((x & kFF_FloorsOnly) != 0) {
        if (isPlatform && !NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal())) {
          continue;
        }
      } else if ((x & kFF_Everything) == 0) {
        const float leaving = CVector3f::Dot(step, theirs.GetNormal());
        if (!(leaving < FLT_EPSILON) && ((x & kFF_KeepLeaving) == 0 || isPlatform)) {
          continue;
        }
        if (isPlatform) {
          if (!NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal())) {
            continue;
          }
          bool counts = is_shallow(leaving, own);
          if ((x & kFF_Kinematic) == 0) {
            const CVector3f& from =
                simulationState.GetRiderController() == theirs.GetPhysicsObjectId() ? riddenStart : start;
            counts = counts && is_near_feet(theirs, own, in, state.GetTranslation().GetY());
            if (counts || are_points_below(theirs, in, from.GetY() + FLT_EPSILON)) {
              // The edge of another floor next to it may still be above.
              counts = true;
              for (int j = 0; j < info.GetImpactCount(); ++j) {
                if (j == i) {
                  continue;
                }
                const CCollisionImpact& otherImpact = info.GetImpact(in, j);
                const CCollisionContact& otherOwn = otherImpact.GetContact(id);
                const CCollisionContact& otherTheirs = otherImpact.GetOtherContact(id);
                if (NCollisionUtils::is_floor(otherTheirs.GetMaterial(), otherTheirs.GetNormal()) &&
                    share_point(theirs, otherTheirs, in)) {
                  counts = is_shallow(CVector3f::Dot(step, otherTheirs.GetNormal()), otherOwn) ||
                           are_points_below(otherTheirs, in, from.GetY() + kTolerance);
                }
              }
            }
          }
          if (!counts) {
            continue;
          }
        }
      }
      kept.AddImpact(NPhysicsUtils::copy_collision_impact(in, impact, out));
    }
    if (kept.GetImpactCount() > 0) {
      out.AddCollisionInfo(kept);
    }
  }
  return !out.GetInfos().empty();
}

void CPhysicsPlayerJumpThroughFilter::PutTo(COutputStream& out) const { kType.PutTo(out); }
