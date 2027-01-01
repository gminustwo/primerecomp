#pragma once

#include "GuiSys/CTextSceneNodeProxyMPT.hpp"
#include "Kyoto/Graphics/CTextSceneNode.hpp"
#include "types.h"

namespace NCustomTextCommand {
class CTextMPTRenderCommand;
class CTextMPTRenderProjCommand;
} // namespace NCustomTextCommand

// Draws a text of the GUI when a command says so.
class CTextSceneNodeMPT : public CTextSceneNode {
public:
  CTextSceneNodeMPT(TNodeId id, const CTextSceneNodeCreateData& createData,
                    const rstl::ncrc_ptr< CTextSceneNodeDataMPT >& data);
  ~CTextSceneNodeMPT() override;
  void OnTextMeshesBuilt() override;
  void PullTransferData(CScene& scene) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;

private:
  void RenderText(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                  const NCustomTextCommand::CTextMPTRenderCommand& command) const;
  void RenderTextWithProj(const CScene& scene, CGraphicsDeviceContext& context,
                          const CSceneRenderContext& renderContext,
                          const NCustomTextCommand::CTextMPTRenderProjCommand& command) const;

  float mAnimationAge; // instead of the time the node counts; the name is a guess
};
CHECK_SIZEOF(CTextSceneNodeMPT, 0xd90);
