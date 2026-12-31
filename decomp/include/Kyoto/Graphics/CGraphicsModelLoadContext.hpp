#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsLoadContext.hpp"
#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CRenderSkinnedModel.hpp"
#include "Kyoto/Graphics/CRenderWorldModel.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Streams/NDecompressionManager.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// What is read from a model's file. The names of the fields are guesses.
struct SGraphicsModelLoadData {
  typedef rstl::tracked_allocator< IAllocator::ECategory(4), IAllocator::EHint(0), 8 > TAllocator;

  SGraphicsModelLoadData();
  ~SGraphicsModelLoadData();

  uint mReadAlignment;
  NModelFormat::SMetaData mMetaData;
  rstl::single_ptr< uchar > mHead;
  uint mHeadSize;
  uint mCurrentRead;
  rstl::vector< SGraphicsLoadBuffer > mVertexBuffers;
  rstl::vector< SGraphicsLoadBuffer > mIndexBuffers;
  rstl::growable_reserved_vector< NDecompressionManager::THandle, 16, TAllocator > mDecompressions;
  CObjectTag mTag;
  rstl::vector< rstl::ncrc_ptr< IGraphicsPoolAlloc > > mVertexMemory; // of the graphics card, where the buffers are
  rstl::vector< rstl::ncrc_ptr< IGraphicsPoolAlloc > > mIndexMemory;
};
CHECK_SIZEOF(SGraphicsModelLoadData, 0x128);

// The kinds of models differ in what is made of the file in the end.
class CGraphicsBaseModelLoadContext : public CGraphicsLoadContext {
public:
  CGraphicsBaseModelLoadContext();
  ~CGraphicsBaseModelLoadContext() override;
  EResult FinishResource_GraphicsThread(const rstl::optional_object< float >& seconds) override;
  EResult DestroyObject_GraphicsThread(IObj* object, const rstl::optional_object< float >& seconds) override;
  EResult DestroyObject_AnyThread(IObj* object) override;
  virtual CFactoryFnReturn BuildFactoryReturn() = 0;
  virtual void AllocateResources_AnyThread();
  // Whether it worked.
  virtual bool FinishModel_AnyThread(CInputStream& in, const CObjectId& requester) = 0;

  bool FinishResource_AnyThread();

  int mStoreId;
  SGraphicsModelLoadData mLoad;
};
CHECK_SIZEOF(CGraphicsBaseModelLoadContext, 0x138);
CHECK_OFFSETOF(CGraphicsBaseModelLoadContext, mLoad, 0x10);

class CGraphicsModelLoadContext : public CGraphicsBaseModelLoadContext {
public:
  CGraphicsModelLoadContext();
  ~CGraphicsModelLoadContext() override;
  CFactoryFnReturn BuildFactoryReturn() override;
  bool FinishModel_AnyThread(CInputStream& in, const CObjectId& requester) override;

private:
  rstl::single_ptr< CRenderModel > mModel;
};
CHECK_SIZEOF(CGraphicsModelLoadContext, 0x140);

class CGraphicsSkinnedModelLoadContext : public CGraphicsBaseModelLoadContext {
public:
  CGraphicsSkinnedModelLoadContext();
  ~CGraphicsSkinnedModelLoadContext() override;
  CFactoryFnReturn BuildFactoryReturn() override;
  bool FinishModel_AnyThread(CInputStream& in, const CObjectId& requester) override;

private:
  rstl::single_ptr< CRenderSkinnedModel > mModel;
};
CHECK_SIZEOF(CGraphicsSkinnedModelLoadContext, 0x140);

class CGraphicsWorldModelLoadContext : public CGraphicsBaseModelLoadContext {
public:
  CGraphicsWorldModelLoadContext();
  ~CGraphicsWorldModelLoadContext() override;
  CFactoryFnReturn BuildFactoryReturn() override;
  bool FinishModel_AnyThread(CInputStream& in, const CObjectId& requester) override;

private:
  rstl::single_ptr< CRenderWorldModel > mModel;
};
CHECK_SIZEOF(CGraphicsWorldModelLoadContext, 0x140);
