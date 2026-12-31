#pragma once

#include "MetroidPrime/CGameRendererDefault.hpp"
#include "MetroidPrime/IStateManagerGameLogic.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// For state managers that run no game, only a menu or a scene to look at.
class CStateManagerGameLogicDefault : public IStateManagerGameLogic {
public:
  CStateManagerGameLogicDefault();
  ~CStateManagerGameLogicDefault() override;
  uint GetGameLogicType() const override;
  void Initialize(CStateManager& mgr) override;
  bool IsFullyInitialized() const override;
  void GameMainLoop(CStateManager& mgr, CStateManagerUpdateAccess& access, float dt) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input) override;
  void UpdateRenderState(CStateManager& mgr) override;
  void OnUnloadAreasForShutdown(CStateManager& mgr) override;
  void Shutdown(CStateManager& mgr) override;
  void AreaLoaded(CStateManager& mgr, TAreaId area) override;
  void OnAllInitialAreasLoaded(CStateManager& mgr) override;
  bool IsPlayerAlive(const CStateManager& mgr) const override;
  bool IsPaused() const override;
  IGameRenderer* GameRenderer() override;
  const IGameRenderer* GetGameRenderer() const override;
  void CreateRenderCommandStates() override;
  void PushRenderCommandStates() override;

  inline CGameRendererDefault* DefaultRenderer() const { return mGameRenderer.get(); } // the name is a guess

private:
  rstl::single_ptr< CGameRendererDefault > mGameRenderer;
  bool mInitialized;
};
CHECK_SIZEOF(CStateManagerGameLogicDefault, 0x18);
