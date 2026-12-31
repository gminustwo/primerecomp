#pragma once

class CPhysicsWorld;
class CVector3f;
class ICollisionFilter;

namespace NAudioEvaluatorUtils {
bool IsSoundPathObstructed(const CPhysicsWorld& world, const CVector3f& start, const CVector3f& end,
                           const ICollisionFilter& filter);
} // namespace NAudioEvaluatorUtils
