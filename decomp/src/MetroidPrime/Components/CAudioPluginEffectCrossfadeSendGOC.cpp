#include "MetroidPrime/Components/CAudioPluginEffectCrossfadeSendGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAudioPluginEffectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectCrossfadeSend.hpp"

static NScriptMsg::EScriptEvent skListenerEntered = {0x3e42003};
static NScriptMsg::EScriptEvent skListenerLeft = {0x4af3f171};
static NScriptMsg::EScriptEvent skAtStart = {0xcff55292};
static NScriptMsg::EScriptEvent skAtEnd = {0x95df014c};
static NScriptMsg::EScriptLink skEffects = {0xd5015d51};
static NScriptMsg::EScriptLink skEffectsBehind = {0xa76c870b};
static NScriptMsg::EScriptLink skPhase = {0xd28c68a};

static const EComponentInterfaceType kEffectType = EComponentInterfaceType(0x57312ed0);

COMPONENT_CASTS_SOURCE(CAudioPluginEffectCrossfadeSendGOC, 0xc5bfd655)

COMPONENT_TYPE_SOURCE(CAudioPluginEffectCrossfadeSendGOC, 0xc5bfd655)

COMPONENT_INTERFACE_SOURCE(CAudioPluginEffectCrossfadeSendGOC, 0xc5bfd655)

CAudioPluginEffectCrossfadeSendGOC::CAudioPluginEffectCrossfadeSendGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAudioPluginEffectCrossfadeSendGOC::Think)
, mTransformChangedCallbackSlot(*this, &CAudioPluginEffectCrossfadeSendGOC::TransformChangedCallback)
, mStarted(Properties< SLdrAudioPluginEffectCrossfadeSend >().x48_)
, mEnabled(false)
, mListenerInside(false)
, mMoved(false)
, mBox(CTransform4f::skIdentity, CVector3f::skZeroVector)
, mBoxTurned(CTransform4f::skIdentity, CVector3f::skZeroVector)
, mPhase(0.f) {}

CAudioPluginEffectCrossfadeSendGOC::~CAudioPluginEffectCrossfadeSendGOC() {}

void CAudioPluginEffectCrossfadeSendGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mPhaseUtil.reset();
  }
  Disable(mgr);
  mThinkSlot.Disconnect();
  mTransformChangedCallbackSlot.Disconnect();
}

void CAudioPluginEffectCrossfadeSendGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mStarted = true;
    Enable(mgr);
  }
}

void CAudioPluginEffectCrossfadeSendGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mStarted = false;
    Disable(mgr);
  }
}

void CAudioPluginEffectCrossfadeSendGOC::Think(CStateManager& mgr, float dt) {
  if (mMoved) {
    ParameterizeLinkedEffects(mgr);
    mMoved = false;
  }
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  const CVector3f position = player != nullptr ? player->Placement().mTranslation
                                               : CAudioManager::GetListenerTransform().GetTranslation();
  const bool inside = mBox.PointInside(position);
  if (!mListenerInside) {
    if (!inside) {
      return;
    }
    ListenerEnter(mgr);
  }
  const SLdrAudioCrossfadeSettings& settings =
      Properties< SLdrAudioPluginEffectCrossfadeSend >().mAudioCrossfadeSettings;
  const CTransform4f& xf = mBox.GetTransform();
  const float along = CVector3f::Dot(xf.GetColumn(2), position - xf.GetTranslation());
  const float phase = along / mBox.GetSize().GetZ() * 0.5f + 0.5f;
  const float before = mPhase;
  float min = 0.f;
  float max = 1.f;
  switch (int(settings.mAudioCrossfadeMode)) {
  case 0:
    mPhase = settings.mSpline.EvaluateAt(phase, nullptr);
    min = settings.mSpline.GetMinTime();
    max = settings.mSpline.GetMaxTime();
    break;
  case 1:
    mPhase = CMath::SqrtF(CMath::FastMin(CMath::FastMax(0.f, phase), 1.f));
    break;
  default:
    mPhase = phase;
    break;
  }
  UpdatePhaseResponders(mgr);
  if (before > min && mPhase <= min) {
    QueueScriptMsgs(skAtStart, mgr);
  } else if (before < max && mPhase >= max) {
    QueueScriptMsgs(skAtEnd, mgr);
  }
  if (!inside) {
    ListenerExit(mgr);
  }
}

void CAudioPluginEffectCrossfadeSendGOC::TransformChangedCallback(const CEntityGOC& entity) {
  ComputeBoundingOBBoxes();
  mMoved = true;
}

void CAudioPluginEffectCrossfadeSendGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mPhaseUtil.get() != nullptr) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, mPhase, msg.GetOriginator(), -1, CPhaseDriverUtil::TTags());
    }
    if (mStarted) {
      Enable(mgr);
    }
  } else {
    if (mPhaseUtil.get() != nullptr) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    }
    Disable(mgr);
  }
}

void CAudioPluginEffectCrossfadeSendGOC::Enable(CStateManager& mgr) {
  if (!mEnabled) {
    mEnabled = true;
    ParameterizeLinkedEffects(mgr);
    mThinkSlot.SetActive(true);
  }
}

void CAudioPluginEffectCrossfadeSendGOC::Disable(CStateManager& mgr) {
  if (mEnabled) {
    for (const TUniqueId& id : mEffects) {
      if (CAudioPluginEffectGOC* const effect =
              CAudioPluginEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
        effect->RemoveFadeInShape();
      }
    }
    for (const TUniqueId& id : mEffectsBehind) {
      if (CAudioPluginEffectGOC* const effect =
              CAudioPluginEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
        effect->RemoveFadeInShape();
      }
    }
    mEnabled = false;
    ListenerExit(mgr);
  }
  mThinkSlot.SetActive(false);
}

void CAudioPluginEffectCrossfadeSendGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ComputeBoundingOBBoxes();
  FindLinkedEffects(mgr);
  RebuildPhaseUtil(mgr);
  if (IsReallyActive() && mStarted) {
    Enable(mgr);
  }
  UpdatePhaseResponders(mgr);
}

void CAudioPluginEffectCrossfadeSendGOC::ComputeBoundingOBBoxes() {
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  const CTransform4f turned = placement.mTransform * CTransform4f::RotateY(CRelAngle::FromRadians(3.1415927f));
  const CVector3f extents = placement.mScale * 0.5f;
  mBox = COBBox(placement.mTransform, extents);
  mBoxTurned = COBBox(turned, extents);
}

void CAudioPluginEffectCrossfadeSendGOC::FindLinkedEffects(CStateManager& mgr) {
  FindLinkedComponents(mgr.GetObjectManager(), skEffects, kEffectType, mEffects);
  FindLinkedComponents(mgr.GetObjectManager(), skEffectsBehind, kEffectType, mEffectsBehind);
}

void CAudioPluginEffectCrossfadeSendGOC::RebuildPhaseUtil(CStateManager& mgr) {
  if (mPhaseUtil.get() == nullptr) {
    mPhaseUtil.reset(NEW CPhaseDriverUtil());
  }
  if (HasLinkedObject(mgr.GetObjectManager(), skPhase)) {
    mPhaseUtil->ClearCachedEntries();
    mPhaseUtil->AddCacheEntriesByLink(mgr, *this, skPhase);
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, mPhase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
    }
  } else {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CAudioPluginEffectCrossfadeSendGOC::UpdatePhaseResponders(CStateManager& mgr) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, mPhase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
  }
}

static inline void Parameterize(CAudioPluginEffectGOC& effect, const COBBox& box,
                                const SLdrAudioCrossfadeSettings& settings) {
  effect.SetFadeInShape(box);
  switch (int(settings.mAudioCrossfadeMode)) {
  case 0:
    effect.SetFadeInCurve(settings.mSpline);
    break;
  case 1:
    effect.SetFadeInCurve(CMayaSpline());
    break;
  }
}

void CAudioPluginEffectCrossfadeSendGOC::ParameterizeLinkedEffects(CStateManager& mgr) {
  const SLdrAudioCrossfadeSettings& settings =
      Properties< SLdrAudioPluginEffectCrossfadeSend >().mAudioCrossfadeSettings;
  for (const TUniqueId& id : mEffects) {
    if (CAudioPluginEffectGOC* const effect =
            CAudioPluginEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      Parameterize(*effect, mBox, settings);
    }
  }
  for (const TUniqueId& id : mEffectsBehind) {
    if (CAudioPluginEffectGOC* const effect =
            CAudioPluginEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      Parameterize(*effect, mBoxTurned, settings);
    }
  }
}

void CAudioPluginEffectCrossfadeSendGOC::ListenerExit(CStateManager& mgr) {
  if (mListenerInside) {
    QueueScriptMsgs(skListenerLeft, mgr);
    mListenerInside = false;
  }
}

void CAudioPluginEffectCrossfadeSendGOC::ListenerEnter(CStateManager& mgr) {
  if (!mListenerInside) {
    QueueScriptMsgs(skListenerEntered, mgr);
    mListenerInside = true;
  }
}

void CAudioPluginEffectCrossfadeSendGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4499d202:
    OnAction_Start(mgr, msg);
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
  case 0xca5eabe7:
    OnAction_Stop(mgr, msg);
    break;
  }
}

void CAudioPluginEffectCrossfadeSendGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  mTransformChangedCallbackSlot.SetActive(false);
}

COMPONENT_CONSTRUCT(CAudioPluginEffectCrossfadeSendGOC)
COMPONENT_SIZE(CAudioPluginEffectCrossfadeSendGOC)
