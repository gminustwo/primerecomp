#pragma once

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsTextureToken;
struct SScissorTestState;

// Smooths the edges: first the brightness of each pixel goes to the alpha channel. The names of the fields are guesses.
class CRenderPass_FXAA {
public:
  CRenderPass_FXAA();
  ~CRenderPass_FXAA();

  void Render(CGraphicsDeviceContext& context, NFXAA::EQuality quality, const SScissorTestState& scissor,
              CGraphicsFrameBufferToken& target, const rstl::ncrc_ptr< CGraphicsTextureToken >& luma,
              const rstl::ncrc_ptr< CGraphicsTextureToken >& color);

private:
  void RenderFullscreenForLumaPass(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                   const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
  void RenderFullscreenForMainPass(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                   const SScissorTestState& scissor,
                                   const rstl::ncrc_ptr< CGraphicsTextureToken >& luma,
                                   const rstl::ncrc_ptr< CGraphicsTextureToken >& color);
  void RenderFullscreen(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                        const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, const SScissorTestState& scissor,
                        EBlendMode mode);

  rstl::single_ptr< CMaterialInstanceData > mLumaMaterial;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  rstl::single_ptr< CMaterialInstanceData > mCopyMaterial;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
};
CHECK_SIZEOF(CRenderPass_FXAA, 0x28);
