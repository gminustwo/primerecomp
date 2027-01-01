#pragma once

#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

namespace NPhysicsTypes {

// The objects whose boxes touch one's.
class CPhysicsNearList : public rstl::reserved_vector< TPhysicsObjectId, 128 > {};
CHECK_SIZEOF(CPhysicsNearList, 0x204);

} // namespace NPhysicsTypes
