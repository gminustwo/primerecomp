#pragma once

#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "types.h"

namespace NCustomRender {
class CHUDParticleRenderCommandMP1;
class CNormalParticleRenderCommandMP1;
class CThermalParticleRenderCommandMP1;
} // namespace NCustomRender

// Draws one effect's particles in Prime 1: only when a command says so, and also for the thermal visor and the HUD.
class CParticleSceneNodeMP1 final : public CParticleSceneNode {
public:
  CParticleSceneNodeMP1(CScene& scene, TNodeId id, const CParticleSceneNodeCreateData& createData,
                        const rstl::ncrc_ptr< CParticleSceneNodeData >& data);
  ~CParticleSceneNodeMP1() override;

  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderUnsortedCustom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                            const IRenderSceneNodeCustomData* data) const override;
  void RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                               CSceneRenderContext& renderContext,
                               const IRenderSceneNodeCustomData* data) const override;

  void RenderUnsortedNormal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                            const NCustomRender::CNormalParticleRenderCommandMP1& command) const;
  void RenderUnsortedThermal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                             const NCustomRender::CThermalParticleRenderCommandMP1& command) const;
  void RenderSortedNormal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                          const NCustomRender::CNormalParticleRenderCommandMP1& command) const;
  void RenderSortedThermal(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           const NCustomRender::CThermalParticleRenderCommandMP1& command) const;
  void RenderSortedHUD(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                       const NCustomRender::CHUDParticleRenderCommandMP1& command) const;
};
