#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;
class CObjectTag;
class CParticleTransformDesc;
class IObjectStore;

// Makes the effects that are only a place for others, or reads them from their files.
class CParticleTransformDataFactory {
public:
  static CParticleTransformDesc* LoadCustomDesc();
  static CParticleTransformDesc* LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in);
};

const CFactoryFnReturn FParticleTransformFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                 IObjectStore* store);
extern const SFactoryDefinition FParticleTransformFactoryDef;
