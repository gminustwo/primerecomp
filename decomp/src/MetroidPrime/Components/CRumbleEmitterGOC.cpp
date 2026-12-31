#include "MetroidPrime/Components/CRumbleEmitterGOC.hpp"

#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Input/CVibration.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRumbleActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRumbleEmitter.hpp"
#include "rstl/algorithm.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction kStartRumbleOneShot = {0xb8665fff};
static const NScriptMsg::EScriptEvent skSE_Looped = {0x267c8935};
static const NScriptMsg::EScriptEvent skSE_Finished = {0x2807e8ec};

typedef CRumbleManager::SRumbleEffectsDefinition SDefinition;
typedef rstl::pair< CRumbleManager::ERumbleDefinitionType, int > SEffect;

static inline const SEffect* FindEffect(const SDefinition& definition, const CDataEnumValue& effect) {
  const auto& keys = definition.mEffects.keys();
  const auto at = rstl::lower_bound(keys.begin(), keys.end(), effect, rstl::less< CDataEnumValue >());
  return at != keys.end() && !(effect < *at) ? &definition.mEffects.values()[int(at - keys.begin())] : nullptr;
}

static inline float LongerOf(float time, const CMayaSpline& spline) {
  return CMath::FastMax(time, spline.GetMaxTime());
}

COMPONENT_CASTS_SOURCE(CRumbleEmitterGOC, 0x224f782c)

COMPONENT_TYPE_SOURCE(CRumbleEmitterGOC, 0x224f782c)

COMPONENT_INTERFACE_SOURCE(CRumbleEmitterGOC, 0x224f782c)

void CRumbleEmitterGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CRumbleEmitterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

NScriptMsg::EScriptAction CRumbleEmitterGOC::GetStartRumbleOneShotAction() {
  return kStartRumbleOneShot;
}

CRumbleEmitterGOC::CRumbleEmitterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CRumbleEmitterGOC::Think)
, mEffect(CDataEnumValue::Invalid())
, mTime(0.f)
, mPlaying(false)
, mLoop(false)
, mStopAtEnd(false)
, mStrength(1.f)
, mLeft{1.f, 1.f, 1.f, 1.f}
, mRight{1.f, 1.f, 1.f, 1.f} {}

CRumbleEmitterGOC::~CRumbleEmitterGOC() {}

void CRumbleEmitterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xb8665fff:
    OnAction_StartRumbleOneShot(mgr, msg);
    break;
  case 0x9939530:
    OnAction_StartSpecifiedRumbleOneShot(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x8428199c:
    OnAction_StartSpecifiedRumblePlayForeverWithoutLoop(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xf02b9c78:
    OnAction_StartRumblePlayForeverWithoutLoop(mgr, msg);
    break;

  case 0xc95b017:
    OnAction_StartSpecifiedRumbleOneShotAtOriginator(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x1e03f710:
    OnAction_SetRightHighFrequencyModulation(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x2156f57b:
    OnAction_SetRightLowAmplitudeModulation(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x25053598:
    OnAction_StartSpecifiedRumbleOneShotWithIntensity(mgr, msg, PayloadOf< SLdrRumbleActionPayload >(msg));
    break;
  case 0x309e3113:
    OnAction_SetRightHighAmplitudeModulation(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x47d01246:
    OnAction_SetLeftHighFrequencyModulation(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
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
  case 0x75ec7c2d:
    OnAction_StopRumble(mgr, msg);
    break;
  case 0x7d395673:
    OnAction_SetLeftLowFrequencyModulation(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x9301c39a:
    OnAction_SetRightLowFrequencyModulation(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x9e054af8:
    OnAction_StartRumbleLoop(mgr, msg);
    break;
  case 0xa30fc0b2:
    OnAction_SetLeftHighAmplitudeModulation(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xe1c1f96b:
    OnAction_BreakLoop(mgr, msg);
    break;
  case 0xe20e559d:
    OnAction_SetLeftLowAmplitudeModulation(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xe5afe5d9:
    OnAction_StartSpecifiedRumbleLoop(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xfc331262:
    OnAction_ResumeRumble(mgr, msg);
    break;
  }
}

inline void CRumbleEmitterGOC::Prepare(bool loop, bool stopAtEnd, float strength) {
  mTime = 0.f;
  mPlaying = true;
  mLoop = loop;
  mStopAtEnd = stopAtEnd;
  mStrength = strength;
}

inline const CVector3f& CRumbleEmitterGOC::GetPosition() const {
  return mPosition.valid() ? *mPosition : GetEntityGOC()->Placement().mTranslation;
}

void CRumbleEmitterGOC::OnAction_StartRumbleOneShot(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    Prepare(false, true, 1.f);
    mPosition.clear();
    mThinkSlot.SetActive(true);
    StartRumble(mgr, Properties< SLdrRumbleEmitter >().x8_);
  }
}

void CRumbleEmitterGOC::OnAction_StartSpecifiedRumbleOneShot(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrDataEnumValueActionPayload& payload) {
  if (IsActive()) {
    Prepare(false, true, 1.f);
    mPosition.clear();
    mThinkSlot.SetActive(true);
    StartRumble(mgr, payload.mValue);
  }
}

void CRumbleEmitterGOC::OnAction_StartRumbleLoop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    Prepare(true, false, 1.f);
    mPosition.clear();
    mThinkSlot.SetActive(true);
    StartRumble(mgr, Properties< SLdrRumbleEmitter >().x8_);
  }
}

void CRumbleEmitterGOC::OnAction_StartSpecifiedRumbleLoop(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrDataEnumValueActionPayload& payload) {
  if (IsActive()) {
    Prepare(true, false, 1.f);
    mPosition.clear();
    mThinkSlot.SetActive(true);
    StartRumble(mgr, payload.mValue);
  }
}

void CRumbleEmitterGOC::OnAction_StartRumblePlayForeverWithoutLoop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    Prepare(false, false, 1.f);
    mPosition.clear();
    mThinkSlot.SetActive(true);
    StartRumble(mgr, Properties< SLdrRumbleEmitter >().x8_);
  }
}

void CRumbleEmitterGOC::OnAction_StartSpecifiedRumblePlayForeverWithoutLoop(
    CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload) {
  if (IsActive()) {
    Prepare(false, false, 1.f);
    mPosition.clear();
    mThinkSlot.SetActive(true);
    StartRumble(mgr, payload.mValue);
  }
}

void CRumbleEmitterGOC::OnAction_StartSpecifiedRumbleOneShotAtOriginator(
    CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload) {
  if (!IsActive()) {
    return;
  }
  Prepare(false, true, 1.f);
  const CGameObjectComponent* const originator = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  if (originator != nullptr && originator->GetEntityGOC() != nullptr) {
    mPosition = originator->GetEntityGOC()->Placement().mTranslation;
  } else {
    mPosition.clear();
  }
  mThinkSlot.SetActive(true);
  StartRumble(mgr, payload.mValue);
}

void CRumbleEmitterGOC::OnAction_StartSpecifiedRumbleOneShotWithIntensity(CStateManager& mgr, const CScriptMsg& msg,
                                                                          const SLdrRumbleActionPayload& payload) {
  if (IsActive()) {
    Prepare(false, true, payload.xc_);
    mPosition.clear();
    mThinkSlot.SetActive(true);
    StartRumble(mgr, payload.x8_);
  }
}

void CRumbleEmitterGOC::OnAction_BreakLoop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    mLoop = false;
    mStopAtEnd = true;
  }
}

void CRumbleEmitterGOC::OnAction_StopRumble(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    mPlaying = false;
    if (mVibration.get() != nullptr) {
      mVibration->SetPaused(true);
    }
    mThinkSlot.SetActive(false);
  }
}

void CRumbleEmitterGOC::OnAction_ResumeRumble(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsActive()) {
    mPlaying = true;
    if (mVibration.get() != nullptr) {
      mVibration->SetPaused(false);
    }
    mThinkSlot.SetActive(true);
  }
}

void CRumbleEmitterGOC::OnAction_SetLeftLowFrequencyModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                               const SLdrRealActionPayload& payload) {
  if (IsActive()) {
    mLeft.mLowFrequency = payload.mValue;
  }
}

void CRumbleEmitterGOC::OnAction_SetLeftLowAmplitudeModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                               const SLdrRealActionPayload& payload) {
  if (IsActive()) {
    mLeft.mLowAmplitude = payload.mValue;
  }
}

void CRumbleEmitterGOC::OnAction_SetLeftHighFrequencyModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                                const SLdrRealActionPayload& payload) {
  if (IsActive()) {
    mLeft.mHighFrequency = payload.mValue;
  }
}

void CRumbleEmitterGOC::OnAction_SetLeftHighAmplitudeModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                                const SLdrRealActionPayload& payload) {
  if (IsActive()) {
    mLeft.mHighAmplitude = payload.mValue;
  }
}

void CRumbleEmitterGOC::OnAction_SetRightLowFrequencyModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                                const SLdrRealActionPayload& payload) {
  if (IsActive()) {
    mRight.mLowFrequency = payload.mValue;
  }
}

void CRumbleEmitterGOC::OnAction_SetRightLowAmplitudeModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                                const SLdrRealActionPayload& payload) {
  if (IsActive()) {
    mRight.mLowAmplitude = payload.mValue;
  }
}

void CRumbleEmitterGOC::OnAction_SetRightHighFrequencyModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrRealActionPayload& payload) {
  if (IsActive()) {
    mRight.mHighFrequency = payload.mValue;
  }
}

void CRumbleEmitterGOC::OnAction_SetRightHighAmplitudeModulation(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrRealActionPayload& payload) {
  if (IsActive()) {
    mRight.mHighAmplitude = payload.mValue;
  }
}

void CRumbleEmitterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool playing = mPlaying && IsActive();
  if (mVibration.get() != nullptr) {
    mVibration->SetPaused(!playing);
  }
  mThinkSlot.SetActive(playing);
}

void CRumbleEmitterGOC::StartRumble(CStateManager& mgr, const CDataEnumValue& effect) {
  mEffect = effect;
  mVibration.reset();
  CRumbleManagerList& rumble = *mgr.RumbleManagers();
  const rstl::rc_ptr< SDefinition > definition = rumble.GetRumbleEffectsDefinition();
  if (!definition) {
    return;
  }
  const SEffect* const found = FindEffect(*definition, mEffect);
  if (found == nullptr) {
    return;
  }
  const IController::EVibrationType type = IController::EVibrationType(mLoop);
  switch (found->first) {
  case CRumbleManager::kRDT_BinaryVibration: {
    const CRumbleManager::SAttenuatedBinaryVibrationDefinition& vibration = definition->mVibrations[found->second];
    const CVector3f& position = GetPosition();
    mVibration = CVibration::Create(*gpResourceStore, vibration.mVibration, GetEntityGOC()->GetAreaAssetId());
    if (mVibration.get() != nullptr) {
      rumble.Vibrate(mgr, *mVibration, NPlayerState::EPlayerIndex(0), type, vibration.mHighAttenuation,
                     vibration.mLowAttenuation, mLeft, mRight, position, CRumbleManager::kRLT_Camera);
    }
    break;
  }
  case CRumbleManager::kRDT_GlobalBinaryVibration:
    mVibration = CVibration::Create(*gpResourceStore, definition->mGlobalVibrations[found->second].mVibration,
                                    GetEntityGOC()->GetAreaAssetId());
    if (mVibration.get() != nullptr) {
      rumble.VibrateGlobal(mgr, *mVibration, NPlayerState::EPlayerIndex(0), type, mLeft, mRight);
    }
    break;
  default:
    break;
  }
}

void CRumbleEmitterGOC::Think(CStateManager& mgr, float dt) {
  CRumbleManagerList& rumble = *mgr.RumbleManagers();
  const rstl::rc_ptr< SDefinition > definition = rumble.GetRumbleEffectsDefinition();
  if (!definition) {
    mPlaying = false;
    mThinkSlot.SetActive(false);
    return;
  }
  float length = 0.f;
  float loopStart = 0.f;
  if (const SEffect* const found = FindEffect(*definition, mEffect)) {
    switch (found->first) {
    case CRumbleManager::kRDT_BinaryVibration:
    case CRumbleManager::kRDT_GlobalBinaryVibration:
      if (mVibration.get() == nullptr) {
        mPlaying = false;
        mThinkSlot.SetActive(false);
        break;
      }
      mTime = mVibration->GetCurrentTime();
      length = mVibration->GetDuration();
      if (found->first == CRumbleManager::kRDT_GlobalBinaryVibration) {
        rumble.UpdateGlobalVibration(mgr, *mVibration, NPlayerState::EPlayerIndex(0), mLeft, mRight);
      } else {
        const CRumbleManager::SAttenuatedBinaryVibrationDefinition& vibration = definition->mVibrations[found->second];
        rumble.UpdateVibration(mgr, *mVibration, NPlayerState::EPlayerIndex(0), vibration.mHighAttenuation,
                               vibration.mLowAttenuation, mLeft, mRight, GetPosition(), CRumbleManager::kRLT_Camera);
      }
      break;
    case CRumbleManager::kRDT_Effect: {
      const CRumbleManager::SAttenuatedEffectDefinition& curves = definition->mCurves[found->second];
      loopStart = curves.mLoopStart;
      if (mLoop && curves.mLoopEnd >= 0.f) {
        length = curves.mLoopEnd;
      } else {
        length = curves.x38_.GetMaxTime();
        length = LongerOf(length, curves.x0_);
        length = LongerOf(length, curves.xa8_);
        length = LongerOf(length, curves.x70_);
      }
      const float a = curves.x0_.EvaluateAt(mTime, nullptr);
      const float b = curves.x38_.EvaluateAt(mTime, nullptr) * mStrength;
      const float c = curves.x70_.EvaluateAt(mTime, nullptr);
      const float d = curves.xa8_.EvaluateAt(mTime, nullptr) * mStrength;
      rumble.RumbleSingleFrame(mgr, NPlayerState::EPlayerIndex(0), a, b, c, d, curves.mHighAttenuation,
                               curves.mLowAttenuation, mLeft, mRight, GetPosition(), CRumbleManager::kRLT_Camera);
      break;
    }
    case CRumbleManager::kRDT_GlobalEffect: {
      const CRumbleManager::SGlobalEffectDefinition& curves = definition->mGlobalCurves[found->second];
      loopStart = curves.mLoopStart;
      if (mLoop && curves.mLoopEnd >= 0.f) {
        length = curves.mLoopEnd;
      } else {
        length = curves.x38_.GetMaxTime();
        length = LongerOf(length, curves.x0_);
        length = LongerOf(length, curves.xa8_);
        length = LongerOf(length, curves.x70_);
        length = LongerOf(length, curves.x118_);
        length = LongerOf(length, curves.xe0_);
        length = LongerOf(length, curves.x188_);
        length = LongerOf(length, curves.x150_);
      }
      NController::SLRAState left;
      left.mLowAmplitude = curves.xa8_.EvaluateAt(mTime, nullptr) * mStrength * mLeft.mLowAmplitude;
      left.mLowFrequency = curves.x70_.EvaluateAt(mTime, nullptr) * mStrength * mLeft.mLowFrequency;
      left.mHighAmplitude = curves.x38_.EvaluateAt(mTime, nullptr) * mStrength * mLeft.mHighAmplitude;
      left.mHighFrequency = curves.x0_.EvaluateAt(mTime, nullptr) * mStrength * mLeft.mHighFrequency;
      NController::SLRAState right;
      right.mLowAmplitude = curves.x188_.EvaluateAt(mTime, nullptr) * mStrength * mRight.mLowAmplitude;
      right.mLowFrequency = curves.x150_.EvaluateAt(mTime, nullptr) * mStrength * mRight.mLowFrequency;
      right.mHighAmplitude = curves.x118_.EvaluateAt(mTime, nullptr) * mStrength * mRight.mHighAmplitude;
      right.mHighFrequency = curves.xe0_.EvaluateAt(mTime, nullptr) * mStrength * mRight.mHighFrequency;
      rumble.GlobalRumbleSingleFrame(mgr, NPlayerState::EPlayerIndex(0), left, right);
      break;
    }
    }
  } else {
    mPlaying = false;
    mThinkSlot.SetActive(false);
  }
  mTime += dt;
  if (!(length < mTime)) {
    return;
  }
  NScriptMsg::EScriptEvent event = skSE_Finished;
  if (mStopAtEnd) {
    mPlaying = false;
    mThinkSlot.SetActive(false);
  } else if (mLoop) {
    if (loopStart > 0.f) {
      if (loopStart < length) {
        loopStart += __builtin_fmodf(mTime - loopStart, length - loopStart);
      }
    } else {
      loopStart = length > 0.f ? __builtin_fmodf(mTime, length) : 0.f;
    }
    mTime = loopStart;
    event = skSE_Looped;
  } else {
    return;
  }
  QueueScriptMsgs(event, mgr);
}

COMPONENT_CONSTRUCT(CRumbleEmitterGOC)
COMPONENT_SIZE(CRumbleEmitterGOC)
