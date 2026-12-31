#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEntityGOC;
class CStateManager;

// Things that two creatures, or the player and an object, do together.
namespace NContextInteraction {
enum EInteractionState : int {
  kIS_None,
  kIS_Synchronizing,
  kIS_Navigating,
  kIS_Interpolating,
  kIS_Interacting,
  kIS_Completed,
  kIS_Aborted,
};

// One of the interactions a component offers.
struct SInteractionInfo {
  inline SInteractionInfo(TUniqueId id, int index) : mId(id), mIndex(index) {}

  TUniqueId mId;
  int mIndex;
};
CHECK_SIZEOF(SInteractionInfo, 0x8);

// Those with the highest priority, of all areas in reach.
void FindAllValidContextInteractions(CStateManager& mgr, const CEntityGOC& entity,
                                     rstl::vector< SInteractionInfo >& found);
} // namespace NContextInteraction
