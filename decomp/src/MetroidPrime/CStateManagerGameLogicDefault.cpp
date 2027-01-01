#include "MetroidPrime/CStateManagerGameLogicDefault.hpp"

#include "MetroidPrime/CStateManager.hpp"

inline void CStateManagerUpdateAccess::BeginInputFrame() { mStateManager->BeginInputFrame(); }
inline void CStateManagerUpdateAccess::BeginFrame(float dt) { mStateManager->BeginFrame(dt); }
inline void CStateManagerUpdateAccess::DoPreThinkLogic(float dt) { mStateManager->DoPreThinkLogic(dt); }
inline void CStateManagerUpdateAccess::DoThinkLogic(float dt) { mStateManager->DoThinkLogic(dt); }
inline void CStateManagerUpdateAccess::UpdatePhysicsState(float dt) { mStateManager->UpdatePhysicsState(dt); }
inline void CStateManagerUpdateAccess::DoTouchLogic() { mStateManager->DoTouchLogic(); }
inline void CStateManagerUpdateAccess::UpdateRumbleManagers(float dt) { mStateManager->UpdateRumbleManagers(dt); }
inline void CStateManagerUpdateAccess::UpdateDisplayManager(float dt) { mStateManager->UpdateDisplayManager(dt); }
inline void CStateManagerUpdateAccess::PostCameraMove(float dt) { mStateManager->PostCameraMove(dt); }
inline void CStateManagerUpdateAccess::UpdateEffects(float dt) { mStateManager->UpdateEffects(dt); }
inline void CStateManagerUpdateAccess::EndFrame(float dt) { mStateManager->EndFrame(dt); }
inline void CStateManagerUpdateAccess::EndInputFrame() { mStateManager->EndInputFrame(); }

CStateManagerGameLogicDefault::CStateManagerGameLogicDefault()
: mGameRenderer(NEW CGameRendererDefault()), mInitialized(false) {}

CStateManagerGameLogicDefault::~CStateManagerGameLogicDefault() {}

void CStateManagerGameLogicDefault::Initialize(CStateManager&) {
  if (!mInitialized) {
    mGameRenderer->Initialize();
    mInitialized = true;
  }
}

void CStateManagerGameLogicDefault::Shutdown(CStateManager&) { mGameRenderer->Shutdown(); }

void CStateManagerGameLogicDefault::GameMainLoop(CStateManager&, CStateManagerUpdateAccess& access, float dt) {
  access.BeginInputFrame();
  access.BeginFrame(dt);
  access.DoPreThinkLogic(dt);
  access.DoThinkLogic(dt);
  access.UpdatePhysicsState(dt);
  access.DoTouchLogic();
  access.UpdateRumbleManagers(dt);
  access.UpdateDisplayManager(dt);
  access.PostCameraMove(dt);
  access.UpdateEffects(dt);
  access.EndFrame(dt);
  access.EndInputFrame();
}

bool CStateManagerGameLogicDefault::IsPlayerAlive(const CStateManager&) const { return false; }

IGameRenderer* CStateManagerGameLogicDefault::GameRenderer() { return mGameRenderer.get(); }

const IGameRenderer* CStateManagerGameLogicDefault::GetGameRenderer() const { return mGameRenderer.get(); }

uint CStateManagerGameLogicDefault::GetGameLogicType() const { return 'TLFD'; }

bool CStateManagerGameLogicDefault::IsFullyInitialized() const { return mInitialized; }

void CStateManagerGameLogicDefault::ProcessInput(CStateManager&, const CFinalInput&) {}

void CStateManagerGameLogicDefault::UpdateRenderState(CStateManager&) {}

void CStateManagerGameLogicDefault::OnUnloadAreasForShutdown(CStateManager&) {}

void CStateManagerGameLogicDefault::AreaLoaded(CStateManager&, TAreaId) {}

void CStateManagerGameLogicDefault::OnAllInitialAreasLoaded(CStateManager&) {}

bool CStateManagerGameLogicDefault::IsPaused() const { return false; }

void CStateManagerGameLogicDefault::CreateRenderCommandStates() {}

void CStateManagerGameLogicDefault::PushRenderCommandStates() {}
