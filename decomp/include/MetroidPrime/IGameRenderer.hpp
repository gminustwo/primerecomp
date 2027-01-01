#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGameDrawState;
class CSceneProxy;
class CStateManager;

namespace NFXAA {
enum EQuality : uchar { kQ_Off, kQ_On }; // the values' names are guesses
} // namespace NFXAA

// Draws the scene, in each game's own way.
class IGameRenderer {
public:
  virtual ~IGameRenderer() {}
  virtual void Initialize() = 0;
  virtual void Shutdown() = 0;
  virtual void SetClearScreenColor(bool clear) = 0;
  virtual void SetFxaaQuality(NFXAA::EQuality quality) = 0;
  virtual void SetZoneAndRoomGroupIds(uchar zone, uchar room) = 0;
  virtual void RenderScene(CStateManager& mgr, const CGameDrawState& state, rstl::ncrc_ptr< CSceneProxy >& scene) = 0;
};
