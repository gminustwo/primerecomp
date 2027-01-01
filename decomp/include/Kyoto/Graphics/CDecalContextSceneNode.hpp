#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CDecalContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/NDecal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CScene;
class CSceneDecalTargetManager;
class CSceneRenderContext;
struct SDecalDesc;

// Marks on what is around them, on the renderer's side. The names of the fields are guesses.
class CDecalContextSceneNode : public CContextSceneNode {
public:
  CDecalContextSceneNode(CScene& scene, TNodeId id, const CDecalContextSceneNodeCreateData& createData,
                         const rstl::ncrc_ptr< CDecalContextSceneNodeData >& data);
  ~CDecalContextSceneNode() override;
  void RemovedFromScene(CScene& scene) override;
  void HandleMsg(CScene& scene, const CSceneNodeMsg& msg) override;
  void PullTransferData(CScene& scene) override;
  void PostPullTransferData(CScene& scene) override;

  static CSceneNodeMsg BuildAddDecalMsg(uint handle, const SDecalDesc& desc);
  static CSceneNodeMsg BuildDeleteDecalMsg(uint handle);

  void PrepareForFrame(CGraphicsDeviceContext& context);
  // Decals may lie on what is in that list of the scene.
  void AddToGeometryDecalReceiverList(ushort list);
  void GenerateGeometryDecals(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext);
  void RenderGeometryDecals(CGraphicsDeviceContext& context, const CScene& scene, CSceneRenderContext& renderContext);
  void RenderForGBufferPass(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                            CSceneDecalTargetManager& targets);
  void RenderForColorPass(CGraphicsDeviceContext& context, CScene& scene, CSceneRenderContext& renderContext,
                          CSceneDecalTargetManager& targets);

private:
  // Both are made when they are needed first.
  NDecal::SDeferredDecalData& DeferredDecalData();
  NDecal::SGeometryDecalData& GeometryDecalData();
  void ProcessPendingDecalData();
  void AddDecal(uint handle, const SDecalDesc& desc);
  void RemoveDecal(uint handle);

  CDecalTransferData mTransferData;
  rstl::single_ptr< NDecal::SDeferredDecalData > mDeferredData;
  rstl::single_ptr< NDecal::SGeometryDecalData > mGeometryData;
};
CHECK_SIZEOF(CDecalContextSceneNode, 0x78);
