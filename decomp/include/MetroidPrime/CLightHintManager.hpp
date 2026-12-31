#pragma once

#include "MetroidPrime/InvalidIds.hpp"
#include "types.h"

class CLightHintGOC;
class CStateManager;

// Which hint says where particles get their light from.
class CLightHintManager {
public:
  CLightHintManager();
  ~CLightHintManager();
  void BeforeThink(const CStateManager& mgr);
  void UpdatePrimaryLightDirection(const CStateManager& mgr) const;
  void RegisterExclusivePrimaryLightDirectionOwner(const CStateManager& mgr, const CLightHintGOC& owner);
  void UnregisterExclusivePrimaryLightDirectionOwner(const CLightHintGOC& owner);

private:
  TUniqueId mOwnerId;
};
CHECK_SIZEOF(CLightHintManager, 0x4);
