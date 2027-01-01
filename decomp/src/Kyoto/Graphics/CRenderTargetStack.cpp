#include "Kyoto/Graphics/CRenderTargetStack.hpp"

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/NVariableRateShading.hpp"

void CRenderTargetStack::Push(const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target) { mTargets.push_back(target); }

bool CRenderTargetStack::IsEmpty() const { return mTargets.empty(); }

rstl::ncrc_ptr< CGraphicsFrameBufferToken >& CRenderTargetStack::Top() { return mTargets.back(); }

CVector2i CRenderTargetStack::GetTopEffectiveResolution() const {
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& top = mTargets.back();
  if (NVariableRateShading::is_vrs_buffer(*top)) {
    return CVector2i(top->GetWidth() * 2, top->GetHeight() * 2);
  }
  const CAABox2i& viewport = top->GetViewport();
  return CVector2i(viewport.GetWidth(), viewport.GetHeight());
}

CAABox2i CRenderTargetStack::GetTopEffectiveViewport() const {
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& top = mTargets.back();
  const CVector2i size = NVariableRateShading::is_vrs_buffer(*top)
                             ? NVariableRateShading::get_effective_resolution(*top)
                             : top->GetViewportDimensions();
  return CAABox2i(CVector2i::skZeroVector, size);
}

rstl::ncrc_ptr< CGraphicsFrameBufferToken > CRenderTargetStack::Pop() {
  const rstl::ncrc_ptr< CGraphicsFrameBufferToken > top = mTargets.back();
  mTargets.pop_back();
  return top;
}
