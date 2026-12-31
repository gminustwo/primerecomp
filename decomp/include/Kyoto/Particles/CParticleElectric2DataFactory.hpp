#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;
class CObjectTag;
class CParticleElectric2Description;
class IObjectStore;

// Reads the electric arcs of the new engine from their files.
class CParticleElectric2DataFactory {
public:
  static const CFactoryFnReturn FParticleElectric2DataFactory(const CObjectTag& tag,
                                                             const rstl::auto_ptr< uchar >& data,
                                                             int size, IObjectStore* store);
  static CParticleElectric2Description* LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in);
  // Whether the file was read to its end.
  static bool CreateELC2(CBuildContext& ctx, CParticleElectric2Description* desc, CInputStream& in);
};
