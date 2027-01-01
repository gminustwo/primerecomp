#include "Kyoto/Graphics/CGraphicsModelLoadContext.hpp"

#include "Kyoto/Graphics/CGraphicsModelLoadUtil.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

SGraphicsModelLoadData::SGraphicsModelLoadData() : mReadAlignment(1), mHeadSize(0), mCurrentRead(0) {}

SGraphicsModelLoadData::~SGraphicsModelLoadData() {}

CGraphicsBaseModelLoadContext::CGraphicsBaseModelLoadContext() : mStoreId(0) {}

CGraphicsBaseModelLoadContext::~CGraphicsBaseModelLoadContext() {}

void CGraphicsBaseModelLoadContext::AllocateResources_AnyThread() { CGraphicsModelLoadUtil::AllocateResources(mLoad); }

bool CGraphicsBaseModelLoadContext::FinishResource_AnyThread() {
  CMemoryInStream in(mLoad.mHead.get(), mLoad.mHeadSize);
  const bool good = FinishModel_AnyThread(in, mLoad.mTag.GetRequester());
  CGraphicsModelLoadUtil::CleanupResources(mLoad);
  return good;
}

CGraphicsLoadContext::EResult
CGraphicsBaseModelLoadContext::FinishResource_GraphicsThread(const rstl::optional_object< float >&) {
  return kR_Done;
}

CGraphicsLoadContext::EResult
CGraphicsBaseModelLoadContext::DestroyObject_GraphicsThread(IObj*, const rstl::optional_object< float >&) {
  return kR_Failed;
}

CGraphicsLoadContext::EResult CGraphicsBaseModelLoadContext::DestroyObject_AnyThread(IObj* object) {
  delete object;
  return kR_Done;
}
