#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "MetroidPrime/CSpaceWarpSceneNodeMPTProxy.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CVector2f;

// Draws what is behind a place once more, bent by a texture. The names of the fields are guesses.
class CSpaceWarpSceneNodeMPT final : public CRenderSceneNode {
public:
  CSpaceWarpSceneNodeMPT(TNodeId id, const CSpaceWarpSceneNodeMPTCreateData& createData,
                         const rstl::ncrc_ptr< CSpaceWarpSceneNodeMPTData >& data);
  ~CSpaceWarpSceneNodeMPT() override;
  void RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                               CSceneRenderContext& renderContext,
                               const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

private:
  rstl::ncrc_ptr< CGraphicsTextureToken > BuildWarpTexture();
  void InitVertexBuffer();
  bool BuildRenderQuad(CGraphicsDeviceContext& context, const CVector2f& min, const CVector2f& max,
                       const CVector2f& minUv, const CVector2f& maxUv) const;

  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer;
  rstl::ncrc_ptr< CGraphicsTextureToken > mWarpTexture;
};
CHECK_SIZEOF(CSpaceWarpSceneNodeMPT, 0x60);
