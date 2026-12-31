#include "Kyoto/Graphics/NRenderColorAccessibility.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NColorAccessibilityProduction.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialColorAccessibility.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"

namespace NRenderColorAccessibility {

static EColorBlindRenderState sRenderState = kCBR_On;

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;

static inline CGraphicsFrameBufferToken* get_target(EFrameBufferTarget target) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext(); // asked for whatever the target is
  switch (target) {
  case kFBT_Bound:
    return context.GetBoundFrameBuffer();
  case kFBT_Main:
    return NRenderTargets::get_main_frame_buffer().get();
  case kFBT_Content:
    return NRenderTargets::get_content_frame_buffer().get();
  default:
    return nullptr;
  }
}

// A picture of the same size and format for a while.
static inline TTexture copy_color(CGraphicsFrameBufferToken& target) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  const TTexture color = target.GetColorAttachment(0);
  const STextureUsageInfo usage(0, ETextureFilter(0), kTW_Wrap, kTW_Wrap, kTW_Wrap, kTB_None); // the game makes it for nobody, too
  TTexture copy;
  copy = NRenderTargets::alloc_target_texture_2D(NRenderTargets::SAllocRequest(
      NRenderTargets::SAllocDim::FullResolution(1), NRenderTargets::SAllocDim(color->GetWidth(), color->GetHeight(), 1),
      color->GetFormat(), ETextureFilter(0), NRenderTargets::kAR_1));
  context.CopyTexture(*color, 0, 0, *copy, 0, 0);
  return copy;
}

void set_color_blind_render_state(EColorBlindRenderState state) { sRenderState = state; }

bool is_color_blind_render_active() { return sRenderState == kCBR_On; }

void apply_color_blind_lut(EColorBlindRenderMode mode, EFrameBufferTarget target) {
  if (!is_color_blind_render_active() || !NColorAccessibilityProduction::is_color_blind_lut_valid()) {
    return;
  }
  if (mode != kCRM_Always && (mode != kCRM_IfColorBlind || NColorAccessibilityProduction::get_color_blind_type() ==
                                                               NColorAccessibilityProduction::kCBT_None)) {
    return;
  }
  CGraphicsFrameBufferToken* const frameBuffer = get_target(target);
  if (frameBuffer == nullptr) {
    return;
  }
  const TTexture source = copy_color(*frameBuffer);
  if (source.get() == nullptr) {
    return;
  }
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  CGraphicsFrameBufferToken* const bound = context.GetBoundFrameBuffer();
  const CGraphicsState state = context.GetBoundState();
  const CGraphicsTransformCache transforms = context.TransformCache();
  const rstl::single_ptr< CMaterialInstanceData > material =
      NMaterialColorAccessibility::build_apply_color_lut_instance(source,
                                                                  NColorAccessibilityProduction::get_color_blind_LUT());
  CRender2D::BindState(context, EBlendMode(2));
  CRender2D::SetupTransforms(context.TransformCache());
  CRender2D::DrawFullTarget_Untransformed(context, *frameBuffer, *material);
  context.TransformCache() = transforms;
  context.BindState(state);
  if (bound != nullptr) {
    context.BindFrameBuffer(*bound);
  }
}

CScopedColorBlindRenderState::CScopedColorBlindRenderState(EColorBlindRenderState state) : mPrevious(sRenderState) {
  sRenderState = state;
}

CScopedColorBlindRenderState::~CScopedColorBlindRenderState() { sRenderState = mPrevious; }

} // namespace NRenderColorAccessibility
