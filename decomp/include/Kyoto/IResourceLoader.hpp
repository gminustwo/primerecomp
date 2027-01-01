#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CObjectTag;
class CStopwatch;
class IObjectStore;
class IResourceReader;

// Makes and destroys the resources of one type, a little at a time: both functions are called again until they are done.
class IResourceLoader {
public:
  virtual ~IResourceLoader();
  // Without an object it isn't done yet.
  virtual CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                                      rstl::optional_object< float > seconds) = 0;
  // Whether it is done. The object is null when it wasn't finished.
  virtual bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) = 0;
};

// Always, when there is no limit.
bool has_time_remaining(const CStopwatch& watch, const rstl::optional_object< float >& seconds);
