#pragma once

#include "Kyoto/Graphics/CStreamedGeometrySceneNode.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "MetroidPrime/CStreamedGeometryRenderCommandsMPT.hpp"
#include "types.h"

class CStreamedGeometrySceneNodeMPTData final : public CStreamedGeometrySceneNodeData {
public:
  CStreamedGeometrySceneNodeMPTData();

  bool x78_;
};
CHECK_SIZEOF(CStreamedGeometrySceneNodeMPTData, 0x80);

// The game's one: its requests are drawn by commands, and it draws the effects over the whole picture.
class CStreamedGeometrySceneNodeMPT final : public CStreamedGeometrySceneNode {
public:
  CStreamedGeometrySceneNodeMPT(TNodeId id, const CStreamedGeometrySceneNodeCreateData& createData,
                                const rstl::ncrc_ptr< CStreamedGeometrySceneNodeMPTData >& data);
  ~CStreamedGeometrySceneNodeMPT() override;
  void RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                               CSceneRenderContext& renderContext,
                               const IRenderSceneNodeCustomData* data) const override;
  void RenderPrioritySortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                  const CSceneRenderContext& renderContext,
                                  const IRenderSceneNodeCustomData* data) const override;

  const SStreamedGeometryDrawRequest&
  GetCmdDrawRequest(const NCustomRender::CStreamedGeometryPriorityRenderCommandMPT& command) const;
  // With another material than the request's.
  void HandleExternalRequest(CGraphicsDeviceContext& context, const SStreamedGeometryDrawRequest& request,
                             const CMaterialInstance* material) const;

private:
  void RenderNormal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                    const NCustomRender::CStreamedGeometryPriorityRenderCommandMPT& command) const;
  // What has been drawn so far, that many times as large.
  rstl::ncrc_ptr< CGraphicsTextureToken > CopyFrameBuffer(CGraphicsDeviceContext& context, float scale,
                                                          NRenderTargets::EAllocResidence residence) const;
  void RenderFullScreenEffect(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                              const NCustomRender::CStreamedGeometryBlurFrameRenderCommandMPT& command) const;
  void RenderInterference(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                          const NCustomRender::CStreamedGeometryInterferenceRenderCommandMPT& command) const;
  void RenderPlayerDeath(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                         const NCustomRender::CStreamedGeometryPlayerDeathRenderCommandMPT& command) const;
  void RenderBlur(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                  const NCustomRender::CStreamedGeometryBlurFrameRenderCommandMPT& command) const;

  mutable rstl::ncrc_ptr< CGraphicsTextureToken > mFrameBufferTexture; // the captured picture
  bool xb0_;
};
CHECK_SIZEOF(CStreamedGeometrySceneNodeMPT, 0xb8);
