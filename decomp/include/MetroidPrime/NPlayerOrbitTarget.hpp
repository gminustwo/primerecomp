#pragma once

#include "Kyoto/CValueVersionId.hpp"

class CStateManager;
class CVector3f;

namespace NPlayerOrbitTarget {
TUniqueId FindClosestOrbitTarget(const CStateManager& mgr, const CVector3f& position);
}
