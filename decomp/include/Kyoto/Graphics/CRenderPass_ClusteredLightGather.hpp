#pragma once

#include "Kyoto/Graphics/CClusteredData.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCameraSceneNode;
class CClusteredCullMaterialData;
class CGraphicsDeviceContext;
class CLightGatherBin;
class CMaterialInstance;
class CMaterialInstanceData;
class CRenderPass_ShadowMap_PointLight;
class CRenderPass_ShadowMap_SpotLight;
class CScene;
class CSceneRenderContext;
class CSceneRenderQueryResult;
class CVector2i;
class CVector3f;

namespace NGBuffer {
struct STextures;
}

// Finds which lights reach which part of the view, in all three dimensions. The names of the fields are guesses.
class CRenderPass_ClusteredLightGather {
public:
  CRenderPass_ClusteredLightGather();
  ~CRenderPass_ClusteredLightGather();

  // Null when there are no lights.
  rstl::auto_ptr< CClusteredData >
  BuildClusteredData(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                     const CCameraSceneNode& camera, const CVector2i& viewport, const CSceneRenderQueryResult& nodes,
                     const CRenderPass_ShadowMap_SpotLight& spotPass, const CRenderPass_ShadowMap_PointLight& pointPass,
                     CLightGatherBin& lights) const;
  static void ApplyToLightBuffers(CGraphicsDeviceContext& context, const CCameraSceneNode& camera,
                                  CGraphicsFrameBufferToken& target, const NGBuffer::STextures& textures,
                                  CMaterialInstanceData& lighting);

  // Lights that find no place in the clusters stay in the list. The name is a guess.
  inline void SetKeepsOverflow(bool keep) { x520_ = !keep; }

private:
  typedef rstl::vector< CPlane > TPlanes;
  typedef rstl::vector< const CLightSceneNode* > TLightNodes;

  struct SCullingPlanes {
    TPlanes mX;
    TPlanes mY;
    TPlanes mZ;
  };
  class CClusterContext {
  public:
    inline CClusterContext() : mScreenScale(0.0f, 0.0f), mDepthRange(0.0f) {}

    SCullingPlanes mPlanes;
    CVector2f mScreenScale; // the clusters' part of the picture; the last ones reach beyond it
    float mDepthRange;
    rstl::vector< float > mDepths;
    rstl::auto_ptr< CClusteredData > mData;
  };
  CHECK_SIZEOF(CClusterContext, 0x60);
  struct SClusterBufferMapping {
    SClusterBufferMapping(void* data, uint size, uint rowPitch, uint slicePitch);

    rstl::memory_array< uint > mData;
    uint mWidth;
    uint mRowPitch; // both in words
    uint mSlicePitch;
  };
  struct SClusterBitsTexture {
    SClusterBitsTexture();

    CScalableRenderTargetTexture mScalable;
    rstl::ncrc_ptr< CGraphicsTextureToken > mTexture;
  };
  CHECK_SIZEOF(SClusterBitsTexture, 0x288);

  void SetupClusterContextBase(CClusterContext& clusters, const CCameraSceneNode& camera,
                               const CVector2i& viewport) const;
  void SetupClusterContextResources(CClusterContext& clusters, NRenderDebugDefaults::EClusteredCullMethod method) const;
  void SetupClusterTexture(CClusterContext& clusters, NClusteredLighting::ELightGroup group) const;
  void ComputeCullingPlanes(SCullingPlanes& planes, const CClusterContext& clusters,
                            const CCameraSceneNode& camera) const;
  void ComputeScreenPlanes(TPlanes& planes, uint count, float scale, const CVector3f& nearStart,
                           const CVector3f& nearEnd, const CVector3f& nearStart2, const CVector3f& nearEnd2,
                           const CVector3f& farStart, const CVector3f& farEnd) const;
  void ComputeDepthPlanes(TPlanes& planes, const CClusterContext& clusters, const CPlane& near) const;
  bool GenerateSpotShadowMapData(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, CScene& scene,
                                 const CCameraSceneNode& camera, const CSceneRenderQueryResult& nodes,
                                 const CRenderPass_ShadowMap_SpotLight& pass, CLightGatherBin& lights,
                                 CClusteredData& data) const;
  bool GeneratePointShadowMapData(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, CScene& scene,
                                  const CCameraSceneNode& camera, const CSceneRenderQueryResult& nodes,
                                  const CRenderPass_ShadowMap_PointLight& pass, CLightGatherBin& lights,
                                  CClusteredData& data) const;
  void CullLightsGPU(CGraphicsDeviceContext& context, const CClusterContext& clusters, bool shadowMapped) const;
  void CullLightsGPUByType(CGraphicsDeviceContext& context, const CClusterContext& clusters,
                           CMaterialInstanceData& material, CClusteredCullMaterialData& cullData,
                           const TLightNodes& lights0, const TLightNodes& lights1,
                           NClusteredLighting::ELightGroup group) const;
  static void RenderToLightBuffers(CGraphicsDeviceContext& context, const CCameraSceneNode& camera,
                                   const CMaterialInstance& material, CGraphicsFrameBufferToken& target);

  mutable SClusterBitsTexture mLightMasks[NClusteredLighting::kLG_Count];
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
  bool x520_;
};
CHECK_SIZEOF(CRenderPass_ClusteredLightGather, 0x528);
