#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAmbientSourceMaterialData;
class CCameraSceneNode;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;

namespace NGBuffer {
struct STextures;
}

// The first light that is gathered: what comes from everywhere.
class CRenderPass_Deferred_Ambient {
public:
  CRenderPass_Deferred_Ambient();
  ~CRenderPass_Deferred_Ambient();

  void RenderBasePass(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                      const NGBuffer::STextures& textures, const CCameraSceneNode& camera,
                      CAmbientSourceMaterialData& ambient) const;

private:
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
};
CHECK_SIZEOF(CRenderPass_Deferred_Ambient, 8);
