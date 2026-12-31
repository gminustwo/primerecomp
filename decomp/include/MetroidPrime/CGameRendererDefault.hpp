#pragma once

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "MetroidPrime/CGameRenderJob.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;

// What draws the scenes that belong to none of the games. The names of the fields are guesses.
class CGameRendererDefault final : public IGameRenderer {
public:
  CGameRendererDefault();
  ~CGameRendererDefault() override;
  void Initialize() override;
  void Shutdown() override;
  void SetClearScreenColor(bool clear) override;
  void SetFxaaQuality(NFXAA::EQuality quality) override;
  void SetZoneAndRoomGroupIds(uchar zone, uchar room) override;
  void RenderScene(CStateManager& mgr, const CGameDrawState& state, rstl::ncrc_ptr< CSceneProxy >& scene) override;

  void RequestCopyPrimaryFrameBuffer();
  void RequestDrawFrameBufferCopy(const CColor4f& color);
  void RenderSceneGroup(const rstl::ncrc_ptr< CSceneProxy >& scene, CGameRenderJob::ERenderGroupPass pass);

private:
  rstl::single_ptr< CRenderJobProxy > mGameJob;
  rstl::single_ptr< CRenderJobProxy > mAuxJob;
};
CHECK_SIZEOF(CGameRendererDefault, 0x18);
