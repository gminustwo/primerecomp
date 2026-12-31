#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;
class CObjectTag;
class CWeaponDescription;
class IObjectStore;

// Reads projectiles from their files.
class CProjectileWeaponDataFactory {
public:
  static const CFactoryFnReturn FProjectileWeaponDataFactory(const CObjectTag& tag,
                                                             const rstl::auto_ptr< uchar >& data,
                                                             int size, IObjectStore* store);
  static CWeaponDescription* LoadGeneratorDesc(CBuildContext& ctx, CInputStream& in);
  // Whether the file was read to its end.
  static bool CreateWPSM(CBuildContext& ctx, CWeaponDescription* desc, CInputStream& in);
};
