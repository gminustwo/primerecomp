#pragma once

#include "rstl/single_ptr.hpp"
#include "types.h"

class CInputStream;
class IModelCustomData;

// The part of a model's file that only the game itself understands.
namespace NModelCustomData {
// The names of the fields are guesses.
struct SLoader {
  typedef rstl::single_ptr< IModelCustomData > (*TLoad)(CInputStream& in, void* context);

  TLoad mLoad;
  void* mContext;
};
CHECK_SIZEOF(SLoader, 0x10);

void set_loader(const SLoader& loader);
rstl::single_ptr< IModelCustomData > load_custom_data(CInputStream& in); // null without a loader

extern SLoader sLoader;
} // namespace NModelCustomData
