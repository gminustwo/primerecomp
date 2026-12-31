#pragma once

class CAABox;
class CStateManager;

namespace NLiquidVolume {
bool BoundsOverlapWithAnyLiquidVolume(const CStateManager& mgr, const CAABox& bounds);
} // namespace NLiquidVolume
