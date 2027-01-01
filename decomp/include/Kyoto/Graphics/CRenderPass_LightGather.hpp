#pragma once

#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsOcclusionQueryToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CLightGatherBin.hpp"
#include "Kyoto/Graphics/CLightGatherLightingData.hpp"
#include "Kyoto/Graphics/CRenderPass_ClusteredLightGather.hpp"
#include "Kyoto/Graphics/CRenderPass_ShadowMap_DirectionalLight.hpp"
#include "Kyoto/Graphics/CRenderPass_ShadowMap_PointLight.hpp"
#include "Kyoto/Graphics/CRenderPass_ShadowMap_SpotLight.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAmbientSourceMaterialData;
class CCameraSceneNode;
class CClusteredLightingMaterialData;
class CDirectionalLightingMaterialData;
class CGraphicsDeviceContext;
class CLightPrePassLightingData;
class CScene;
class CSceneRenderContext;
class CSceneRenderQueryResult;

// Finds the lights a camera's picture needs, draws their shadow maps and makes the data the materials light with. The
// names of the fields are guesses.
class CRenderPass_LightGather {
public:
  enum EGatherMode : uchar { kGM_All, kGM_Baked, kGM_NotBaked, kGM_Count }; // the same as ELightGatherBinFilter
  enum EAllowLightPrePassOverflow : int { kALP_No, kALP_Yes };

  CRenderPass_LightGather();
  ~CRenderPass_LightGather();

  void SetGatherMode(EGatherMode mode);
  void SetLightTileCount(const CVector2i& count);
  void SetEnableLightQueries(bool enable);
  void SetShadowCasterFilter(const CDrawFilter& filter);

  CLightGatherLightingData Build(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                                 const CCameraSceneNode& camera, const CVector2i& viewport,
                                 const rstl::ncrc_ptr< CGraphicsTextureToken >& depth,
                                 EAllowLightPrePassOverflow overflow);

private:
  static const uint kMaxDirectionalLights = 2; // without shadow maps

  rstl::auto_ptr< CAmbientSourceMaterialData > BuildAmbientSourceMaterialData(const CScene& scene,
                                                                              const CCameraSceneNode& camera) const;
  void BuildLightGatherBin(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                           const CCameraSceneNode& camera, const rstl::ncrc_ptr< CGraphicsTextureToken >& depth,
                           CLightGatherBin& lights, CSceneRenderQueryResult& casters);
  rstl::auto_ptr< CClusteredLightingMaterialData >
  BuildClusteredLightMaterialData(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                                  const CCameraSceneNode& camera, const CVector2i& viewport, CLightGatherBin& lights,
                                  const CSceneRenderQueryResult& casters) const;
  rstl::auto_ptr< CDirectionalLightingMaterialData >
  BuildDirectionalLightingMaterialData(CGraphicsDeviceContext& context, CScene& scene,
                                       CSceneRenderContext& renderContext, const CCameraSceneNode& camera,
                                       CLightGatherBin& lights, const CSceneRenderQueryResult& casters) const;
  rstl::auto_ptr< CLightPrePassLightingData >
  BuildLightPrePassLightingData(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                                const CCameraSceneNode& camera, CLightGatherBin& lights,
                                const CSceneRenderQueryResult& casters) const;

  EGatherMode mGatherMode;
  CVector2i mLightTileCount;
  bool mLightQueries;
  CRenderPass_ClusteredLightGather mClusteredLightGather;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
  CDrawFilter mShadowCasterFilter;
  CRenderPass_ShadowMap_SpotLight mSpotShadowMap;
  CRenderPass_ShadowMap_PointLight mPointShadowMap;
  CRenderPass_ShadowMap_DirectionalLight mDirectionalShadowMap;
  rstl::vector< SLightQueryResult > mQueryResults;
  rstl::vector< rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > > mQueries;
};
CHECK_SIZEOF(CRenderPass_LightGather, 0x570);
