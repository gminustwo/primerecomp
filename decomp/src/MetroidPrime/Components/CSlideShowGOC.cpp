#include "MetroidPrime/Components/CSlideShowGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/CUIRelayGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLabelActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSlideShow.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderTexture.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Finished = {0x2ec3e092};
static const NScriptMsg::EScriptEvent skSE_FrameFinished = {0xd2a7bbbe};
static const NScriptMsg::EScriptLink skSL_Render = {0xce601faa};
static const NScriptMsg::EScriptLink skSL_Subtitles = {0x0c888d46};
static const ELdrLabelPositionId skSubtitlePosition = ELdrLabelPositionId(10);

COMPONENT_CASTS_SOURCE(CSlideShowGOC, 0x7a6ed813)

COMPONENT_TYPE_SOURCE(CSlideShowGOC, 0x7a6ed813)

COMPONENT_INTERFACE_SOURCE(CSlideShowGOC, 0x7a6ed813)

void CSlideShowGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 0x66e0d23c:
    OnAction_Stop(mgr, msg);
    break;
  case 0x7c55d6c9:
    OnAction_SkipFrame(mgr, msg);
    break;
  case 0x9f0b19c5:
    OnAction_SkipAll(mgr, msg);
    break;
  case 0xe5685f6b:
    OnAction_ResetAndStart(mgr, msg);
    break;
  }
}

void CSlideShowGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSlideShowGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

CSlideShowGOC::CSlideShowGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CSlideShowGOC::Think)
, mRenderId(kInvalidUniqueId)
, mSubtitleId(kInvalidUniqueId)
, mPlaying(false)
, mFinished(false)
, mFrame(0)
, mTime(-1.f) {}

CSlideShowGOC::~CSlideShowGOC() {}

void CSlideShowGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPlaying) {
    StopPlaying(mgr);
  }
  mThinkSlot.Disconnect();
}

void CSlideShowGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mThinkSlot.SetActive(true);
    mPlaying = true;
    mFinished = false;
    mTime = 0.f;
    SetToFrame(mgr, 0);
  }
}

void CSlideShowGOC::OnAction_SkipFrame(CStateManager& mgr, const CScriptMsg& msg) {
  const SLdrSlideShow& properties = Properties< SLdrSlideShow >();
  float time = mTime;
  if (properties.x44_ && mFrame > 0) {
    time -= AsReal(properties.x8_[mFrame - 1].x38_);
  }
  if (time > AsReal(properties.x3c_)) {
    mTime = properties.x44_ ? AsReal(properties.x8_[mFrame].x38_) : 0.f;
    NextFrame(mgr);
  }
}

void CSlideShowGOC::OnAction_SkipAll(CStateManager& mgr, const CScriptMsg& msg) {
  const SLdrSlideShow& properties = Properties< SLdrSlideShow >();
  float time = mTime;
  if (!properties.x44_) {
    for (int i = 0; i < mFrame; ++i) {
      time += AsReal(properties.x8_[i].x38_);
    }
  }
  if (time > AsReal(properties.x40_)) {
    StopPlaying(mgr);
  }
}

void CSlideShowGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopPlaying(mgr);
  }
}

void CSlideShowGOC::Think(CStateManager& mgr, float dt) {
  mTime += dt;
  const SLdrSlideShow& properties = Properties< SLdrSlideShow >();
  const float end = AsReal(properties.x8_[mFrame].x38_);
  if (mTime >= end) {
    if (!properties.x44_) {
      mTime -= end;
    }
    NextFrame(mgr);
  }
}

void CSlideShowGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mRenderId = FindLinkedObject(mgr.GetObjectManager(), skSL_Render);
  mSubtitleId = FindLinkedObject(mgr.GetObjectManager(), skSL_Subtitles);
  EntityGOC()->SetTransform(CTransform4f::skIdentity);
  EntityGOC()->SetTranslation(Properties< SLdrSlideShow >().x30_);
}

void CSlideShowGOC::StopPlaying(CStateManager& mgr) {
  if (mPlaying && !mFinished) {
    QueueScriptMsgs(skSE_Finished, mgr);
  }
  SetImage(mgr, CObjectId::Invalid());
  SetSubtitle(mgr, rstl::string());
  StopSound();
  mThinkSlot.SetActive(false);
  mPlaying = false;
  mFinished = false;
}

void CSlideShowGOC::SetToFrame(CStateManager& mgr, int frame) {
  if (frame >= int(Properties< SLdrSlideShow >().x8_.size())) {
    StopPlaying(mgr);
    return;
  }
  mFrame = frame;
  SetImage(mgr, Properties< SLdrSlideShow >().x8_[mFrame].x0_);
  SetSubtitle(mgr, Properties< SLdrSlideShow >().x8_[mFrame].x10_);
  SetSound(Properties< SLdrSlideShow >().x8_[mFrame].x28_);
}

void CSlideShowGOC::NextFrame(CStateManager& mgr) {
  if (mFinished) {
    return;
  }
  QueueScriptMsgs(skSE_FrameFinished, mgr);
  const int next = mFrame + 1;
  const SLdrSlideShow& properties = Properties< SLdrSlideShow >();
  if (next < int(properties.x8_.size())) {
    SetToFrame(mgr, next);
  } else if (properties.x45_) {
    mFinished = true;
    QueueScriptMsgs(skSE_Finished, mgr);
    mThinkSlot.SetActive(false);
  } else {
    StopPlaying(mgr);
  }
}

void CSlideShowGOC::SetImage(CStateManager& mgr, CObjectId texture) {
  CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRenderId));
  if (render == nullptr || render->RenderMethod() == nullptr) {
    return;
  }
  if (CRenderTexture* const method = render->RenderMethod()->AsRenderTexture()) {
    method->SetOverrideTexture(texture, mgr, *render);
  }
}

void CSlideShowGOC::SetSubtitle(CStateManager& mgr, rstl::string text) {
  if (CUIRelayGOC* const relay = CUIRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSubtitleId))) {
    SLdrLabelActionPayload payload;
    payload.mLabelPositionId = skSubtitlePosition;
    if (text.empty()) {
      relay->HideLabel(mgr, payload);
    } else {
      payload.x8_ = text;
      relay->ShowLabel(mgr, payload);
    }
  }
}

void CSlideShowGOC::SetSound(CObjectId sound) {
  mSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, sound, EntityGOC()->GetAreaAssetId());
  if (mSound.valid()) {
    StopSound();
    if (!mSoundHandle.IsValid() || !mSoundHandle.IsPlaying()) {
      mSoundHandle = NEntityUtils::Play2DSound(*EntityGOC(), ***mSound, 1.f);
    }
  }
}

void CSlideShowGOC::StopSound() {
  if (mSoundHandle.IsValid() && mSoundHandle.IsPlaying()) {
    mSoundHandle.Stop();
  }
}

COMPONENT_CONSTRUCT(CSlideShowGOC)
COMPONENT_SIZE(CSlideShowGOC)
