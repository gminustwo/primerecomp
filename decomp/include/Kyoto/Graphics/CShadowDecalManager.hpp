#pragma once

#include "Kyoto/Graphics/CDecalStreamOutManager.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNode.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Graphics/NRenderDecalCommands.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/deque.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CColor4f;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CMaterialInstanceData;
class COBBox;
class CQuad;
class CRelAngle;
class CScene;
class CSceneRenderContext;
class ISceneNodeHandle;
namespace NMaterialInstance {
class CMaterialInstanceResource;
}

namespace NRenderDecal {
enum EProjectionAxis { kPA_Bottom, kPA_Front }; // the face of the box that it is projected from; the names are guesses

namespace NShadowDecalRenderPrivate {
bool shadow_decal_mode_requires_shadow_map(EShadowDecalMode mode);
bool is_shadow_decal_mode_geometry_based(EShadowDecalMode mode);
bool is_shadow_decal_mode_screenspace(EShadowDecalMode mode);
CGraphicsState build_shadow_map_render_state();
} // namespace NShadowDecalRenderPrivate

// The shadows below things that aren't in the shadow maps of the lights. The names of the fields are guesses.
class CShadowDecalManager {
public:
  typedef rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > TAllocator;
  typedef rstl::vector< CShadowDecalSceneNode*, TAllocator > TNodes;

  CShadowDecalManager();
  ~CShadowDecalManager();

  // The nodes on this list of the scene get shadows.
  void AddToShadowReceiverQueryList(ushort list);
  void RegisterShadowNode(CShadowDecalSceneNode* node);
  void UnregisterShadowNode(CShadowDecalSceneNode* node);
  void ResolveAndAppendShadowNodeHandles(CScene& scene,
                                         rstl::memory_array< const rstl::rc_ptr< ISceneNodeHandle > > handles,
                                         TNodes& nodes);
  void PrepareRenderData(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                         const TNodes& nodes);
  void GenerateDecalGeometry(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext);
  void RenderShadowMaps(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                        const TNodes& nodes);
  void RenderGeometryShadowDecals(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                                  const TNodes& nodes);
  void RenderScreenSpaceShadowDecals(CGraphicsDeviceContext& context, CScene& scene,
                                     CSceneRenderContext& renderContext, const TNodes& nodes);

  inline const TNodes& GetNodes() const { return mNodes; } // the name is a guess

private:
  void QueueNewStreamOutRequests();
  void ProcessPendingStreamOutRequests(CGraphicsDeviceContext& context, CScene& scene);
  void SubmitNewStreamOutRequests(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext);
  void ProcessDynamicGeometryRequests(CScene& scene);
  void ClearPendingDecal(CScene& scene);

  // What the graphics processor is asked for, for one node.
  struct SStreamOutRequest {
    CDecalStreamOutCommand mCommand;
    CVector3f mPosition;
    float mRadius; // squared: how far the node may move until it needs new triangles
  };

  CDecalStreamOutManager mStreamOut;
  TNodes mNodes;
  rstl::deque< CShadowDecalSceneNode::TNodeId, TAllocator > mQueue;
  CShadowDecalSceneNode::TNodeId mPendingNode;
  SStreamOutRequest mRequest;
  rstl::single_ptr< CMaterialInstanceData > mGeometryMaterial;
  rstl::single_ptr< CMaterialInstanceData > mScreenSpaceMaterial;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mShadowMapFrameBuffer;
  NCustomRender::CShadowMapCommand mShadowMapCommand;
  rstl::growable_reserved_vector< ushort, 4, TAllocator > mReceiverLists;
};
CHECK_SIZEOF(CShadowDecalManager, 0x300);

CVector4f build_decal_axis(const CVector3f& from, const CVector3f& to);
CVector4f build_plane_equation_from_obbox_quad(const CQuad& quad);
void initialize_decal_stream_out_cmd(CDecalStreamOutCommand& command, EProjectionAxis axis, const COBBox& box,
                                     const CAABox& bounds, uint decal);
// The angle is the largest one between the decal's normal and that of a triangle.
void initialize_decal_stream_out_mtrl(CDecalStreamOutCommand& command, CRelAngle angle);
void bind_material_instance_gfx_state(CGraphicsDeviceContext& context,
                                      const NMaterialInstance::CMaterialInstanceResource& material);
EMaterialDataId get_shadow_decal_stream_out_params_id();
void calc_decal_attn_box_params(const COBBox& box, CColor4f& plane, CColor4f& extents, float distance);
} // namespace NRenderDecal
