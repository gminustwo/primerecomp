#pragma once

#include "Kyoto/Graphics/CGraphicsOcclusionQueryToken.hpp"
#include "Kyoto/Graphics/CLightGatherBin.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCameraSceneNode;
class CDrawFilter;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CLightArrays;
class CLightSceneNode;
class CMaterialInstanceData;
class CScene;
class CSceneRenderQueryResult;

// Counting the pixels of lights that something else isn't in front of.
namespace NLightGatherBin {
typedef rstl::vector< SLightQueryResult > TQueryResults;
typedef rstl::vector< rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > > TQueries;

// What throws shadows. When nothing does, the lights with shadow maps are put with the others.
void filter_shadow_caster_nodes(CScene& scene, const CDrawFilter& filter, CLightArrays& lights,
                                CLightArrays& goboLights, CLightArrays& shadowMapLights,
                                CSceneRenderQueryResult& nodes);
SLightQueryResult& resolve_light_query_result(TQueryResults& results, SLightQueryResult::TNodeId id);
// One that nobody uses at the moment, or a new one.
rstl::ncrc_ptr< CGraphicsOcclusionQueryToken > alloc_occlusion_query(TQueries& queries);
void draw_light_occlusion_query(CGraphicsDeviceContext& context, TQueryResults& results, TQueries& queries,
                                const CLightSceneNode& light, const CMaterialInstanceData& material);
void draw_light_occlusion_queries(CGraphicsDeviceContext& context, TQueryResults& results, TQueries& queries,
                                  const rstl::vector< rstl::rc_ptr< CLightSceneNode > >& lights,
                                  const rstl::memory_array< const int >& indices,
                                  const CMaterialInstanceData& material);
void render_light_occlusion_queries(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                    TQueryResults& results, TQueries& queries, CScene& scene,
                                    const CCameraSceneNode& camera, const CLightArrays& lights,
                                    const CLightArrays& goboLights, const CLightArrays& shadowMapLights);
} // namespace NLightGatherBin
