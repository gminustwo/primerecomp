#pragma once

#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/SRenderPass_Deferred_LightTile.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CLightSceneNode;

namespace NGBuffer {
struct STextures;
}

// Divides the picture into tiles and draws each with the lights that reach it. The names of the fields are guesses.
class CRenderPass_TiledLightGather {
public:
  typedef rstl::vector< SRenderPass_Deferred_LightTile > TLightTiles;

  CRenderPass_TiledLightGather();
  ~CRenderPass_TiledLightGather();

  static TLightTiles BuildTiledData(const CVector2i& tileCount, const CCameraSceneNode& camera,
                                    const rstl::vector< const CLightSceneNode* >& lights);
  void ApplyToLightBuffers(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                           const NGBuffer::STextures& textures, const CCameraSceneNode& camera,
                           const CVector2i& tileCount, const TLightTiles& tiles) const;

private:
  mutable CVector2i mTileCount; // that the buffers are for
  mutable rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer;
  mutable rstl::ncrc_ptr< CGraphicsIndexBufferToken > mIndexBuffer;
};
CHECK_SIZEOF(CRenderPass_TiledLightGather, 0x28);
