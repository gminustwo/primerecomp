#include "MetroidPrime/CHUDIOWinMP1.hpp"

#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameRenderJobMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

class CTexture;

CHUDIOWinMP1::CHUDIOWinMP1(const rstl::ncrc_ptr< CGameStateManager >& gameState,
                           const rstl::strong_ptr< CStateManager >& mgr, EMessageResult defaultResult)
: CHUDIOWin(gameState, mgr, defaultResult)
, mGameResult(kGR_None)
, mItemPercentage(0)
, mPlayTime(0.0)
, mNewHardModeItems(false)
, mNewItems(false)
, mPauseScreen(-1)
, mDrawn(false) {
  mTextures.reserve(2);
  {
    TToken< CTexture > token(gpResourceStore->GetObj("TEXT_InGame"));
    token.Lock();
    mTextures.push_back(token);
  }
  {
    TToken< CTexture > token(gpResourceStore->GetObj("TEXT_Ship-S"));
    token.Lock();
    mTextures.push_back(token);
  }
}

CHUDIOWinMP1::~CHUDIOWinMP1() {}

void CHUDIOWinMP1::SetupCopyUISceneLightingMsg(const rstl::single_ptr< CRenderJobProxy >& job) const {
  if (!mDrawn) {
    return;
  }
  const CStateManager& mgr = *mStateManager;
  const CGameArea* const area = mgr.AreaManager()->GetCurrentArea().get();
  if (area == nullptr) {
    return;
  }
  if (const CSceneProxy* const scene = area->GetSceneProxy().get()) {
    const CUISceneManager& scenes = static_cast< const CUISceneManager& >(*mgr.SceneManager());
    job->SendMsg(CGameRenderJobMP1::MakeCopyUISceneLightingMsg(scenes.GetPerspectiveScene()->GetHandle(),
                                                              scene->GetGroupId()));
  }
}

bool CHUDIOWinMP1::RequiresDraw(const CGameDrawState&) const { return ShouldDraw(); }

bool CHUDIOWinMP1::ShouldDraw() const { return mPauseScreen == 2 || mPauseScreen == 3 || mGameResult != kGR_None; }

void CHUDIOWinMP1::Draw(const CGameDrawState& state, const CIOWinUtils& utils) const {
  CHUDIOWin::Draw(state, utils);
  mDrawn = true;
}

CIOWin::EMessageResult CHUDIOWinMP1::TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) {
  if (mGameResult == kGR_LoseGame) {
    CStateManager& mgr = *mStateManager;
    if (!mgr.GameInstanceState()->GetWantsToQuit()) {
      mgr.GameInstanceState()->QuitGame(NGameInstanceState::EQuitReason(1));
    }
  } else if (mGameResult == kGR_Quit) {
    CStateManager& mgr = *mStateManager;
    if (!mgr.GameInstanceState()->GetWantsToQuit()) {
      mgr.GameInstanceState()->QuitGame(NGameInstanceState::EQuitReason(2));
    }
  }
  mStateManager->SetUpdateDisplay(ShouldDraw());
  return CStateManagerIOWin::TimerTick(tick, queue);
}
