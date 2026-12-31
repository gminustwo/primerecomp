#include "Kyoto/Graphics/CSceneDecalManager.hpp"

#include "Kyoto/Graphics/CDecalContextSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/NGBuffer.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

CSceneDecalTargetManager::CSceneDecalTargetManager(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                                   const rstl::ncrc_ptr< CGraphicsTextureToken >& gbufferFlags)
: mContext(context), mTarget(target), mGBufferFlags(gbufferFlags) {}

CSceneDecalTargetManager::~CSceneDecalTargetManager() {}

CGraphicsFrameBufferToken& CSceneDecalTargetManager::MainTarget(EMaterialTechnique) { return mTarget; }

rstl::ncrc_ptr< CGraphicsTextureToken > CSceneDecalTargetManager::RequestGBufferForRead() {
  return mTarget.GetColorAttachment(0);
}

rstl::ncrc_ptr< CGraphicsTextureToken > CSceneDecalTargetManager::RequestGBufferFlagsForRead() { return mGBufferFlags; }

rstl::ncrc_ptr< CGraphicsTextureToken > CSceneDecalTargetManager::RequestDepthForRead() {
  return mTarget.GetDepthAttachment();
}

void CSceneDecalTargetManager::SetupForGBufferPass() {}

CSceneDecalManager::CSceneDecalManager() {}

CSceneDecalManager::~CSceneDecalManager() {}

void CSceneDecalManager::AddDecalNode(TNodeId id) {
  rstl::reserve_by_doubling_for_push_back(mNodes);
  mNodes.push_back(id);
}

void CSceneDecalManager::RemoveDecalNode(TNodeId id) { mNodes.erase(rstl::find(mNodes.begin(), mNodes.end(), id)); }

void CSceneDecalManager::PrepareForFrame(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext&) {
  if (!NRenderDebugDefaults::skAllowRenderDecals) {
    return;
  }
  for (TNodeId id : mNodes) {
    CContextSceneNode* const node = scene.ContextNodeByNodeId(id);
    if (node != nullptr) {
      static_cast< CDecalContextSceneNode* >(node)->PrepareForFrame(context);
    }
  }
}

void CSceneDecalManager::AddToGeometryDecalReceiverList(CScene& scene, ushort list) {
  for (TNodeId id : mNodes) {
    CContextSceneNode* const node = scene.ContextNodeByNodeId(id);
    if (node != nullptr) {
      static_cast< CDecalContextSceneNode* >(node)->AddToGeometryDecalReceiverList(list);
    }
  }
}

void CSceneDecalManager::GenerateGeometryDecals(CGraphicsDeviceContext& context, CScene& scene,
                                                CSceneRenderContext& renderContext) {
  if (!NRenderDebugDefaults::skAllowRenderDecals) {
    return;
  }
  for (TNodeId id : mNodes) {
    CContextSceneNode* const node = scene.ContextNodeByNodeId(id);
    if (node != nullptr) {
      static_cast< CDecalContextSceneNode* >(node)->GenerateGeometryDecals(context, scene, renderContext);
    }
  }
}

void CSceneDecalManager::RenderGeometryDecals(CGraphicsDeviceContext& context, CScene& scene,
                                              CSceneRenderContext& renderContext) {
  if (!NRenderDebugDefaults::skAllowRenderDecals) {
    return;
  }
  for (TNodeId id : mNodes) {
    CContextSceneNode* const node = scene.ContextNodeByNodeId(id);
    if (node != nullptr) {
      static_cast< CDecalContextSceneNode* >(node)->RenderGeometryDecals(context, scene, renderContext);
    }
  }
}

void CSceneDecalManager::RenderForGBufferPass(CGraphicsDeviceContext& context, CScene& scene,
                                              CSceneRenderContext& renderContext, const NGBuffer::STextures& textures,
                                              CGraphicsFrameBufferToken& target) {
  if (!NRenderDebugDefaults::skAllowRenderDecals) {
    return;
  }
  CSceneDecalTargetManager targets(context, target, textures.mFlags);
  for (TNodeId id : mNodes) {
    CContextSceneNode* const node = scene.ContextNodeByNodeId(id);
    if (node != nullptr) {
      static_cast< CDecalContextSceneNode* >(node)->RenderForGBufferPass(context, scene, renderContext, targets);
    }
  }
}

void CSceneDecalManager::RenderForColorPass(CGraphicsDeviceContext& context, CScene& scene,
                                            CSceneRenderContext& renderContext, const NGBuffer::STextures& textures,
                                            CGraphicsFrameBufferToken& target) {
  if (!NRenderDebugDefaults::skAllowRenderDecals) {
    return;
  }
  CSceneDecalTargetManager targets(context, target, textures.mFlags);
  for (TNodeId id : mNodes) {
    CContextSceneNode* const node = scene.ContextNodeByNodeId(id);
    if (node != nullptr) {
      static_cast< CDecalContextSceneNode* >(node)->RenderForColorPass(context, scene, renderContext, targets);
    }
  }
}
