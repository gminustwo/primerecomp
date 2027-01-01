#pragma once

#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/Streams/NDecompressionManager.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CFileSystemRequest;

// For resources with a simple factory: reads the file, decompresses it and hands it over.
class CFactoryResourceLoader final : public IResourceLoader {
public:
  CFactoryResourceLoader(const SFactoryDefinition::TFactory& factory, uint type);
  ~CFactoryResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

private:
  // The names are guesses.
  enum EState { kS_Start, kS_ReadCompressed, kS_Read, kS_Decompress, kS_Build };

  EState mState;
  rstl::auto_ptr< uchar > mData;
  rstl::auto_ptr< uchar > mCompressed;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  SFactoryDefinition::TFactory mFactory;
  NDecompressionManager::THandle mDecompression;
};
CHECK_SIZEOF(CFactoryResourceLoader, 0x50);
