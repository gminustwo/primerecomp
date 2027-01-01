#pragma once

#include "MetroidPrime/NRenderSilhouette.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameRenderCommandState;
class CGraphicsDeviceContext;
class CGraphicsTextureToken;
class CScene;
class CSceneGameDataMP1;
class CSceneRenderContext;
class CTransform4f;
struct SProjectionState;

// Draws the outlines of a frame. The names of the fields are guesses.
class CSilhouetteRenderManager {
public:
  CSilhouetteRenderManager();
  ~CSilhouetteRenderManager();
  // Outlines are drawn through no visor but the first, unless the pause screen wants them.
  void InitializeForFrame(const CGameRenderCommandState& state, CSceneRenderContext& renderContext,
                          CSceneGameDataMP1& gameData, bool pauseScreen);
  void Render(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
              const SProjectionState& projection, const CTransform4f& viewToWorld,
              const CGameRenderCommandState& state);

  inline bool HasSilhouettes() const { return mHasSilhouettes; }

private:
  void RenderSilhouettes(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                         const CGameRenderCommandState& state);

  rstl::ncrc_ptr< CGraphicsTextureToken > x0_; // the type is a guess
  rstl::single_ptr< NRenderSilhouette::IShellData > mShell;
  bool mHasSilhouettes;
};
CHECK_SIZEOF(CSilhouetteRenderManager, 0x20);
