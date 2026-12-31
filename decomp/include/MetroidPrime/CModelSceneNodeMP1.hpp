#pragma once

#include "Kyoto/Graphics/CModelSceneNode.hpp"
#include "Kyoto/Materials/CHeightfieldMaterialData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CModelFlagsMPT;
class CModelRenderableDrawContext;
class CScene;
class CSceneNodeMsg;
class CSceneRenderBins;
class CSceneRenderContext;
class IRenderSceneNodeCustomData;
struct SModelGroundConformingParams;

namespace NCustomRender {
class CCameraCommandMP1;
class CNormalModelRenderCommandMP1;
class CNormalModelRenderProjCommandMP1;
class CRenderMaterialOverrideCommand;
class CShadowMapCommand;
class CSilhouetteRenderCommandMP1;
class CThermalInstancesModelRenderCommandMP1;
class CThermalModelRenderCommandMP1;
class CXRayModelRenderCommandMP1;
class CZFirstAlphaAdditiveRenderCommandMP1;
} // namespace NCustomRender

// A model of Prime 1's in a scene: how the visors, the shadows and the effects draw it. The names of the fields are
// guesses.
class CModelSceneNodeMP1 final : public CModelSceneNode {
public:
  enum EMeshType : int { kMT_Unsorted, kMT_Sorted }; // the names are guesses

  CModelSceneNodeMP1(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                     const rstl::ncrc_ptr< CModelSceneNodeData >& data);
  ~CModelSceneNodeMP1() override;
  void HandleMsg(CScene& scene, const CSceneNodeMsg& msg) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void PreRenderForContextCustom(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                 IRenderSceneNodeCustomData* data, CSceneRenderBins& bins) override;
  void PreRenderForContextCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                           const CSceneRenderContext& renderContext, IRenderSceneNodeCustomData* data,
                                           CSceneRenderBins& bins) override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  void RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                               const IRenderSceneNodeCustomData* data) const override;

  static CSceneNodeMsg BuildSetGroundConformingParams(const SModelGroundConformingParams& params);
  void InitHeightfieldData(const SModelGroundConformingParams& params);
  void UpdateAllowCustomInstancing();
  void PickLodLevel(const CSceneRenderContext& renderContext);
  void RenderCmdCamera(CGraphicsDeviceContext& context, const NCustomRender::CCameraCommandMP1& command) const;
  void RenderUnsortedNormal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                            const NCustomRender::CNormalModelRenderCommandMP1& command) const;
  void RenderUnsortedNormalWithProj(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                    const NCustomRender::CNormalModelRenderProjCommandMP1& command) const;
  void RenderThermal(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                     const NCustomRender::CThermalModelRenderCommandMP1& command, EMeshType type) const;
  void RenderThermalInstances(const CScene& scene, CGraphicsDeviceContext& context,
                              const CSceneRenderContext& renderContext,
                              const NCustomRender::CThermalInstancesModelRenderCommandMP1& command) const;
  void RenderZFirstAlphaAdditive(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                 const NCustomRender::CZFirstAlphaAdditiveRenderCommandMP1& command) const;
  void RenderMaterialOverride(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                              const NCustomRender::CRenderMaterialOverrideCommand& command, EMeshType type) const;
  void RenderShadowMap(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                       const NCustomRender::CShadowMapCommand& command, EMeshType type) const;
  void RenderSilhouette(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                        const NCustomRender::CSilhouetteRenderCommandMP1& command) const;
  void RenderSortedNormal(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                          const NCustomRender::CNormalModelRenderCommandMP1& command) const;
  void RenderSortedNormalWithProj(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                  const NCustomRender::CNormalModelRenderProjCommandMP1& command) const;
  void RenderXRay(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                  const NCustomRender::CXRayModelRenderCommandMP1& command) const;
  void RenderMeshesByType(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext, uint lod,
                          EMeshType type) const;
  void RenderMeshGroupStateFromFlags(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                     EMeshGroup group, const CModelFlagsMPT& flags) const;

protected:
  struct SHeightfieldMtrlData {
    inline SHeightfieldMtrlData(EMaterialDataId id);

    TMaterialInstanceData_TypedSingle< CHeightfieldMaterialData > mData;
    rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialTextureTokenData > > mTexture;
  };
  CHECK_SIZEOF(SHeightfieldMtrlData, 0x108);

  inline void AppendHeightfieldData(CMaterialInstance& instance) const;

  bool mThermalMaskChecked;
  bool mHasThermalMask;        // its materials say how hot they look
  bool mAllowCustomInstancing; // without a heightfield only
  uchar mLod;                  // in this picture
  rstl::single_ptr< SHeightfieldMtrlData > mHeightfieldData;
};
CHECK_SIZEOF(CModelSceneNodeMP1, 0x2f8);
