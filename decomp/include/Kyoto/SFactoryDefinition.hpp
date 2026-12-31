#pragma once

#include "Kyoto/CToken.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CObjectTag;
class IObjectStore;

// The object a factory or a loader made, or nothing.
class CFactoryFnReturn {
public:
  inline CFactoryFnReturn() {}
  inline CFactoryFnReturn(const rstl::auto_ptr< IObj >& object) : mObject(object) {}

  inline const rstl::auto_ptr< IObj >& GetObjForTransfer() const { return mObject; }
  inline IObj* GetObj() const { return mObject.get(); } // the name is a guess

private:
  rstl::auto_ptr< IObj > mObject;
};
CHECK_SIZEOF(CFactoryFnReturn, 0x10);

// Makes a resource of one type from its file.
struct SFactoryDefinition {
  typedef const CFactoryFnReturn (*TFactory)(const CObjectTag& tag,
                                             const rstl::auto_ptr< uchar >& data, int size,
                                             IObjectStore* store);

  TFactory mFactory;
  uint x8_;
  uint mType;

  inline bool operator<(const SFactoryDefinition& other) const { return mType < other.mType; }
};
CHECK_SIZEOF(SFactoryDefinition, 0x10);
