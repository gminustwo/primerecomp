#pragma once

#include "Kyoto/CFourCC.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CInputStream;
class CModelDataSource;
class CModelDataSourceManager;

// Which kinds of model data sources there are: the engine's own and the game's.
namespace NModelDataSource {
// The names of the fields are guesses.
struct SLoader {
  CFourCC mType;
  CModelDataSource* (*mLoad)(CInputStream& in, void* context);
  void* mContext;
};
CHECK_SIZEOF(SLoader, 0x18);
typedef rstl::reserved_vector< rstl::memory_array< const SLoader >, 2 > TLoaderArrays;

void set_loader_arrays(const TLoaderArrays& arrays);
CModelDataSource* load_data_source(const CFourCC& type, CInputStream& in); // null for an unknown type
void set_data_source_manager_builder(CModelDataSourceManager* (*build)(void* context), void* context);
CModelDataSourceManager* build_data_source_manager();

void add_engine_native_model_data_source_loaders(TLoaderArrays& arrays);
void add_metroid_model_data_source_loaders(TLoaderArrays& arrays); // none
} // namespace NModelDataSource
