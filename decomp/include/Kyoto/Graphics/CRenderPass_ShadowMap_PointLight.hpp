#pragma once

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CCameraSceneNode;
class CGraphicsDeviceContext;
class CLightSceneNode;
class CScene;
class CSceneRenderContext;
class CSceneRenderQueryResult;
struct SPointShadowMapData;

// Draws what a point light sees, to know what lies in its shadow. Null when nothing does.
class CRenderPass_ShadowMap_PointLight {
public:
  CRenderPass_ShadowMap_PointLight();
  ~CRenderPass_ShadowMap_PointLight();

  rstl::auto_ptr< CShadowMaterialData > Render(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                               CScene& scene, const CLightSceneNode& light,
                                               const SPointShadowMapData& data, const CCameraSceneNode& camera,
                                               const CSceneRenderQueryResult& nodes) const;
  rstl::auto_ptr< CShadowMaterialData > Render(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                               const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, CScene& scene,
                                               const CLightSceneNode& light, const SPointShadowMapData& data,
                                               const CCameraSceneNode& camera,
                                               const CSceneRenderQueryResult& nodes) const;
};
