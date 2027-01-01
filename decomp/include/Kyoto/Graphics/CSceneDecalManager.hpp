#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;
class CScene;
class CSceneRenderContext;

namespace NGBuffer {
struct STextures;
}

// What decals are drawn to, and the pictures they read. The names of the fields are guesses.
class CSceneDecalTargetManager {
public:
  CSceneDecalTargetManager(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                           const rstl::ncrc_ptr< CGraphicsTextureToken >& gbufferFlags);
  ~CSceneDecalTargetManager();

  CGraphicsFrameBufferToken& MainTarget(EMaterialTechnique technique);
  rstl::ncrc_ptr< CGraphicsTextureToken > RequestGBufferForRead();
  rstl::ncrc_ptr< CGraphicsTextureToken > RequestGBufferFlagsForRead();
  rstl::ncrc_ptr< CGraphicsTextureToken > RequestDepthForRead();
  void SetupForGBufferPass();

private:
  CGraphicsDeviceContext& mContext;
  CGraphicsFrameBufferToken& mTarget;
  rstl::ncrc_ptr< CGraphicsTextureToken > mGBufferFlags;
};
CHECK_SIZEOF(CSceneDecalTargetManager, 0x20);

// The nodes that draw decals.
class CSceneDecalManager {
public:
  typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TNodeId;

  CSceneDecalManager();
  ~CSceneDecalManager();

  void AddDecalNode(TNodeId id);
  void RemoveDecalNode(TNodeId id);
  void PrepareForFrame(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext);
  // Decals may lie on what is in that list of the scene.
  void AddToGeometryDecalReceiverList(CScene& scene, ushort list);
  void GenerateGeometryDecals(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext);
  void RenderGeometryDecals(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext);
  void RenderForGBufferPass(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                            const NGBuffer::STextures& textures, CGraphicsFrameBufferToken& target);
  void RenderForColorPass(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                          const NGBuffer::STextures& textures, CGraphicsFrameBufferToken& target);

  inline const rstl::vector< TNodeId >& GetNodes() const { return mNodes; } // the name is a guess

private:
  rstl::vector< TNodeId > mNodes;
};
CHECK_SIZEOF(CSceneDecalManager, 0x10);
