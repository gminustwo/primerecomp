#pragma once

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CLightShaftsContextSceneNode;

// Draws what shines through where nothing is in front of it, then smears that away from the light. The names of the
// fields are guesses.
class CRenderPass_LightShafts {
public:
  CRenderPass_LightShafts();
  ~CRenderPass_LightShafts();

  // False when there was no memory for it.
  bool Render(CGraphicsDeviceContext& context, const CCameraSceneNode& camera,
              const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target,
              const rstl::memory_array< const CLightShaftsContextSceneNode* >& nodes);

private:
  struct SFrameContext {
    rstl::ncrc_ptr< CGraphicsFrameBufferToken > mMask;
    rstl::ncrc_ptr< CGraphicsFrameBufferToken > mRays[2]; // drawn from one into the other and back
  };
  CHECK_SIZEOF(SFrameContext, 0x30);

  bool InitFrameContext(SFrameContext& frame, const rstl::ncrc_ptr< CGraphicsTextureToken >& depth, int reduction);

  rstl::single_ptr< CMaterialInstanceData > mBlurReduce2x;
  rstl::single_ptr< CMaterialInstanceData > mBlurReduce4x;
  rstl::single_ptr< CMaterialInstanceData > mLightRayExpand;
  rstl::single_ptr< CMaterialInstanceData > mComposite;
};
CHECK_SIZEOF(CRenderPass_LightShafts, 0x20);
