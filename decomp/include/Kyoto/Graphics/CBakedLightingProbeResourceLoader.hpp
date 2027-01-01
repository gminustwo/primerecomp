#pragma once

#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CBakedLightingProbeLoadContext;
class CInputStream;

// Loads a file of light probes. The names of the fields are guesses.
class CBakedLightingProbeResourceLoader final : public IResourceLoader {
public:
  CBakedLightingProbeResourceLoader();
  ~CBakedLightingProbeResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

private:
  // Whether it worked.
  bool ProcessCoreDataStream(CInputStream& in);

  uchar mStep;
  rstl::ncrc_ptr< CBakedLightingProbeLoadContext > mContext;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  rstl::single_ptr< uchar > mData;
  ulong mSize;
};
CHECK_SIZEOF(CBakedLightingProbeResourceLoader, 0x40);
