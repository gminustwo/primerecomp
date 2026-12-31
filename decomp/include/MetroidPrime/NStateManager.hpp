#pragma once

#include "Kyoto/CFourCC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "rstl/array.hpp"
#include "rstl/shared_ptr.hpp"

class CGameObjectComponent;

namespace NStateManager {

// The one that the component lives in, or null.
CStateManager* FindStateManagerByGOC(const rstl::array< rstl::weak_ptr< CStateManager >, 7 >& managers,
                                     const CGameObjectComponent& component);
CFourCC GetFourCCForType(EStateManagerType type);
bool ShouldCreateTouchManagerForType(EStateManagerType type);
bool ShouldExpectPhysicsObjectsForType(EStateManagerType type);
bool ShouldCreateUIDisplayManagerForType(EStateManagerType type);

} // namespace NStateManager
