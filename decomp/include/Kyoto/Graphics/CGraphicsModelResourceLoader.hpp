#pragma once

#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/Graphics/CGraphicsModelLoadContext.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/Streams/NDecompressionManager.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The names of the fields are guesses.
class CGraphicsModelResourceLoader : public IResourceLoader {
public:
  CGraphicsModelResourceLoader(const rstl::ncrc_ptr< CGraphicsBaseModelLoadContext >& context);
  ~CGraphicsModelResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

  static rstl::ncrc_ptr< CGraphicsBaseModelLoadContext > BuildModelLoadContext();
  static rstl::ncrc_ptr< CGraphicsBaseModelLoadContext > BuildSkinnedModelLoadContext();
  static rstl::ncrc_ptr< CGraphicsBaseModelLoadContext > BuildWorldModelLoadContext();

  bool AreReadsComplete() const;

private:
  void AddDecompressionRequestOrProcess(SGraphicsModelLoadData& load, NDecompressionManager::SRequest& request);

  rstl::ncrc_ptr< CGraphicsBaseModelLoadContext > mContext;
  rstl::ncrc_ptr< CFileSystemRequest > mHeadRequest;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  rstl::single_ptr< uchar > mCompressed; // the part that was read last
};
CHECK_SIZEOF(CGraphicsModelResourceLoader, 0x40);
