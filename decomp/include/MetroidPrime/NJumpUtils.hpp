#pragma once

class CAnimationController;
class CStateManager;

namespace NJumpUtils {

bool IsOnGround(const CStateManager& mgr, const CAnimationController& controller);
bool IsPhysicsOnGround(const CStateManager& mgr, const CAnimationController& controller);
bool IsOnWall(const CStateManager& mgr, const CAnimationController& controller);

} // namespace NJumpUtils
