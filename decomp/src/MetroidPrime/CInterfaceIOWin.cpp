#include "MetroidPrime/CInterfaceIOWin.hpp"

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "MetroidPrime/CGameUIRenderJob.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

CInterfaceIOWin::CInterfaceIOWin(const rstl::string& name, const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                 const rstl::strong_ptr< CStateManager >& mgr, EMessageResult defaultResult)
: CStateManagerIOWin(name, gameState, mgr, defaultResult)
, mRenderJob(NEW CRenderJobProxy(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameUIRenderJob > >())) {}

CInterfaceIOWin::~CInterfaceIOWin() {}

bool CInterfaceIOWin::RequiresDraw(const CGameDrawState&) const { return true; }

void CInterfaceIOWin::Draw(const CGameDrawState&, const CIOWinUtils&) const {
  CStateManager& mgr = *mStateManager;
  CUISceneManager& scenes = static_cast< CUISceneManager& >(*mgr.SceneManager());
  mgr.PushRenderState(scenes.OrthographicScene(), CStateManager::kRET_No);
  mRenderJob->Execute(scenes.GetOrthographicScene());
  mgr.PushRenderState(scenes.PerspectiveScene(), CStateManager::kRET_Yes);
  mRenderJob->Execute(scenes.GetPerspectiveScene());
}
