#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CPhysicsActorMP1;
class CStateManager;

// Which way to go to follow, flee, stay with the others... All give a move vector.
class CSteeringBehaviorsMP1 {
public:
  CSteeringBehaviorsMP1();

  CVector3f Flee(const CPhysicsActorMP1& actor, const CVector3f& from) const;
  CVector3f Seek(const CPhysicsActorMP1& actor, const CVector3f& target) const;
  CVector3f Arrival(const CPhysicsActorMP1& actor, const CVector3f& dest,
                    float dampingRadius) const;
  CVector3f Pursuit(const CPhysicsActorMP1& actor, const CVector3f& pos, const CVector3f& velocity,
                    CStateManager& mgr) const;
  CVector3f Evasion(const CPhysicsActorMP1& actor, const CVector3f& pos, const CVector3f& velocity,
                    CStateManager& mgr) const;
  CVector3f Separation(const CPhysicsActorMP1& actor, const CVector3f& pos,
                       float separation) const;
  CVector3f Alignment(const CPhysicsActorMP1& actor, rstl::reserved_vector< TUniqueId, 1024 >& list,
                      const CStateManager& mgr) const;
  CVector3f Cohesion(const CPhysicsActorMP1& actor, rstl::reserved_vector< TUniqueId, 1024 >& list,
                     float dampingRadius, const CStateManager& mgr) const;
  CVector2f Flee2D(const CPhysicsActorMP1& actor, const CVector2f& from) const;
  CVector2f Seek2D(const CPhysicsActorMP1& actor, const CVector2f& target) const;
  CVector2f Arrival2D(const CPhysicsActorMP1& actor, const CVector2f& dest,
                      float dampingRadius) const;
  CVector2f Separation2D(const CPhysicsActorMP1& actor, const CVector2f& pos,
                         float separation) const;

  // Static, as in the GameCube game.
  static bool SolveQuadratic(float a, float b, float c, float& xPos, float& xNeg);
  static bool SolveCubic(const rstl::reserved_vector< float, 4 >& coefficients,
                         rstl::reserved_vector< float, 4 >& roots);
  static bool SolveQuartic(const rstl::reserved_vector< float, 5 >& coefficients,
                           rstl::reserved_vector< float, 4 >& roots);
  static bool ProjectLinearIntersection(const CVector3f& origin, float speed,
                                        const CVector3f& position, const CVector3f& velocity,
                                        CVector3f& intersection);
  static bool ProjectLinearIntersection(const CVector3f& origin, float speed,
                                        const CVector3f& position, const CVector3f& velocity,
                                        const CVector3f& acceleration, CVector3f& intersection);
  static bool ProjectOrbitalIntersection(const CVector3f& origin, float speed,
                                         const CVector3f& position, const CVector3f& velocity,
                                         const CVector3f& orbitPoint, CVector3f& intersection,
                                         float dt);
  static bool ProjectOrbitalIntersection(const CVector3f& origin, float speed,
                                         const CVector3f& position, const CVector3f& velocity,
                                         const CVector3f& acceleration, const CVector3f& orbitPoint,
                                         CVector3f& intersection, float dt);
  static CVector3f ProjectOrbitalPosition(const CVector3f& position, const CVector3f& velocity,
                                          const CVector3f& orbitPoint, float dt, float preThinkDt);

private:
  float x0_; // half pi
};
CHECK_SIZEOF(CSteeringBehaviorsMP1, 0x4);
