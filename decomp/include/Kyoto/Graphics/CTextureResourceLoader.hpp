#pragma once

#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/Graphics/CGraphicsTextureLoadContext.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Streams/NDecompressionManager.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The names of the fields are guesses.
class CTextureResourceLoader : public IResourceLoader {
public:
  CTextureResourceLoader();
  ~CTextureResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

  static rstl::ncrc_ptr< CGraphicsTextureLoadContext > BuildLoadContext();

private:
  struct SRead {
    inline SRead() : mType(NTextureFormat::EReadType(0)) {}

    rstl::ncrc_ptr< CFileSystemRequest > mRequest;
    rstl::single_ptr< uchar > mData;
    NTextureFormat::EReadType mType; // 1 for what is left compressed until it is needed
  };

  bool AreRequiredReadsComplete() const;
  void ProcessExistingDecompressionRequest(rstl::optional_object< float > seconds);
  void AddDecompressionRequestOrProcess(SGraphicsTextureLoadData& load, NDecompressionManager::SRequest& request,
                                        rstl::optional_object< float > seconds);

  rstl::ncrc_ptr< CGraphicsTextureLoadContext > mContext;
  rstl::reserved_vector< SRead, 2 > mReads;
  union {
    CBufferedCompression::SDecompressionState mDecompression; // nothing before the first one
  };
  bool mDecompressing;
  int mNextBuffer;
};
CHECK_SIZEOF(CTextureResourceLoader, 0xa8);
