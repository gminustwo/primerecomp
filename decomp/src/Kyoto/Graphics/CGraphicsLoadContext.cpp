#include "Kyoto/Graphics/CGraphicsLoadContext.hpp"

SGraphicsLoadBuffer::SGraphicsLoadBuffer() : mData(nullptr), mSize(0), mSourceOffset(0), mSourceSize(0) {}

CGraphicsLoadContext::CGraphicsLoadContext() : mStatus(kS_Start) {}

void CGraphicsLoadContext::SetStatus(EStatus status) { __atomic_store_n(&mStatus, status, __ATOMIC_RELEASE); }

bool should_transfer_load_memory_ownership() { return true; }

CGraphicsLoadQueueCommand_FinishResource::CGraphicsLoadQueueCommand_FinishResource(
    const rstl::ncrc_ptr< CGraphicsLoadContext >& context)
: mContext(context) {}

CGraphicsLoadQueueCommand_FinishResource::~CGraphicsLoadQueueCommand_FinishResource() {}

bool CGraphicsLoadQueueCommand_FinishResource::IsReleaseCommand() const { return false; }

bool CGraphicsLoadQueueCommand_FinishResource::Execute(const rstl::optional_object< float >& seconds) {
  switch (mContext->FinishResource_GraphicsThread(seconds)) {
  case CGraphicsLoadContext::kR_NotDone:
    return false;
  case CGraphicsLoadContext::kR_Done:
    mContext->SetStatus(CGraphicsLoadContext::kS_Finished);
    break;
  case CGraphicsLoadContext::kR_Failed:
    mContext->SetStatus(CGraphicsLoadContext::kS_Failed);
    break;
  }
  return true;
}

CGraphicsLoadQueueCommand_ReleaseResource::CGraphicsLoadQueueCommand_ReleaseResource(
    const rstl::ncrc_ptr< CGraphicsLoadContext >& context, IObj* object)
: mContext(context), mObject(object) {}

CGraphicsLoadQueueCommand_ReleaseResource::~CGraphicsLoadQueueCommand_ReleaseResource() {}

bool CGraphicsLoadQueueCommand_ReleaseResource::IsReleaseCommand() const { return false; }

bool CGraphicsLoadQueueCommand_ReleaseResource::Execute(const rstl::optional_object< float >& seconds) {
  if (mContext->DestroyObject_GraphicsThread(mObject, seconds) == CGraphicsLoadContext::kR_Done) {
    mContext->SetStatus(CGraphicsLoadContext::kS_Released);
    mContext = rstl::ncrc_ptr< CGraphicsLoadContext >();
    mObject = nullptr;
    return true;
  }
  return false;
}
