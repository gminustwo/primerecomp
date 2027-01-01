#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAABox;
class CActorMP1;
class CIncludeExcludeCollisionFilterMP1;
class CPhysicsActorMP1;
class CCollidableObject;
class CCollisionInfoList;
class CCollisionInfoListMP1;
class CRayCastResultMP1;
class CSphere;
class CStateManager;
class CVector3f;

// The GameCube game's CGameCollision. Only what is in use so far.
namespace NCollisionMP1 {
// Whether they are the same, or parts of the same creature that don't count for its own line of sight.
bool IsPhysicsActorExcludedForLineOfSight(const CPhysicsActorMP1& other, const CActorMP1& actor);
bool DetectCollisionBoolean(const CStateManager& mgr, const rstl::ncrc_ptr< CCollidableObject >& primitive,
                            const CTransform4f& xf, const CIncludeExcludeCollisionFilterMP1& filter,
                            const rstl::reserved_vector< TUniqueId, 1024 >& nearList);
bool AABoxSphereIntersection(const CAABox& box, const CSphere& sphere);
CRayCastResultMP1 RayStaticIntersection(const CStateManager& mgr, const CVector3f& start,
                                        const CVector3f& dir, float mag,
                                        const CIncludeExcludeCollisionFilterMP1& filter);
bool DetectStaticCollisionBoolean(const CStateManager& mgr,
                                  const rstl::ncrc_ptr< CCollidableObject >& primitive,
                                  const CTransform4f& xf, const CIncludeExcludeCollisionFilterMP1& filter);
bool DetectDynamicCollisionBoolean(const rstl::ncrc_ptr< CCollidableObject >& primitive,
                                   const CTransform4f& xf,
                                   const rstl::reserved_vector< TUniqueId, 1024 >& nearList,
                                   const CStateManager& mgr);
bool DetectStaticCollision(const CStateManager& mgr,
                           const rstl::ncrc_ptr< CCollidableObject >& primitive,
                           const CTransform4f& xf, const CIncludeExcludeCollisionFilterMP1& filter,
                           CCollisionInfoList& list);
bool DetectCollision(const CStateManager& mgr, const rstl::ncrc_ptr< CCollidableObject >& primitive,
                     const CTransform4f& xf, const CIncludeExcludeCollisionFilterMP1& filter,
                     const rstl::reserved_vector< TUniqueId, 1024 >& nearList, TUniqueId& idOut,
                     CCollisionInfoListMP1& list);
CRayCastResultMP1 RayWorldIntersection(const CStateManager& mgr, TUniqueId& idOut,
                                       const CVector3f& start, const CVector3f& dir, float mag,
                                       const CIncludeExcludeCollisionFilterMP1& filter,
                                       const rstl::reserved_vector< TUniqueId, 1024 >& nearList);
CRayCastResultMP1 RayWorldIntersectionFixed(const CStateManager& mgr, TUniqueId& idOut,
                                            const CVector3f& start, const CVector3f& dir, float mag,
                                            const CIncludeExcludeCollisionFilterMP1& filter,
                                            const rstl::reserved_vector< TUniqueId, 1024 >& nearList);
bool RayStaticLineOfSightTest(const CStateManager& mgr, const CVector3f& start,
                              const CVector3f& dir, float mag,
                              const CIncludeExcludeCollisionFilterMP1& filter);
bool RayDynamicLineOfSightTest(const CStateManager& mgr, const CVector3f& start,
                               const CVector3f& dir, float mag,
                               const CIncludeExcludeCollisionFilterMP1& filter,
                               const rstl::reserved_vector< TUniqueId, 1024 >& nearList,
                               const CActorMP1* actor);
// Whether it could; PushActorAwayFromWalls also does it.
bool PushActorAwayFromWalls(CStateManager& mgr, CPhysicsActorMP1& actor, float dt, float a, float b,
                            float c, int count, float d);
bool CanPushActorAwayFromWalls(const CStateManager& mgr, const CPhysicsActorMP1& actor, float a,
                               float b, float c);
void UnsafeMove(CStateManager& mgr, CPhysicsActorMP1& actor, float dt,
                const rstl::reserved_vector< TUniqueId, 1024 >* colliders);
} // namespace NCollisionMP1
