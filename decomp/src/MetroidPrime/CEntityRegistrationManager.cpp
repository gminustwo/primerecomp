#include "MetroidPrime/CEntityRegistrationManager.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "rstl/reserve_by_doubling.hpp"

CEntityRegistrationManager::CEntityRegistrationManager() {}

CEntityRegistrationManager::~CEntityRegistrationManager() {}

void CEntityRegistrationManager::RegisterEntity(const CDataEnumValue& value, const CEntityGOC& entity) {
  rstl::reserve_by_doubling(mEntities, ulong(long(mEntities.size())) + 1, 1);
  mEntities.insert_unsorted(value.GetId(), entity.GetUniqueId());
}

// The last one takes its place.
template < typename T >
static inline void remove_unordered(rstl::vector< T >& items, long index) {
  if (index != items.size()) {
    items[index] = items.back();
    items.pop_back();
  }
}

void CEntityRegistrationManager::DeregisterEntity(const CDataEnumValue& value, TUniqueId id) {
  for (long i = 0; i < mEntities.size(); ++i) {
    if (mEntities.keys()[i] == value.GetId() && mEntities.values()[i] == id) {
      remove_unordered(mEntities.keys(), i);
      remove_unordered(mEntities.values(), i);
      return;
    }
  }
}

TUniqueId CEntityRegistrationManager::GetFirstEntityUniqueIdForDataEnum(const CDataEnumValue& value) const {
  if (mEntities.empty()) {
    return kInvalidUniqueId;
  }
  const uint key = value.GetId();
  for (long i = 0; i < mEntities.size(); ++i) {
    if (mEntities.keys()[i] == key) {
      return mEntities.values()[i];
    }
  }
  return kInvalidUniqueId;
}
