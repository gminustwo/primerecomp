#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

namespace NPhysicsTypes {
// Names are guesses. The second two never get a mover collider of their own from the game code.
enum EObjectType { kOT_Dynamic = 0, kOT_Kinematic = 1, kOT_Static = 2, kOT_Unknown3 = 3 };
enum EPlaybackState { kPS_Unknown0 };
class CPhysicsNearList;
} // namespace NPhysicsTypes

typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TPhysicsObjectId;
extern const TPhysicsObjectId kInvalidPhysicsObjectId;
extern const TAreaId kInvalidAreaUniqueId;
