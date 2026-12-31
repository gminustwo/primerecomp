#include "Kyoto/Graphics/NModelDataSource.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CCausticModelDataSource.hpp"
#include "Kyoto/Graphics/CModelAnimUvDataSource.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Graphics/CSkinnedModelAnimUvDataSource.hpp"
#include "Kyoto/Graphics/CVertAnimModelDataSource.hpp"
#include "Kyoto/Graphics/CWindModelDataSource.hpp"

namespace NModelDataSource {
extern TLoaderArrays sLoaderArrays;
extern CModelDataSourceManager* (*spDataSourceManagerBuilderFn)(void*);
extern void* spDataSourceManagerBuilderContext;

TLoaderArrays sLoaderArrays;
CModelDataSourceManager* (*spDataSourceManagerBuilderFn)(void*);
void* spDataSourceManagerBuilderContext;

template < typename T >
static CModelDataSource* load(CInputStream& in, void*) {
  return NEW T(in);
}

static SLoader sEngineLoaders[] = {
    {'SUAC', &load< CCausticModelDataSource >, nullptr},
    {'VUNA', &load< CModelAnimUvDataSource >, nullptr},
    {'VUAS', &load< CSkinnedModelAnimUvDataSource >, nullptr},
    {'ATRV', &load< CVertAnimModelDataSource >, nullptr},
    {'DNIW', &load< CWindModelDataSource >, nullptr},
};

void set_loader_arrays(const TLoaderArrays& arrays) { sLoaderArrays = arrays; }

CModelDataSource* load_data_source(const CFourCC& type, CInputStream& in) {
  for (const rstl::memory_array< const SLoader >& loaders : sLoaderArrays) {
    for (const SLoader& loader : loaders) {
      if (loader.mType == type) {
        return loader.mLoad(in, loader.mContext);
      }
    }
  }
  return nullptr;
}

void set_data_source_manager_builder(CModelDataSourceManager* (*build)(void* context), void* context) {
  spDataSourceManagerBuilderFn = build;
  spDataSourceManagerBuilderContext = context;
}

CModelDataSourceManager* build_data_source_manager() {
  if (spDataSourceManagerBuilderFn != nullptr) {
    return spDataSourceManagerBuilderFn(spDataSourceManagerBuilderContext);
  }
  return nullptr;
}

void add_engine_native_model_data_source_loaders(TLoaderArrays& arrays) {
  arrays.push_back(rstl::memory_array< const SLoader >(sEngineLoaders, int(sizeof(sEngineLoaders) / sizeof(SLoader))));
}
} // namespace NModelDataSource
