#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "types.h"

// The entity's first component of a type, or null. The game inlines it; the name is a guess.
template < typename T >
inline T* FindComponent(const CStateManager& mgr, const CEntityGOC& entity, uint type) {
  const TUniqueId id = entity.GetFirstComponentByComponentType(EGOComponentType(type));
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  return static_cast< T* >(const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id));
}
