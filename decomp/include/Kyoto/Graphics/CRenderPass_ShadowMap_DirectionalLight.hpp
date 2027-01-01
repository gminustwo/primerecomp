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
struct SDirectionalShadowMapData;

// Draws what a directional light sees, once for each part of the depth. Null when nothing lies in its shadow.
class CRenderPass_ShadowMap_DirectionalLight {
public:
  CRenderPass_ShadowMap_DirectionalLight();
  ~CRenderPass_ShadowMap_DirectionalLight();

  rstl::auto_ptr< CShadowMaterialData > Render(CGraphicsDeviceContext& context, CScene& scene,
                                               CSceneRenderContext& renderContext, const CLightSceneNode& light,
                                               const SDirectionalShadowMapData& data, const CCameraSceneNode& camera,
                                               const CSceneRenderQueryResult& nodes) const;
  rstl::auto_ptr< CShadowMaterialData > Render(CGraphicsDeviceContext& context,
                                               const rstl::ncrc_ptr< CGraphicsTextureToken >& texture, CScene& scene,
                                               CSceneRenderContext& renderContext, const CLightSceneNode& light,
                                               const SDirectionalShadowMapData& data, const CCameraSceneNode& camera,
                                               const CSceneRenderQueryResult& nodes) const;
};
