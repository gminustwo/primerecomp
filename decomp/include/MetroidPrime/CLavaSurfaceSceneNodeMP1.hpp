#pragma once

#include "Kyoto/Graphics/CLavaSurfaceSceneNode.hpp"
#include "types.h"

namespace NCustomRender {
class CNormalLavaRenderCommandMP1;
class CThermalLavaRenderCommandMP1;
} // namespace NCustomRender

// The surface of lava, drawn by the game's commands only.
class CLavaSurfaceSceneNodeMP1 final : public CLavaSurfaceSceneNode {
public:
  CLavaSurfaceSceneNodeMP1(CScene& scene, TNodeId id, const CLavaSurfaceSceneNodeCreateData& createData,
                           const rstl::ncrc_ptr< CLavaSurfaceSceneNodeData >& data);
  ~CLavaSurfaceSceneNodeMP1() override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;

private:
  void RenderNormal(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                    const NCustomRender::CNormalLavaRenderCommandMP1& command) const;
  void RenderThermal(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                     const NCustomRender::CThermalLavaRenderCommandMP1& command) const;
};
CHECK_SIZEOF(CLavaSurfaceSceneNodeMP1, 0x5c8);
