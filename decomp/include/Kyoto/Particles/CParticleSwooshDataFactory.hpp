#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;
class CObjectId;
class CObjectTag;
class CSwooshDescription;
class IObjectStore;

// Reads swooshes from their files.
class CParticleSwooshDataFactory {
public:
  static const CFactoryFnReturn ParticleSwooshDataFactory(const CObjectTag& tag,
                                                          const rstl::auto_ptr< uchar >& data,
                                                          int size, IObjectStore* store);
  static CSwooshDescription* LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in);
  // Whether the file was read to its end.
  static bool CreateSWSH(CBuildContext& ctx, CInputStream& in, CSwooshDescription* desc,
                         const CObjectId& id);
};
