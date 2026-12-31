#pragma once

#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CRenderModel;
class IObjectStore;

namespace NCustomRender {
class CEnergyBarRenderCommand;
class CFaceReflectionRenderCommand;
class CGroupRenderCommand;
class CGuiCameraCommand;
class CNormalMeshRenderCommand;
class CSamusHelmetRenderCommand;
class CSetupGuiFrameCommand;
class CVisorOverlayRenderCommand;
} // namespace NCustomRender

// What the game's side leaves for the node. The names of the fields of both classes are guesses.
class CGuiFrameSceneNodeData : public CRenderSceneNodeData {
public:
  CGuiFrameSceneNodeData();

  uchar x3e_;
  CModelRenderState mState;
};
CHECK_SIZEOF(CGuiFrameSceneNodeData, 0x88);

// The model of a frame, whose meshes are its widgets. They are drawn one by one, as the widgets ask for it.
class CGuiFrameSceneNode : public CRenderSceneNode {
public:
  CGuiFrameSceneNode(TNodeId id, const CGuiFrameSceneNodeCreateData& createData,
                     const rstl::ncrc_ptr< CGuiFrameSceneNodeData >& data);
  ~CGuiFrameSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  void RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                               CSceneRenderContext& renderContext,
                               const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;
  float GetDepthBias() const override;

  void TrySetup(); // once the model is there
  const CRenderModel* GetRenderModel() const;

private:
  void RenderCmdSetup(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                      const NCustomRender::CSetupGuiFrameCommand& command) const;
  void RenderCmdCamera(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                       const NCustomRender::CGuiCameraCommand& command) const;
  void RenderCmdUnsortedNormal(const CScene& scene, CGraphicsDeviceContext& context,
                               const CSceneRenderContext& renderContext,
                               const NCustomRender::CNormalMeshRenderCommand& command) const;
  void RenderCmdGroupNormal(const CScene& scene, CGraphicsDeviceContext& context,
                            const CSceneRenderContext& renderContext,
                            const NCustomRender::CGroupRenderCommand& command) const;
  // For meshes that share buffers and material: all at once, with the first group's color and transform.
  void RenderCmdGroupBatched(const CScene& scene, CGraphicsDeviceContext& context,
                             const CSceneRenderContext& renderContext,
                             const NCustomRender::CGroupRenderCommand& command) const;
  void RenderCmdUnsortedEnergyBar(const CScene& scene, CGraphicsDeviceContext& context,
                                  const CSceneRenderContext& renderContext,
                                  const NCustomRender::CEnergyBarRenderCommand& command) const;
  void RenderCmdSamusHelmet(const CScene& scene, CGraphicsDeviceContext& context,
                            const CSceneRenderContext& renderContext,
                            const NCustomRender::CSamusHelmetRenderCommand& command) const;
  void RenderCmdFaceReflection(const CScene& scene, CGraphicsDeviceContext& context,
                               const CSceneRenderContext& renderContext,
                               const NCustomRender::CFaceReflectionRenderCommand& command) const;
  void RenderVisorOverlay(const CScene& scene, CGraphicsDeviceContext& context,
                          const CSceneRenderContext& renderContext,
                          const NCustomRender::CVisorOverlayRenderCommand& command) const;

  IObjectStore* mStore;
  CObjectId mAreaId;
  rstl::optional_object< TCachedToken< CRenderModel > > mModel;
  CTransform4f mTransform;
  CAABox mModelBounds;
  CAABox mBounds;
  CModelRenderState mState;
  SRenderDepthBiasOverrideData mDepthBias;
  float x11c_;
  bool mIsSetup;
};
CHECK_SIZEOF(CGuiFrameSceneNode, 0x128);
