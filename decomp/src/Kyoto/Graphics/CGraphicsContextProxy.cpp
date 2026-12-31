#include "Kyoto/Graphics/CGraphicsContextProxy.hpp"

#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"

CGraphicsContextProxy::CGraphicsContextProxy(const rstl::ncrc_ptr< IGraphicsContext >& context)
: mContext(context), mStatusFlags(0) {
  CGraphicsThreadProxy::CreateContext(mContext);
  CGraphicsThreadProxy::SetContextStatus(mContext, mStatusFlags);
}

CGraphicsContextProxy::~CGraphicsContextProxy() {
  CGraphicsThreadProxy::SetContextStatus(mContext, 0);
  CGraphicsThreadProxy::DeleteContext(mContext);
}

void CGraphicsContextProxy::Bind() { CGraphicsThreadProxy::UseContext(mContext); }

void CGraphicsContextProxy::Resize(const CAABox2i& bounds) { CGraphicsThreadProxy::ResizeContext(mContext, bounds); }

uint CGraphicsContextProxy::GetStatusFlags() const { return mStatusFlags; }

void CGraphicsContextProxy::SetStatusFlags(uint flags) {
  if (mStatusFlags != flags) {
    mStatusFlags = flags;
    CGraphicsThreadProxy::SetContextStatus(mContext, flags);
  }
}

bool CGraphicsContextProxy::IsEnabled() const { return (mStatusFlags & kSF_Enabled) != 0; }

void CGraphicsContextProxy::SetEnabled(bool enabled) { SetStatusMask(kSF_Enabled, enabled); }

void CGraphicsContextProxy::SetStatusMask(uint mask, bool on) {
  SetStatusFlags(on ? mStatusFlags | mask : mStatusFlags & ~mask);
}

bool CGraphicsContextProxy::IsUpdating() const { return (mStatusFlags & kSF_Updating) != 0; }

void CGraphicsContextProxy::SetUpdating(bool updating) { SetStatusMask(kSF_Updating, updating); }
