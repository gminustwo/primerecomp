#pragma once

#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "types.h"

class CCoords;
struct SLdrClippingAvoidanceJoint;

// A volume around a joint that pushes its owner away from others, so that they don't end up inside each other.
struct SClippingAvoidanceVolume {
  // The game inlines it; what the parameters are called is a guess.
  inline SClippingAvoidanceVolume(const SLdrClippingAvoidanceJoint& properties, int node, const CStringCRC32& name)
  : mProperties(&properties), mNodeId(node), mName(name), mEntityId(kInvalidUniqueId), x30_(false) {}

  const SLdrClippingAvoidanceJoint* mProperties;
  int mNodeId;
  CStringCRC32 mName;
  TUniqueId mEntityId;
  rstl::optional_object< int > mEffectId;
  rstl::strong_ptr< CCoords > mCoords;
  bool x30_;
};
CHECK_SIZEOF(SClippingAvoidanceVolume, 0x38);
