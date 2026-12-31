#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A list of resources that belong together. The name of the field is a guess.
class CDependencyGroup {
public:
  CDependencyGroup(CInputStream& in, const CObjectId& requester, IAllocator* allocator);
  explicit CDependencyGroup(const rstl::vector< CObjectTag >& objects);

  static uint ResType();

  void ReadFromStream(CInputStream& in, const CObjectId& requester, IAllocator* allocator);
  void WriteToStream(COutputStream& out) const;
  void PutTo(COutputStream& out) const;
  int GetNumAssetsOfType(uint type) const;

  inline const rstl::vector< CObjectTag >& GetObjects() const { return mObjects; } // the name is a guess

private:
  rstl::vector< CObjectTag > mObjects;
};
CHECK_SIZEOF(CDependencyGroup, 0x10);
