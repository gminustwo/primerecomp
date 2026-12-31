#include "MetroidPrime/CSilhouetteRenderManager.hpp"

#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CSceneGameDataMP1.hpp"

CSilhouetteRenderManager::CSilhouetteRenderManager()
: mShell(NRenderSilhouette::create_shell_render_data())
, mHasSilhouettes(false) {}

CSilhouetteRenderManager::~CSilhouetteRenderManager() {}

void CSilhouetteRenderManager::RenderSilhouettes(const CScene& scene, CGraphicsDeviceContext& context,
                                                 CSceneRenderContext& renderContext,
                                                 const CGameRenderCommandState& state) {
  const auto commands = state.GetSilhouetteCommands();
  if (commands.size() == 0) {
    return;
  }
  const NSceneRenderGraphs::SContext pass(scene, renderContext, kMT_ForwardRender, kMP_Unsorted);
  for (const CGameRenderCommandState::TCommandPtr& command : commands) {
    if (const CRenderSceneNode* const node = scene.GetRenderNodeByHandle(*command->GetNode())) {
      node->RenderUnsortedCustomConcurrent(scene, context, renderContext, command.get());
    }
  }
}

void CSilhouetteRenderManager::InitializeForFrame(const CGameRenderCommandState& state,
                                                  CSceneRenderContext& renderContext, CSceneGameDataMP1& gameData,
                                                  bool pauseScreen) {
  if (pauseScreen || state.GetActiveVisor() == 0) {
    mHasSilhouettes = state.GetSilhouetteCommands().size() != 0;
    if (mHasSilhouettes) {
      NRenderSilhouette::init_render_context(*mShell, renderContext);
      gameData.mShellData = mShell.get();
    }
  } else {
    mHasSilhouettes = false;
  }
}

void CSilhouetteRenderManager::Render(const CScene& scene, CGraphicsDeviceContext& context,
                                      CSceneRenderContext& renderContext, const SProjectionState&, const CTransform4f&,
                                      const CGameRenderCommandState& state) {
  if (mHasSilhouettes && state.GetSilhouetteCommands().size() != 0) {
    NRenderSilhouette::set_indirect_overlay_texture(*mShell, renderContext.mBuffers.mColorCopy);
    RenderSilhouettes(scene, context, renderContext, state);
  }
}
