#include "MetroidPrime/CWorldTransitionIOWin.hpp"

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAuxRenderJob.hpp"
#include "MetroidPrime/CGameDrawState.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CGameObjectSmallList.hpp"
#include "MetroidPrime/CPerformanceHintManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerGameLogicDefault.hpp"
#include "MetroidPrime/CWorldTransitionUnloaderIOWin.hpp"
#include "MetroidPrime/Components/CWorldTransitionGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/NGameAuxRenderJob.hpp"
#include "MetroidPrime/NIOWinStateManagerUtils.hpp"
#include "MetroidPrime/SPerformanceHint.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"

typedef CGameObjectSmallList< TSmallListAccessor< CEntityGOC, &CEntityGOC::mLinkGameObject > > TEntityList;

// The names of the constants are guesses.
static const float skCrossFadeDelay = 4.9f;
static const float skCrossFadeSpeed = 2.f;
static const float skTransitionTime = 2.6f; // from the start of the fade
static const float skFadeOutTime = 0.2f;
static const float skTextTeleportTimeout = 5.f;

rstl::array< CWorldTransitionIOWin*, CWorldTransitionIOWin::kWTI_Count > CWorldTransitionIOWin::mpInstanceList;

static inline CRenderJobProxy* MakeRenderJob(const rstl::ncrc_ptr< IRenderJobBuilder >& builder) {
  return NEW CRenderJobProxy(builder);
}

inline bool CWorldTransitionIOWin::IsReady() const {
  return mStateManager->GetInitPhase() == CStateManager::kIP_Done;
}

template < typename Function >
inline void CWorldTransitionIOWin::ForEachTransition(const Function& function) const {
  CStateManager& mgr = *mStateManager;
  TGameObjectIterator< TEntityList > it(mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_Entities));
  while (CEntityGOC* const entity = it.Next()) {
    if (CWorldTransitionGOC* const transition = FindComponent< CWorldTransitionGOC >(mgr, *entity, 0x564dee0f)) {
      function(*transition, mgr);
    }
  }
}

CWorldTransitionIOWin::CWorldTransitionIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState,
                                             const rstl::strong_ptr< CStateManager >& mgr, EWorldTransitionIndex index)
: CInterfaceIOWin(rstl::string_l("WorldTransitionIOWin"), gameState, mgr, kMR_Normal)
, mWasActive(false)
, mTime(0.f)
, mType(kT_None)
, mState(kS_Starting)
, mIndex(index)
, mSuit(CDataEnumValue::Invalid())
, mBeam(CDataEnumValue::Invalid())
, mDirection(kED_Up)
, mTextFinished(false)
, mCrossFading(false)
, mCrossFadeComplete(false)
, mCrossFadeStart(0.f)
, mAuxRenderJob(MakeRenderJob(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameAuxRenderJob > >()))
, mPerformanceHint(NEW SPerformanceHint())
, mPerformanceHintAdded(false) {
  mpInstanceList[index] = this;
}

CWorldTransitionIOWin::~CWorldTransitionIOWin() {
  if (mpInstanceList[mIndex] != nullptr) {
    mpInstanceList[mIndex] = nullptr;
  }
}

rstl::strong_ptr< CStateManager > CWorldTransitionIOWin::GetStateManagerForPrimaryTransitionRoom() {
  if (mpInstanceList[kWTI_First] != nullptr) {
    return mpInstanceList[kWTI_First]->mStateManager;
  }
  return rstl::strong_ptr< CStateManager >();
}

bool CWorldTransitionIOWin::WillDraw() {
  for (const CWorldTransitionIOWin* const win : mpInstanceList) {
    if (win != nullptr && win->WillDrawInternal()) {
      return true;
    }
  }
  return false;
}

// The first scene shows the rides until the second one covers it, which also shows the texts.
bool CWorldTransitionIOWin::WillDrawInternal() const {
  if (mType == kT_None || (!mWasActive && !IsActive())) {
    return false;
  }
  switch (mIndex) {
  case kWTI_First:
    return mType != kT_Text;
  case kWTI_Second:
    return mType == kT_Text || mCrossFading;
  default:
    return true;
  }
}

bool CWorldTransitionIOWin::IsInitialized() {
  return mpInstanceList[kWTI_First] != nullptr || mpInstanceList[kWTI_Second] != nullptr;
}

bool CWorldTransitionIOWin::CanEnableTextTeleport() {
  for (const CWorldTransitionIOWin* const win : mpInstanceList) {
    if (win != nullptr && (win->IsActive() || win->mQueuedText.valid())) {
      return false;
    }
  }
  return true;
}

bool CWorldTransitionIOWin::IsActive() const { return IsReady() && mType != kT_None && mState != kS_Starting; }

void CWorldTransitionIOWin::EnableTransition(EElevatorDirection direction) {
  for (CWorldTransitionIOWin* const win : mpInstanceList) {
    if (win != nullptr) {
      win->BeginTransition(direction);
    }
  }
}

void CWorldTransitionIOWin::BeginTransition(EElevatorDirection direction) {
  mTime = 0.f;
  mType = kT_Elevator;
  mState = kS_Starting;
  mDirection = direction;
  mCrossFading = false;
  mCrossFadeComplete = false;
  mCrossFadeStart = skCrossFadeDelay;
  ForEachTransition([this, direction](CWorldTransitionGOC& transition, CStateManager& mgr) {
    if (direction == kED_Up) {
      transition.OnBeginTransitionUp(mgr);
    } else {
      transition.OnBeginTransitionDown(mgr);
    }
    if (mIndex == kWTI_First) {
      transition.OnBecomeForegroundScene(mgr);
    } else if (mIndex == kWTI_Second) {
      transition.OnBecomeBackgroundScene(mgr);
    }
    transition.OnBeginPrimaryAnimation(mgr);
  });
}

void CWorldTransitionIOWin::UpdatePlayerSuit(const CDataEnumValue& suit) {
  for (CWorldTransitionIOWin* const win : mpInstanceList) {
    if (win != nullptr) {
      win->UpdatePlayerSuitInternal(suit);
    }
  }
}

void CWorldTransitionIOWin::UpdatePlayerSuitInternal(const CDataEnumValue& suit) {
  mSuit = suit;
  ForEachTransition([&suit](CWorldTransitionGOC& transition, CStateManager& mgr) {
    transition.OnPlayerSuitChanged(mgr, suit);
  });
}

void CWorldTransitionIOWin::UpdatePlayerWeapon(const CDataEnumValue& beam) {
  for (CWorldTransitionIOWin* const win : mpInstanceList) {
    if (win != nullptr) {
      win->UpdatePlayerWeaponInternal(beam);
    }
  }
}

void CWorldTransitionIOWin::UpdatePlayerWeaponInternal(const CDataEnumValue& beam) {
  mBeam = beam;
  ForEachTransition([&beam](CWorldTransitionGOC& transition, CStateManager& mgr) {
    transition.OnPlayerWeaponChanged(mgr, beam);
  });
}

void CWorldTransitionIOWin::EnableTextTeleport(const rstl::string& text, const CObjectId& id) {
  for (CWorldTransitionIOWin* const win : mpInstanceList) {
    if (win != nullptr) {
      win->QueueTextTeleport(NWorldTransitionIOWin::STextTeleportData(text, id));
    }
  }
}

// One at a time: what comes while another waits is lost.
void CWorldTransitionIOWin::QueueTextTeleport(const NWorldTransitionIOWin::STextTeleportData& data) {
  if (!mQueuedText.valid()) {
    mQueuedText = rstl::optional_object< NWorldTransitionIOWin::STextTeleportData >(data);
  }
}

void CWorldTransitionIOWin::OnTeleportTextFinished() {
  for (CWorldTransitionIOWin* const win : mpInstanceList) {
    if (win != nullptr) {
      win->OnTeleportTextFinishedInternal();
    }
  }
}

void CWorldTransitionIOWin::OnTeleportTextFinishedInternal() { mTextFinished = true; }

bool CWorldTransitionIOWin::ShouldProcessFrame() const {
  return !IsReady() || CStateManagerIOWin::ShouldProcessFrame();
}

CIOWin::EMessageResult CWorldTransitionIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                        CIOWinUtils& utils) {
  const EMessageResult result = GetDefaultMessageResult();
  switch (message.GetType()) {
  case kAM_DeleteIOWin:
  case kAM_CreateIOWin:
  case kAM_ChangeIOWinPriority:
  case kAM_ReplaceMessage:
  case kAM_GameTypeSelected:
    return kMR_Normal;
  case kAM_GameLoadEnd:
    mState = kS_Loaded;
    ForEachTransition([](CWorldTransitionGOC& transition, CStateManager& mgr) { transition.OnGameLoadComplete(mgr); });
    return result;
  default:
    return CStateManagerIOWin::OnMessage(message, queue, utils);
  }
}

bool CWorldTransitionIOWin::RequiresDraw(const CGameDrawState& state) const {
  return CInterfaceIOWin::RequiresDraw(state) && WillDrawInternal();
}

void CWorldTransitionIOWin::Draw(const CGameDrawState& state, const CIOWinUtils&) const {
  if (mType == kT_None) {
    return;
  }
  CStateManager& mgr = *mStateManager;
  if (mType == kT_Text) {
    if (state.GetHardwareMode() == 0) {
      mAuxRenderJob->SendMsg(
          NGameAuxRenderJob::build_exec_task_msg(NGameAuxRenderJob::build_copy_content_to_main_task()));
    }
    CUISceneManager& scenes = static_cast< CUISceneManager& >(*mgr.SceneManager());
    mgr.PushRenderState(scenes.OrthographicScene(), CStateManager::kRET_Yes);
    mRenderJob->Execute(scenes.GetOrthographicScene());
    return;
  }
  rstl::ncrc_ptr< CSceneProxy >& scene = mgr.SceneManager()->MasterScene();
  CGameRendererDefault& renderer = *static_cast< CStateManagerGameLogicDefault* >(mgr.GameLogic())->DefaultRenderer();
  // How much of the first scene is left.
  float first = 1.f;
  if (mCrossFading) {
    first = CMath::Clamp(0.f, 1.f - (mTime - mCrossFadeStart) * skCrossFadeSpeed, 1.f);
  }
  const float second = 1.f - first;
  const bool visible = mIndex == kWTI_Second ? second > 0.f : first > 0.f;
  if (mIndex == kWTI_Second) {
    if (!mCrossFading || !(second > 0.f)) {
      return;
    }
    if (first > 0.f) {
      renderer.RequestCopyPrimaryFrameBuffer();
    }
    gpGameGraphics->SetX10(first < 0.5f);
  } else {
    gpGameGraphics->SetX10(first >= 0.5f);
  }
  SetupClearFlags();
  if (visible) {
    NIOWinStateManagerUtils::PushMainRenderPass(mgr, state, scene);
  }
  if (mIndex == kWTI_Second) {
    if (first > 0.f) {
      renderer.RequestDrawFrameBufferCopy(CColor4f(1.f, 1.f, 1.f, first));
    }
    const float end = mCrossFadeStart + skTransitionTime;
    const float fadeStart = end - skFadeOutTime;
    if (mTime >= fadeStart) {
      mAuxRenderJob->SendMsg(NGameAuxRenderJob::build_exec_task_msg(NGameAuxRenderJob::build_blend_screen_task(
          CColor4f(0.f, 0.f, 0.f, CMath::Clamp(0.f, (mTime - fadeStart) / (end - fadeStart), 1.f)))));
    }
  }
}

CIOWin::EMessageResult CWorldTransitionIOWin::FrameBegin(CArchitectureQueue& queue) {
  if (IsReady() && mQueuedText.valid()) {
    // A text that isn't loaded yet gets some time.
    if (TryBeginTextTeleport(*mQueuedText) || mTime >= skTextTeleportTimeout) {
      mQueuedText.clear();
    }
  }
  mWasActive = IsActive();
  return CStateManagerIOWin::FrameBegin(queue);
}

bool CWorldTransitionIOWin::TryBeginTextTeleport(const NWorldTransitionIOWin::STextTeleportData& data) {
  if (!CMessageTableManager::Instance()->StringExists(data.mText.data())) {
    return false;
  }
  mTime = 0.f;
  mType = kT_Text;
  mState = kS_Starting;
  mTextFinished = false;
  mCrossFading = false;
  ForEachTransition([&data](CWorldTransitionGOC& transition, CStateManager& mgr) {
    transition.OnBeginTextTeleport(mgr, data);
  });
  return true;
}

CIOWin::EMessageResult CWorldTransitionIOWin::TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) {
  if (!IsReady()) {
    mStateManager->InitializeState();
    return kMR_Normal;
  }
  if (mType == kT_None || mState == kS_Starting) {
    return kMR_Normal;
  }
  const float before = mTime;
  mTime = before + tick.mDeltaTime;
  if (mType == kT_Elevator) {
    if (!mCrossFading) {
      if (mState == kS_Loaded) {
        BeginCrossFade();
      }
    } else if (!mCrossFadeComplete) {
      DRSUpdate();
      const float fadeBefore = CMath::Clamp(0.f, (before - mCrossFadeStart) * skCrossFadeSpeed, 1.f);
      const float fade = CMath::Clamp(0.f, (mTime - mCrossFadeStart) * skCrossFadeSpeed, 1.f);
      if (fadeBefore < 0.5f && fade >= 0.5f) {
        CStateManager& mgr = *mStateManager;
        TGameObjectIterator< TEntityList > it(mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_Entities));
        while (CEntityGOC* const entity = it.Next()) {
          if (CWorldTransitionGOC* const transition = FindComponent< CWorldTransitionGOC >(mgr, *entity, 0x564dee0f)) {
            if (mIndex == kWTI_First) {
              transition->OnBecomeBackgroundScene(mgr);
            } else if (mIndex == kWTI_Second) {
              transition->OnBecomeForegroundScene(mgr);
            }
            break;
          }
        }
      }
      if (mTime - mCrossFadeStart > 0.5f) {
        NotifyCrossFadeComplete();
      }
    }
  }
  if (mCrossFading && mTime - mCrossFadeStart >= skTransitionTime && mState != kS_Loaded && mState != kS_Ended) {
    RestartTransition();
  }
  const bool simulate = mType == kT_Elevator || mIndex == kWTI_Second;
  const bool finished = mType == kT_Text ? mTextFinished : mTime >= mCrossFadeStart + skTransitionTime;
  if (mState == kS_Loaded && finished) {
    mState = kS_Ended;
    if (simulate) {
      CStateManagerIOWin::TimerTick(tick, queue);
    }
    return kMR_Normal;
  }
  if (mState == kS_Ended) {
    mTime = 0.f;
    mType = kT_None;
    ForEachTransition([](CWorldTransitionGOC& transition, CStateManager& mgr) { transition.OnTransitionEnded(mgr); });
  }
  if (simulate) {
    CStateManagerIOWin::TimerTick(tick, queue);
  }
  return mIndex == kWTI_Second && mState == kS_Loaded ? kMR_Exit : kMR_Normal;
}

void CWorldTransitionIOWin::BeginCrossFade() {
  mCrossFading = true;
  mCrossFadeStart = mTime;
  if (mIndex == kWTI_Second) {
    ForEachTransition(
        [](CWorldTransitionGOC& transition, CStateManager& mgr) { transition.OnBeginSecondaryAnimation(mgr); });
  }
}

void CWorldTransitionIOWin::DRSUpdate() {
  // One of the suits costs more to draw.
  const CDataEnumValue suit(NCOMPILE_TIME_CRC32::crc32guid("0436e2af-1436-4e2d-bef6-43b6d398a085"));
  mPerformanceHint->mDynamicResolution.mExplicit.mScale = mSuit == suit ? 0.7f : 0.825f;
  DRSEnable();
}

void CWorldTransitionIOWin::NotifyCrossFadeComplete() {
  mCrossFadeComplete = true;
  DRSDisable();
  if (mIndex == kWTI_First) {
    ForEachTransition(
        [](CWorldTransitionGOC& transition, CStateManager& mgr) { transition.OnNotifyCrossFadeComplete(mgr); });
  }
}

// The next world isn't there yet: once more.
void CWorldTransitionIOWin::RestartTransition() {
  mCrossFading = false;
  mCrossFadeComplete = false;
  mCrossFadeStart = mTime + skCrossFadeDelay;
  ForEachTransition([this](CWorldTransitionGOC& transition, CStateManager& mgr) {
    if (mDirection == kED_Up) {
      transition.OnBeginTransitionUp(mgr);
    } else {
      transition.OnBeginTransitionDown(mgr);
    }
    UpdatePlayerSuitInternal(mSuit);
    UpdatePlayerWeaponInternal(mBeam);
    transition.OnBeginPrimaryAnimation(mgr);
  });
}

CIOWin::EMessageResult CWorldTransitionIOWin::QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType,
                                                           CArchitectureQueue& queue) {
  if (mPerformanceHintAdded && mPerformanceHint.get() != nullptr && mStateManager.get() != nullptr) {
    mStateManager->GameData()->PerformanceHintManager().RemovePerformanceHint(*mPerformanceHint);
    mPerformanceHintAdded = false;
  }
  // While something is shown it stays, until the next game is loaded.
  if (mType != kT_None) {
    mState = kS_Loading;
    return kMR_Normal;
  }
  CreateUnloader(queue);
  return kMR_RemoveIOWin;
}

void CWorldTransitionIOWin::CreateUnloader(CArchitectureQueue& queue) {
  TStateManagers mgrs;
  mgrs[5 + mIndex] = mStateManager;
  queue.Push(NArchMsg::CreateMsg_CreateIOWin(IOWinPriorities::EIOWinMsgPriority(14),
                                             IOWinPriorities::EIOWinDrawPriority(2),
                                             rstl::make_ncrc_ptr< CWorldTransitionUnloaderIOWin >(mgrs)));
}

CIOWin::EMessageResult CWorldTransitionIOWin::PrepareForShutdown(CArchitectureQueue& queue) {
  CreateUnloader(queue);
  return kMR_RemoveIOWin;
}

void CWorldTransitionIOWin::DRSDisable() {
  if (mPerformanceHintAdded && mStateManager.get() != nullptr) {
    mStateManager->GameData()->PerformanceHintManager().RemovePerformanceHint(*mPerformanceHint);
  }
  mPerformanceHintAdded = false;
}

void CWorldTransitionIOWin::DRSEnable() {
  if (!mPerformanceHintAdded && mStateManager.get() != nullptr) {
    mPerformanceHint->mDynamicResolution.mExplicit.mTransition = 0;
    mPerformanceHint->mPriority = 10;
    mPerformanceHint->mDynamicResolution.mMode = NDynamicResolution::kM_Explicit;
    mStateManager->GameData()->PerformanceHintManager().AddPerformanceHint(*mPerformanceHint);
    mPerformanceHintAdded = true;
  }
}

CIOWin::EMessageResult CWorldTransitionIOWin::UpdateRenderState(float dt, CArchitectureQueue& queue) {
  // The first scene stands still behind the second one.
  const bool exit =
      mIndex == kWTI_Second && IsReady() && mType != kT_None && mState != kS_Starting && mState != kS_Ended;
  EMessageResult result = kMR_Normal;
  if (WillDrawInternal()) {
    result = CStateManagerIOWin::UpdateRenderState(dt, queue);
  }
  return exit ? kMR_Exit : result;
}
