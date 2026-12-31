#include "Kyoto/Graphics/NLightGatherBin.hpp"

#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CLightArrays.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneLightCache.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialSimpleDepth.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "libm.h"
#include "rstl/vector_grow.hpp"

void NLightGatherBin::filter_shadow_caster_nodes(CScene& scene, const CDrawFilter& filter, CLightArrays& lights,
                                                 CLightArrays&, CLightArrays& shadowMapLights,
                                                 CSceneRenderQueryResult& nodes) {
  if (shadowMapLights.HasLights()) {
    CSceneRenderQuery query;
    query.SetDrawFilter(filter);
    scene.ProcessQuery(query, nodes);
    if (nodes.GetNodes().size() == 0) {
      lights.Append(shadowMapLights);
      shadowMapLights.Clear();
    }
  }
}

SLightQueryResult& NLightGatherBin::resolve_light_query_result(TQueryResults& results, SLightQueryResult::TNodeId id) {
  for (int i = 0; i < results.size(); ++i) {
    if (results[i].mId == id) {
      return results[i];
    }
  }
  rstl::make_room(results);
  results.push_back(SLightQueryResult(id));
  return results.back();
}

rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > NLightGatherBin::alloc_occlusion_query(TQueries& queries) {
  for (int i = 0; i < queries.size(); ++i) {
    if (queries[i].GetRefCount() == 1) {
      return queries[i];
    }
  }
  const rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > query = CGraphicsTokenFactory::BuildOccusionQueryToken();
  rstl::make_room(queries);
  queries.push_back(query);
  return query;
}

static inline void ScaleAxes(CTransform4f& xf, float x, float y, float z) {
  xf = CTransform4f(xf.Get(0, 0) * x, xf.Get(0, 1) * y, xf.Get(0, 2) * z, xf.Get(0, 3), xf.Get(1, 0) * x,
                    xf.Get(1, 1) * y, xf.Get(1, 2) * z, xf.Get(1, 3), xf.Get(2, 0) * x, xf.Get(2, 1) * y,
                    xf.Get(2, 2) * z, xf.Get(2, 3));
}

void NLightGatherBin::draw_light_occlusion_query(CGraphicsDeviceContext& context, TQueryResults& results,
                                                 TQueries& queries, const CLightSceneNode& node,
                                                 const CMaterialInstanceData& material) {
  const rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > query = alloc_occlusion_query(queries);
  query->Begin(context);
  const CLight& light = node.GetLight();
  switch (light.GetType()) {
  case kLT_Point: {
    CTransform4f xf(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    const float radius = light.GetInfluenceSphere().GetRadius();
    xf.ScaleBy(radius < 0.005f ? 0.005f : radius);
    xf.SetTranslation(light.GetInfluenceSphere().GetCenter());
    context.TransformCache().BindModelToWorld(xf);
    CGraphicsUtilCache::Get()->DrawApproxSphere_PositionOnly(context, material, kMT_Invalid);
    break;
  }
  case kLT_Spot: {
    const float width = light.GetInfluenceRadius() * tanf(light.GetAngleAttn().mOuter.AsRadians());
    const CVector3f& direction = light.GetDirection();
    CTransform4f xf =
        CTransform4f::MakeRotationsBasedOnDir(CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()));
    xf.SetTranslation(light.GetPosition());
    ScaleAxes(xf, width, width, light.GetInfluenceRadius());
    context.TransformCache().BindModelToWorld(xf);
    CGraphicsUtilCache::Get()->DrawApproxCone_PositionOnly(context, material, kMT_Invalid);
    break;
  }
  default:
    break;
  }
  query->End(context);
  SLightQueryResult& result = resolve_light_query_result(results, node.GetId());
  rstl::make_room(result.mQueries);
  result.mQueries.push_back(query);
}

void NLightGatherBin::draw_light_occlusion_queries(CGraphicsDeviceContext& context, TQueryResults& results,
                                                   TQueries& queries,
                                                   const rstl::vector< rstl::rc_ptr< CLightSceneNode > >& lights,
                                                   const rstl::memory_array< const int >& indices,
                                                   const CMaterialInstanceData& material) {
  const int count = int(indices.size());
  for (int i = 0; i < count; ++i) {
    draw_light_occlusion_query(context, results, queries, *lights[indices[i]], material);
  }
}

static inline void DrawQueries(CGraphicsDeviceContext& context, NLightGatherBin::TQueryResults& results,
                               NLightGatherBin::TQueries& queries,
                               const rstl::vector< rstl::rc_ptr< CLightSceneNode > >& lights,
                               const rstl::memory_array< const int >& indices, const CMaterialInstanceData& material) {
  const int count = int(indices.size());
  for (int i = 0; i < count; ++i) {
    NLightGatherBin::draw_light_occlusion_query(context, results, queries, *lights[indices[i]], material);
  }
}

void NLightGatherBin::render_light_occlusion_queries(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                                     TQueryResults& results, TQueries& queries, CScene& scene,
                                                     const CCameraSceneNode& camera, const CLightArrays& lights,
                                                     const CLightArrays& goboLights,
                                                     const CLightArrays& shadowMapLights) {
  context.BindFrameBuffer(target);
  const rstl::vector< rstl::rc_ptr< CLightSceneNode > >& nodes = scene.GetLightCache().GetLightingSet().GetLights();
  const rstl::single_ptr< CMaterialInstanceData > material = NMaterialSimpleDepth::build_depth_only_instance();
  CGraphicsState state;
  state.SetColorMask(SColorMaskState::NoColorWrite(0xff));
  state.SetDepthMode(SDepthModeState(kDM_Test));
  state.SetBlendMode(SBlendModeState(EBlendMode(0)));
  state.SetCullMode(ECullMode(2));
  context.BindExplicitState(state);
  context.TransformCache().BindProjectionState(camera.GetProjectionState());
  context.TransformCache().BindRetroViewToWorld(camera.GetCameraToWorld());
  DrawQueries(context, results, queries, nodes, lights.GetPositionalQueryIndices(), *material);
  DrawQueries(context, results, queries, nodes, goboLights.GetPositionalQueryIndices(), *material);
  DrawQueries(context, results, queries, nodes, shadowMapLights.GetPositionalQueryIndices(), *material);
  context.UnBindFrameBuffer();
}
