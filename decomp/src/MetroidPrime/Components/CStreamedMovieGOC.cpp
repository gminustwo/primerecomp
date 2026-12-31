#include "MetroidPrime/Components/CStreamedMovieGOC.hpp"

#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CScreenDimmingUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/IController.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CCinematicSkipIOWin.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CInputGenerator.hpp"
#include "MetroidPrime/CMovieIOWin.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectIdActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrStreamedMovie.hpp"

// The names are guesses.
static const uint skNoMovie = 0x7fffffff; // what CMovieIOWin gives when it has none
static const NScriptMsg::EScriptEvent skMovieStarted = {0x362add44};
static const NScriptMsg::EScriptEvent skMovieLoaded = {0xca720d25};
static const NScriptMsg::EScriptEvent skMovieNearlyOver = {0x0a7cba15};
static const NScriptMsg::EScriptEvent skMovieOver = {0xfcf4b587};
static const NScriptMsg::EScriptEvent skNoMovieFile = {0x4d17cf8b};

COMPONENT_CASTS_SOURCE(CStreamedMovieGOC, 0xbff963d2)

CStreamedMovieGOC::CStreamedMovieGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CStreamedMovieGOC::Think)
, mMovie(Properties< SLdrStreamedMovie >().x8_)
, mSkipState(kSS_None)
, mNoInputTime(0.f)
, mVolume(NAxal::ConvertDbToSaturatedScale(Properties< SLdrStreamedMovie >().x1c_))
, mLoadDelay(0.f)
, mMovieHandle(skNoMovie)
, mDimmingDisabled(false)
, mPauseRequested(false)
, mSentLoaded(false)
, mSentStarted(false)
, mSentNearlyOver(false)
, mSentOver(false) {}

CStreamedMovieGOC::~CStreamedMovieGOC() {}

COMPONENT_TYPE_SOURCE(CStreamedMovieGOC, 0xbff963d2)

COMPONENT_INTERFACE_SOURCE(CStreamedMovieGOC, 0xbff963d2)

void CStreamedMovieGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xdbcb278:
    OnAction_Stop(mgr, msg);
    break;
  case 0x30b31a80:
    OnAction_Skip(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xa1b812c2:
    OnAction_Play(mgr, msg);
    break;
  case 0xad251123:
    OnAction_Unload(mgr, msg);
    break;
  case 0xfeb42693:
    OnAction_SetMovie(mgr, msg, PayloadOf< SLdrObjectIdActionPayload >(msg));
    break;
  case 0xfef0a66d:
    OnAction_Load(mgr, msg);
    break;
  }
}

void CStreamedMovieGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  Unload(mgr);
  mThinkSlot.Disconnect();
}

void CStreamedMovieGOC::OnAction_Load(CStateManager& mgr, const CScriptMsg& msg) { Load(mgr); }

void CStreamedMovieGOC::OnAction_Unload(CStateManager& mgr, const CScriptMsg& msg) { Unload(mgr); }

void CStreamedMovieGOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) { Play(mgr); }

void CStreamedMovieGOC::OnAction_Skip(CStateManager& mgr, const CScriptMsg& msg,
                                      const SLdrBoolActionPayload& payload) {
  Skip(mgr, payload.x8_);
}

void CStreamedMovieGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) { Stop(mgr); }

void CStreamedMovieGOC::OnAction_SetMovie(CStateManager& mgr, const CScriptMsg& msg,
                                          const SLdrObjectIdActionPayload& payload) {
  if (!IsMovieActive()) {
    mMovie = payload.x8_;
    ValidateMovieFile();
  }
}

void CStreamedMovieGOC::Think(CStateManager& mgr, float dt) {
  if (mLoadDelay > 0.f) {
    const float left = mLoadDelay - dt;
    mLoadDelay = CMath::FastMax(0.f, left);
    if (mLoadDelay == 0.f) {
      LoadMovie(mgr);
    }
  }
  float noInputTime = 0.f;
  if (AsReal(Properties< SLdrStreamedMovie >().x20_) != 0.f) {
    noInputTime = GetNoInputTime(mgr, dt);
  }
  if (Properties< SLdrStreamedMovie >().x28_ && mLoadDelay == 0.f && !IsMovieActive()) {
    Load(mgr);
  }
  if (!IsMovieActive() || CMovieIOWin::IsMovieLoading(mMovieHandle) || CMovieIOWin::IsLater(mMovieHandle)) {
    return;
  }
  if (!mSentLoaded) {
    QueueScriptMsgs(skMovieLoaded, mgr);
    mSentLoaded = true;
  }
  const bool playing = CMovieIOWin::IsMoviePlaying(mMovieHandle);
  const SLdrStreamedMovie& properties = Properties< SLdrStreamedMovie >();
  if (!playing && properties.x28_ && noInputTime >= AsReal(properties.x20_)) {
    Play(mgr);
  }
  const bool nearlyOver = CMovieIOWin::IsNearEnding(
      long(__builtin_floor(double(Properties< SLdrStreamedMovie >().x18_) * 1000000.0 + 0.5)));
  bool over = CMovieIOWin::IsNearEnding(0) || (mSentStarted && !playing);
  if (playing) {
    if (!mSentStarted) {
      StopVariousThingsForPlayback(mgr);
      QueueScriptMsgs(skMovieStarted, mgr);
      mSentStarted = true;
    }
    bool skip = false;
    switch (mSkipState) {
    case kSS_None:
      if (!mSentNearlyOver && nearlyOver) {
        QueueScriptMsgs(skMovieNearlyOver, mgr);
        mSentNearlyOver = true;
        mSkipState = kSS_NearlyOver;
      }
      skip = Properties< SLdrStreamedMovie >().x28_ && GetAnyInputThisFrame();
      break;
    case kSS_Requested:
      mgr.GameInstanceState()->TransitionRequests().CreateCinematicSkip();
      mSkipState = kSS_FadingOut;
      break;
    case kSS_FadingOut:
      if (CCinematicSkipIOWin::Instance() == nullptr || !CCinematicSkipIOWin::Instance()->IsCovered()) {
        break;
      }
      mSkipState = kSS_Covered;
      // fallthrough
    case kSS_Covered:
    case kSS_AtOnce:
      skip = true;
      break;
    case kSS_NearlyOver:
      break;
    }
    if (skip) {
      CMovieIOWin::Skip();
      Unload(mgr);
      over = true;
    }
  }
  if (!mSentOver && over) {
    QueueScriptMsgs(skMovieOver, mgr);
    mSentOver = true;
  }
  UpdateFunctorState(IsReallyActive());
}

void CStreamedMovieGOC::UpdateFunctorState(bool active) {
  mThinkSlot.SetActive(active && (IsMovieActive() || Properties< SLdrStreamedMovie >().x28_));
}

void CStreamedMovieGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  UpdateFunctorState(active);
  if (active) {
    ValidateMovieFile();
  } else if (IsMovieActive()) {
    Unload(mgr);
  }
}

void CStreamedMovieGOC::ValidateMovieFile() {
  if (IsMovieFileValid() &&
      !gpResourceStore->HasObject(CObjectTag('FMV0', mMovie, CObjectId::Invalid(), nullptr))) {
    mMovie = CObjectId::Invalid();
  }
}

bool CStreamedMovieGOC::IsMovieActive() const { return mMovieHandle != skNoMovie; }

void CStreamedMovieGOC::Unload(CStateManager& mgr) {
  mLoadDelay = 0.f;
  if (IsMovieActive()) {
    CMovieIOWin::Remove(mMovieHandle);
    mMovieHandle = skNoMovie;
    mgr.GameInstanceState()->TransitionRequests().CloseCurrentTransition(true);
    mSentLoaded = false;
    ResumeVariousThingsAfterPlayback(mgr);
  }
  UpdateFunctorState(IsReallyActive());
}

void CStreamedMovieGOC::Load(CStateManager& mgr) {
  const SLdrStreamedMovie& properties = Properties< SLdrStreamedMovie >();
  if (AsReal(properties.x24_) > 0.f && AsReal(properties.x20_) > AsReal(properties.x24_)) {
    mLoadDelay = EntityGOC()->GetArea()->Random().RangeF(0.f, 0.5f) + AsReal(Properties< SLdrStreamedMovie >().x24_);
  } else {
    mLoadDelay = 0.f;
    LoadMovie(mgr);
  }
}

void CStreamedMovieGOC::Play(CStateManager& mgr) {
  if (IsReallyActive() && !CMovieIOWin::IsMoviePlaying(mMovieHandle) && CMovieIOWin::IsNext(mMovieHandle) &&
      !CMovieIOWin::IsPlaying()) {
    CMovieIOWin::Play();
  }
  UpdateFunctorState(IsReallyActive());
}

void CStreamedMovieGOC::Skip(CStateManager& mgr, bool atOnce) {
  if (IsReallyActive() && CMovieIOWin::IsMoviePlaying(mMovieHandle) && mSkipState == kSS_None) {
    mSkipState = atOnce ? kSS_AtOnce : kSS_Requested;
  }
  UpdateFunctorState(IsReallyActive());
}

void CStreamedMovieGOC::Stop(CStateManager& mgr) {
  if (IsReallyActive()) {
    CMovieIOWin::Stop();
    Unload(mgr);
  }
  UpdateFunctorState(IsReallyActive());
}

bool CStreamedMovieGOC::IsMovieFileValid() const { return mMovie != CObjectId::Invalid(); }

void CStreamedMovieGOC::LoadMovie(CStateManager& mgr) {
  if (!IsReallyActive() || IsMovieActive()) {
    return;
  }
  if (!IsMovieFileValid()) {
    QueueScriptMsgs(skNoMovieFile, mgr);
    return;
  }
  mMovieHandle = CMovieIOWin::Append(mMovie, mVolume, Properties< SLdrStreamedMovie >().x29_);
  mSkipState = kSS_None;
  mSentStarted = false;
  mSentNearlyOver = false;
  mSentOver = false;
  UpdateFunctorState(true);
}

void CStreamedMovieGOC::ResumeVariousThingsAfterPlayback(CStateManager& mgr) {
  if (Properties< SLdrStreamedMovie >().x2a_ && mDimmingDisabled) {
    mDimmingDisabled = false;
    CScreenDimmingUtil::EnableScreenDimming();
  }
  if (mPauseRequested) {
    mgr.GameInstanceState()->PauseState().ReleasePause();
    mPauseRequested = false;
  }
}

float CStreamedMovieGOC::GetNoInputTime(CStateManager& mgr, float dt) {
  const bool input = GetAnyInputThisFrame();
  if (Properties< SLdrStreamedMovie >().x28_ && (input || CMovieIOWin::IsMoviePlaying(mMovieHandle))) {
    mNoInputTime = 0.f;
  } else {
    mNoInputTime += dt;
  }
  return mNoInputTime;
}

void CStreamedMovieGOC::StopVariousThingsForPlayback(CStateManager& mgr) {
  if (Properties< SLdrStreamedMovie >().x2a_ && !mDimmingDisabled) {
    mDimmingDisabled = true;
    CScreenDimmingUtil::DisableScreenDimming();
  }
  if (!mPauseRequested) {
    mgr.GameInstanceState()->PauseState().RequestPause();
    mPauseRequested = true;
  }
}

bool CStreamedMovieGOC::GetAnyInputThisFrame() {
  const IController* controller = CInputGenerator::GetControllerPtr();
  if (controller != nullptr) {
    for (uint i = 0; i < uint(controller->GetMaximumDeviceCount()); ++i) {
      if (controller->CheckForButtonInput(i)) {
        return true;
      }
    }
  }
  return false;
}

void CStreamedMovieGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateFunctorState(IsReallyActive());
}

COMPONENT_CONSTRUCT(CStreamedMovieGOC)
COMPONENT_SIZE(CStreamedMovieGOC)
