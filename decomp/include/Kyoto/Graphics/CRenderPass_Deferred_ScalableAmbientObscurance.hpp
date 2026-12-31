#pragma once

#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
struct SSSAOData;

namespace NGBuffer {
struct STextures;
}

// Darkens corners, at half the size of the picture. The names of the fields and of the private functions are guesses.
class CRenderPass_Deferred_ScalableAmbientObscurance {
public:
  CRenderPass_Deferred_ScalableAmbientObscurance();
  ~CRenderPass_Deferred_ScalableAmbientObscurance();

  void Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, const SSSAOData& data,
              const CCameraSceneNode& camera, const NGBuffer::STextures& textures) const;

private:
  typedef rstl::ncrc_ptr< CGraphicsFrameBufferToken > TFrameBuffer;

  inline void BuildFrameBuffers(uint width, uint height) const;
  inline void BuildBlurFrameBuffers(uint width, uint height) const;
  inline void DownsampleCameraZ(CGraphicsDeviceContext& context, uint mip) const;

  rstl::single_ptr< CMaterialInstanceData > mCameraZMaterial;
  rstl::single_ptr< CMaterialInstanceData > mDownsampleMaterial;
  rstl::single_ptr< CMaterialInstanceData > mObscuranceMaterial;
  rstl::single_ptr< CMaterialInstanceData > mBlurAcrossMaterial;
  rstl::single_ptr< CMaterialInstanceData > mBlurDownMaterial;
  rstl::single_ptr< CMaterialInstanceData > mApplyMaterial;
  mutable TFrameBuffer mObscurance;
  mutable TFrameBuffer mBlurDown;
  mutable TFrameBuffer mBlurAcross;
  mutable rstl::ncrc_ptr< CGraphicsTextureToken > mCameraZ;
  mutable rstl::vector< TFrameBuffer > mCameraZMips;
};
CHECK_SIZEOF(CRenderPass_Deferred_ScalableAmbientObscurance, 0x80);
