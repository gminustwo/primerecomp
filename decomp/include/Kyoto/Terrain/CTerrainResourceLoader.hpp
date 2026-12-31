#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsLoadContext.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CFileSystemRequest;
class CInputStream;
class CTerrainRuntimeDescription;

// The names of the fields are guesses.
struct SGraphicsTerrainLoadData {
  SGraphicsTerrainLoadData();

  uint mReadAlignment;
  NTerrainFormat::SMetaData mMetaData;
  rstl::single_ptr< uchar > mData;
  uint mSize;
  CObjectTag mTag;
};
CHECK_SIZEOF(SGraphicsTerrainLoadData, 0x58);

// The names of the fields are guesses.
class CTerrainLoadContext : public CGraphicsLoadContext {
public:
  CTerrainLoadContext();
  ~CTerrainLoadContext() override;
  EResult FinishResource_GraphicsThread(const rstl::optional_object< float >& seconds) override;
  EResult DestroyObject_GraphicsThread(IObj* object, const rstl::optional_object< float >& seconds) override;
  EResult DestroyObject_AnyThread(IObj* object) override;
  virtual bool BuildTerrainResource(CInputStream& in);

  uint GetAllocCategory() const;
  bool FinishTerrain(CInputStream& in);
  void Cleanup();

  SGraphicsTerrainLoadData mLoad;
  rstl::ncrc_ptr< CTerrainRuntimeDescription > mTerrain;
  NTerrainFormat::SBufferInfo mBuffer; // the size first, unlike in the file
  int mStoreId;
};
CHECK_SIZEOF(CTerrainLoadContext, 0x88);

// The names of the fields are guesses.
class CTerrainResourceLoader : public IResourceLoader {
public:
  CTerrainResourceLoader();
  ~CTerrainResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

  bool AreReadsComplete() const;

private:
  rstl::ncrc_ptr< CTerrainLoadContext > mContext;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
};
CHECK_SIZEOF(CTerrainResourceLoader, 0x28);
