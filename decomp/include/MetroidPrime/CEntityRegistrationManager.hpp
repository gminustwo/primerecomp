#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/key_value_vector.hpp"
#include "types.h"

class CEntityGOC;

// Entities that others look for by a value from the data. The field's name is a guess.
class CEntityRegistrationManager {
public:
  CEntityRegistrationManager();
  ~CEntityRegistrationManager();

  void RegisterEntity(const CDataEnumValue& value, const CEntityGOC& entity);
  void DeregisterEntity(const CDataEnumValue& value, TUniqueId id);
  TUniqueId GetFirstEntityUniqueIdForDataEnum(const CDataEnumValue& value) const;

private:
  rstl::key_value_vector< uint, TUniqueId > mEntities; // in no order
};
CHECK_SIZEOF(CEntityRegistrationManager, 0x28);
