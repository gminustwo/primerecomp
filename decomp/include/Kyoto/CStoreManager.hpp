#pragma once

#include "Kyoto/CToken.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "types.h"

class CObjectTag;
class IObjectStore;

// Every store has a number: objects keep that instead of a pointer, since a store may go before them.
class CStoreManager {
public:
  static int GetNewStoreId();
  // Empty when there is no such store.
  static const rstl::weak_ptr< IObjectStore > GetStoreById(int id);
  static bool AddStore(const rstl::strong_ptr< IObjectStore >& store);
  static bool RemoveStore(int id);
  static rstl::optional_object< CToken > GetObj(int id, const CObjectTag& tag);
};
