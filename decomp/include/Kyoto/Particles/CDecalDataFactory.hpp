#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CBuildContext;
class CDecalDescription;
class CInputStream;
class CObjectTag;
class IObjectStore;

// Reads decals from their files.
class CDecalDataFactory {
public:
  static const CFactoryFnReturn FDecalDataFactory(const CObjectTag& tag,
                                                  const rstl::auto_ptr< uchar >& data, int size,
                                                  IObjectStore* store);
  static CDecalDescription* LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in);
};
