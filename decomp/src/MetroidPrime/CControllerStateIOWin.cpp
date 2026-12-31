#include "MetroidPrime/CControllerStateIOWin.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CCameraSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/ISceneNodeBuilder.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CCompositeController.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Input/CNXJoyCon_NPad.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Text/CTextPane.hpp"
#include "Kyoto/Text/NRenderText.hpp"
#include "MetroidPrime/CArchitectureMessage.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/CGameUIRenderJob.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "rstl/string.hpp"

static const CColor4f skBuildVersionColor(1.f, 0.4f, 0.f, 1.f);

static const CVector3f skBuildVersionPosition(-8.f, 4.5f, 0.f);

static const int skFramesToShow = 60;
static const int skFramesToReset = 180;

CControllerStateIOWin::CControllerStateIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, const COsContext&)
: CIOWin(rstl::string_l("ControllerStateIOWin"))
, mGameState(gameState)
, mRenderJob(rstl::make_ncrc_ptr< CRenderJobProxy >(
      rstl::ncrc_ptr< IRenderJobBuilder >(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameUIRenderJob > >())))
, mScene(rstl::make_ncrc_ptr< CSceneProxy >(rstl::ncrc_ptr< CSceneProxy >(), true))
, mFramesToShow(skFramesToShow)
, mFramesToReset(skFramesToReset)
, mReset(false)
, mShowBuildVersion(false)
, mWantsApplet(false)
, mOpenApplet(false) {
  if (!CGameGlobalObjects::IsBuildInfoValid(gpBuildInfo)) {
    return;
  }
  mCamera = NSceneNodeProxy::make_scene_node_proxy_ptr(CCameraSceneNodeProxy::Build(
      mScene, "ControllerStateIOWinCamera",
      CTransform4f::LookAt(CVector3f(0.f, 0.f, 1.f), CVector3f(0.f, 0.f, 0.f), CVector3f::skUpVector, 1.9073486e-06f),
      SProjectionState::BuildOrthographic(8.f, -8.f, -4.5f, 4.5f, 0.1f, 10.f), CCameraSceneNodeData::skCullAndDrawFlags,
      true));
  const CObjectTag* const font = gpResourceFactory->GetResourceIdByName("FONT_Geneva");
  const NRenderText::SFontColors colors(skBuildVersionColor, CColor4f(0.f, 0.f, 0.f, 1.f));
  const NRenderText::TTextOptions options(1u << NRenderText::kTO_AlignLeft | 1u << NRenderText::kTO_AlignTop |
                                          1u << NRenderText::kTO_PixelPerfect);
  const rstl::u16string text = CStringExtras::ConvertToU16String(gpBuildInfo);
  const CObjectId& requester = CObjectId::Invalid();
  const CTransform4f xf = CTransform4f::Translate(skBuildVersionPosition);
  mBuildVersion.reset(NEW CTextPane(text, font->GetId(), requester, 0.f, CVector2f::skZeroVector, colors, 0,
                                    CVector3f::skZeroVector, 1.f, 1.f, options, xf, *gpResourceStore, mScene,
                                    rstl::ncrc_ptr< rstl::vector< CObjectId > >()));
}

CControllerStateIOWin::~CControllerStateIOWin() {
  mBuildVersion.reset();
  mCamera = rstl::ncrc_ptr< CCameraSceneNodeProxy >();
  if (mScene.get() != nullptr) {
    mScene->ValidateReadyForDelete();
  }
  mScene = rstl::ncrc_ptr< CSceneProxy >();
}

CIOWin::EMessageResult CControllerStateIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                        CIOWinUtils& utils) {
  EMessageResult result = CIOWin::OnMessage(message, queue, utils);
  switch (message.GetType()) {
  case kAM_UserInput: {
    const CFinalInput& input = NArchMsg::GetParm_UserInput(message).mInput;
    result = UserInput(input);
    const CCompositeController* const controllers = static_cast< CCompositeController* >(input.GetController());
    if (controllers == nullptr) {
      break;
    }
    CNXJoyCon_NPad* const gamepads =
        static_cast< CNXJoyCon_NPad* >(controllers->GetController(CCompositeController::kC_Gamepads));
    if (gamepads == nullptr) {
      break;
    }
    if (mOpenApplet) {
      mWantsApplet = false;
      mOpenApplet = false;
      gamepads->OpenControllerSupportApplet();
      CAudioManager::UnpauseForMenuOrTools();
    } else if (!mWantsApplet && gamepads->ShouldOpenControllerSupportApplet()) {
      CAudioManager::PauseForMenuOrTools();
      mWantsApplet = true;
    }
    break;
  }
  case kAM_FrameBegin:
    CPlayerControls::SyncScriptedChanges();
    break;
  case kAM_FrameEnd:
    if (mReset) {
      mReset = false;
      queue.Push(NArchMsg::CreateMsg_QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType(3)));
      result = kMR_Normal;
    } else {
      mOpenApplet = mWantsApplet;
    }
    break;
  default:
    break;
  }
  return result;
}

CIOWin::EMessageResult CControllerStateIOWin::UserInput(const CFinalInput& input) {
  if (RProductionFlags::gIsDemoVersion) {
    ProcessDemoInputs(input);
  }
  return kMR_Normal;
}

bool CControllerStateIOWin::RequiresDraw(const CGameDrawState&) const {
  return RProductionFlags::gEnableCodeAndDataVersionDisplay || mShowBuildVersion;
}

void CControllerStateIOWin::Draw(const CGameDrawState& state, const CIOWinUtils& utils) const {
  CIOWin::Draw(state, utils);
  if (mRenderJob.get() == nullptr || mScene.get() == nullptr || mCamera.get() == nullptr) {
    return;
  }
  mScene->SyncNodesToTransferBin();
  mScene->RequestRemoteNodeSync();
  mScene->RequestRemoteNodeSimulate(0.f);
  mRenderJob->Execute(mScene);
}

void CControllerStateIOWin::ProcessDemoInputs(const CFinalInput& input) {
  if (input.GetControllerIndex() != 0) {
    return;
  }
  mShowBuildVersion = false;
  if (mGameState->GameState().IsInFrontEndArea(CGameState::kRTIAI_No)) {
    if (!ShowBuildVersionButtonsPressed(input)) {
      mFramesToShow = skFramesToShow;
    } else if (mFramesToShow != 0) {
      --mFramesToShow;
    } else {
      mShowBuildVersion = true;
    }
  }
  if (ResetSoftwareButtonsPressed(input)) {
    if (mFramesToReset == 0) {
      mReset = true;
    }
    --mFramesToReset;
  } else {
    mFramesToReset = skFramesToReset;
  }
}

bool CControllerStateIOWin::ShowBuildVersionButtonsPressed(const CFinalInput& input) const {
  return input.GetDigitalHeld(EControl(0x1f)) && input.GetDigitalHeld(EControl(0x20)) &&
         input.GetDigitalHeld(EControl(0x28));
}

bool CControllerStateIOWin::ResetSoftwareButtonsPressed(const CFinalInput& input) const {
  return input.GetDigitalHeld(EControl(0x20)) && input.GetDigitalHeld(EControl(0x27)) &&
         input.GetDigitalHeld(EControl(0x1c));
}
