#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

class CFinalInput;
class IGameRenderer;
class CStateManager;

// What a game logic gets with its update: the calls that move the game on, which nothing else may
// make.
class CStateManagerUpdateAccess {
public:
  inline explicit CStateManagerUpdateAccess(CStateManager& mgr) : mStateManager(&mgr) {}

  void BeginInputFrame();
  void BeginFrame(float dt);
  void DoPreThinkLogic(float dt);
  void DoThinkLogic(float dt);
  void DoTouchLogic();
  void UpdateDisplayManager(float dt);
  void PostCameraMove(float dt);
  void UpdatePhysicsState(float dt);
  void UpdateRumbleManagers(float dt);
  void UpdateEffects(float dt);
  void EndFrame(float dt);
  void EndInputFrame();

private:
  CStateManager* mStateManager;
};

// The part of the running game that is particular to one game: Prime's own is
// CStateManagerGameLogicMP1.
class IStateManagerGameLogic {
public:
  virtual ~IStateManagerGameLogic() {}
  virtual uint GetGameLogicType() const = 0; // four characters
  virtual void Initialize(CStateManager& mgr) = 0;
  virtual bool IsFullyInitialized() const = 0;
  virtual void GameMainLoop(CStateManager& mgr, CStateManagerUpdateAccess& access, float dt) = 0;
  virtual void ProcessInput(CStateManager& mgr, const CFinalInput& input) = 0;
  virtual void UpdateRenderState(CStateManager& mgr) = 0;
  virtual void OnUnloadAreasForShutdown(CStateManager& mgr) = 0;
  virtual void Shutdown(CStateManager& mgr) = 0;
  virtual void AreaLoaded(CStateManager& mgr, TAreaId area) = 0;
  virtual void OnAllInitialAreasLoaded(CStateManager& mgr) = 0;
  virtual bool RequiresLegacyGraveyard() { return false; }
  virtual bool RequiresNeighborsLoadedOnInitialLoad() { return false; }
  virtual CObjectId GetWorldTransitionAreaId(uint world) const { return CObjectId::Invalid(); }
  virtual bool IsPlayerAlive(const CStateManager& mgr) const = 0;
  virtual bool IsPaused() const = 0;
  virtual IGameRenderer* GameRenderer() = 0;
  virtual const IGameRenderer* GetGameRenderer() const = 0;
  virtual void CreateRenderCommandStates() = 0;
  virtual void PushRenderCommandStates() = 0;
};
