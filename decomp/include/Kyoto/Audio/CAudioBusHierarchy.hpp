#pragma once

#include "Kyoto/Audio/CAudioBus.hpp"
#include "Kyoto/CObjectReference.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFactoryFnReturn;
class CFormDescriptor;
class CInputStream;
class IObjectStore;
class CObjectTag;

// All audio busses, in the order of their ids.
class CAudioBusHierarchy {
public:
  CAudioBusHierarchy() {}
  CAudioBusHierarchy(const CFormDescriptor& form, CInputStream& in, const CObjectTag& tag);
  CAudioBusHierarchy(const CAudioBusHierarchy& other);
  CAudioBusHierarchy& operator=(const CAudioBusHierarchy& other);

  static uint ResType();

  // Null when there is none.
  const CAudioBus* GetBusById(uchar id) const;

  inline const rstl::vector< CAudioBus >& GetBusses() const { return mBusses; } // the name is a guess

private:
  void PatchUpParentPointers();
  void BuildPathNames();

  rstl::vector< CAudioBus > mBusses;
};
CHECK_SIZEOF(CAudioBusHierarchy, 0x10);

const CFactoryFnReturn FAudioBusHierarchyFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                 IObjectStore* store);
