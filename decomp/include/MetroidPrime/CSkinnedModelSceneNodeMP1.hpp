#pragma once

#include "Kyoto/Graphics/CSkinnedModelSceneNode.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeDataMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CModelFlagsMPT;
class CModelRenderableDrawContext;
class CScene;
class CSceneNodeMsg;
class CSceneRenderBins;
class CSceneRenderContext;
class IRenderSceneNodeCustomData;
class CModelSurfaceDataTriangleSetMPT;
class CSkinnedModelSurfaceDataMPT;

namespace NCustomRender {
class CAshyModelRenderCommandMP1;
class CCameraCommandMP1;
class CFaceReflectionRenderCommandMP1;
class CGunRenderCommandMP1;
class CIcyModelRenderCommandMP1;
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

// A model with bones of Prime 1's in a scene. The names of the fields are guesses.
class CSkinnedModelSceneNodeMP1 final : public CSkinnedModelSceneNode {
public:
  enum EMeshType : int { kMT_Unsorted, kMT_Sorted };

  CSkinnedModelSceneNodeMP1(CScene& scene, TNodeId id, const CModelSceneNodeCreateData& createData,
                            const rstl::ncrc_ptr< CSkinnedModelSceneNodeDataMP1 >& data);
  ~CSkinnedModelSceneNodeMP1() override;
  void PullTransferData(CScene& scene) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContext(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext) override;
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

  void InitializeSurfaceData();
  void GenerateSurfaceData(CGraphicsDeviceContext& context);
  void PickLodLevel(const CSceneRenderContext& renderContext);
  void RequestLightProbeOverrideIfApplicable(const CSceneRenderContext& renderContext, CSceneRenderBins& bins);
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
  void RenderAshy(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                  const NCustomRender::CAshyModelRenderCommandMP1& command, EMeshType type) const;
  void RenderIcy(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                 const NCustomRender::CIcyModelRenderCommandMP1& command) const;
  void RenderZFirstAlphaAdditive(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                 const NCustomRender::CZFirstAlphaAdditiveRenderCommandMP1& command) const;
  void RenderFaceReflection(const CScene& scene, CGraphicsDeviceContext& context,
                            const CSceneRenderContext& renderContext,
                            const NCustomRender::CFaceReflectionRenderCommandMP1& command) const;
  void RenderMaterialOverride(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                              const NCustomRender::CRenderMaterialOverrideCommand& command, EMeshType type) const;
  void RenderShadowMap(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                       const NCustomRender::CShadowMapCommand& command, EMeshType type) const;
  void RenderGun(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                 const NCustomRender::CGunRenderCommandMP1& command, EMeshType type) const;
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
  bool mThermalMaskChecked;
  bool x311_; // the data's xdc_
  bool mHasThermalMask;
  uchar mLod;
  rstl::optional_object< CVector3f > mProbePosition;
  rstl::ncrc_ptr< CSkinnedModelSurfaceDataMPT > mSurfaceData;
  signed char mSurfaceState; // -1 until it was looked at
  rstl::vector< float > mProbabilities; // for the triangles that are looked up next
  rstl::ncrc_ptr< CModelSurfaceDataTriangleSetMPT > mSurfaceTriangles;
};
CHECK_SIZEOF(CSkinnedModelSceneNodeMP1, 0x360);
