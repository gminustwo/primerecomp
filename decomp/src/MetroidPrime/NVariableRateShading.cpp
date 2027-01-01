#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CRenderTargetStack.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/NVariableRateShading.hpp"
#include "rstl/ncrc_ptr.hpp"

// What the game's jobs do with it: all of the picture or only what is transparent.
namespace NVariableRateShading {

void init_frame_for_content_option(SData& data, CGraphicsDeviceContext& context, CRenderTargetStack& targets,
                                   NRenderDebugDefaults::EVariableRateShadingContent content) {
  switch (content) {
  case NRenderDebugDefaults::kVRC_Transparent: {
    rstl::ncrc_ptr< CGraphicsFrameBufferToken > target;
    init_for_frame(data, context, targets.Top(), true, &target);
    targets.Push(target);
    break;
  }
  case NRenderDebugDefaults::kVRC_All: {
    rstl::ncrc_ptr< CGraphicsFrameBufferToken > target;
    init_for_frame(data, context, targets.Top(), false, &target);
    targets.Push(target);
    break;
  }
  default:
    break;
  }
}

void finalize_frame_and_pop_rt_stack(SData& data, CGraphicsDeviceContext& context, CRenderTargetStack& targets) {
  targets.Pop();
  finalize_for_frame(data, context, &targets.Top());
}

} // namespace NVariableRateShading
