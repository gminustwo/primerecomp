#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;
class CObjectTag;
class CElectricDescription;
class IObjectStore;

// Reads the electric arcs of the older games from their files.
class CParticleElectricDataFactory {
public:
  static const CFactoryFnReturn FParticleElectricDataFactory(const CObjectTag& tag,
                                                             const rstl::auto_ptr< uchar >& data,
                                                             int size, IObjectStore* store);
  static CElectricDescription* LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in);
  // Whether the file was read to its end.
  static bool CreateELSM(CBuildContext& ctx, CElectricDescription* desc, CInputStream& in);
};
