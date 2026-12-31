#include "MetroidPrime/Components/CAnalogDriverGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorKeyframeGOC.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnalogDriver.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethodVisitor.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Started = {0xfb5fb0ee};
static const NScriptMsg::EScriptEvent skSE_Stopped = {0x2bbe919f};
static const NScriptMsg::EScriptLink skSL_SplineMotion = {0xe6698e68};
static const NScriptMsg::EScriptLink skSL_GridTarget = {0x8bdb4c24};
static const NScriptMsg::EScriptLink skSL_PhaseTarget = {0x8d9172cb};
static const EComponentInterfaceType skSplineMotionInterface = EComponentInterfaceType(0x2c4f2d31);
static const EComponentInterfaceType skActorKeyframeInterface = EComponentInterfaceType(0x1fb9af22);

static const float skEpsilon = 0.00001f;

namespace {
class CSetGridVisitor : public IRenderMethodVisitorNc {
public:
  inline explicit CSetGridVisitor(const CVector2f& parameters) : mParameters(parameters) {}
  void Visit(CStateManager& mgr, IRenderMethod& method) override {
    if (CChar* const character = method.Character()) {
      const rstl::optional_object< int > anim = character->GetRightMostAnimationId();
      if (anim.valid()) {
        character->SetGridParameters(*anim, mParameters);
      }
    }
  }

private:
  CVector2f mParameters;
};

class CSetPhaseVisitor : public IRenderMethodVisitorNc {
public:
  inline explicit CSetPhaseVisitor(float phase) : mPhase(phase) {}
  void Visit(CStateManager& mgr, IRenderMethod& method) override {
    if (CChar* const character = method.Character()) {
      character->SetPhase(double(mPhase));
    }
  }

private:
  float mPhase;
};
} // namespace

static inline CActorKeyframeGOC* KeyframeOf(CStateManagerObject& objects, const CEntityGOC& entity) {
  return CActorKeyframeGOC::CastToPtr(
      objects.ComponentById(entity.GetFirstComponentByInterfaceType(objects, skActorKeyframeInterface)));
}

COMPONENT_CASTS_SOURCE(CAnalogDriverGOC, 0xdec78ecb)

COMPONENT_TYPE_SOURCE(CAnalogDriverGOC, 0xdec78ecb)

COMPONENT_INTERFACE_SOURCE(CAnalogDriverGOC, 0xdec78ecb)

void CAnalogDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x103458b7:
    OnAction_PulseBackward(mgr, msg);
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
  case 0x4e6349c1:
    OnAction_EnableControllerInput(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xa41b7232:
    OnAction_LockMinRate(mgr, msg);
    break;
  case 0xa4ee1058:
    OnAction_UnlockMaxRate(mgr, msg);
    break;
  case 0xb6f7b491:
    OnAction_UnlockMinRate(mgr, msg);
    break;
  case 0xbcdc8f28:
    OnAction_LockMaxRate(mgr, msg);
    break;
  case 0xd0160b5c:
    OnAction_DisableControllerInput(mgr, msg);
    break;
  case 0xf89e2fb4:
    OnAction_PulseForward(mgr, msg);
    break;
  }
}

void CAnalogDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CAnalogDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CAnalogDriverGOC::OnAction_EnableControllerInput(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mIgnoresController = false;
  }
}

void CAnalogDriverGOC::OnAction_DisableControllerInput(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mIgnoresController = true;
  }
}

void CAnalogDriverGOC::OnAction_PulseForward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mForwardPulse = Properties< SLdrAnalogDriver >().xb0_.GetDuration();
  }
}

void CAnalogDriverGOC::OnAction_PulseBackward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mBackwardPulse = Properties< SLdrAnalogDriver >().xb0_.GetDuration();
  }
}

void CAnalogDriverGOC::OnAction_LockMaxRate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMaxRateLocked = true;
  }
}

void CAnalogDriverGOC::OnAction_UnlockMaxRate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMaxRateLocked = false;
  }
}

void CAnalogDriverGOC::OnAction_LockMinRate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMinRateLocked = true;
  }
}

void CAnalogDriverGOC::OnAction_UnlockMinRate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMinRateLocked = false;
  }
}

CAnalogDriverGOC::CAnalogDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAnalogDriverGOC::Think)
, mTime(0.f)
, mRate(0.f)
, mIdleTime(0.f)
, mIdleStart(0.f)
, mForwardPulse(0.f)
, mBackwardPulse(0.f)
, mMinRateLocked(true)
, mMaxRateLocked(true)
, mIgnoresController(Properties< SLdrAnalogDriver >().x147_) {}

CAnalogDriverGOC::~CAnalogDriverGOC() {}

void CAnalogDriverGOC::Think(CStateManager& mgr, float dt) {
  const float previousRate = mRate;
  float input = 0.f;
  float other = 0.f;
  if (!mIgnoresController) {
    input = mgr.GetCommandFrame().GetAnalogInput(Properties< SLdrAnalogDriver >().x120_, mgr.GetFinalInput(),
                                                 CCommandFrame::kFM_Filtered);
    other = mgr.GetCommandFrame().GetAnalogInput(Properties< SLdrAnalogDriver >().x124_, mgr.GetFinalInput(),
                                                 CCommandFrame::kFM_Filtered);
  }
  const SLdrAnalogDriver& properties = Properties< SLdrAnalogDriver >();
  if (properties.x148_) {
    mRate = input >= 0.f ? input * properties.x138_ : input * __builtin_fabsf(properties.x13c_);
  } else if (!(properties.x149_ && other * other + input * input < 0.0225f)) {
    mIdleTime = 0.f;
    const CMayaSpline& acceleration = input * mRate >= 0.f ? properties.x40_ : properties.x78_;
    mRate = mRate + acceleration.EvaluateAt(input, nullptr) * dt;
  } else if ((!(mForwardPulse <= 0.f) || !(mBackwardPulse <= 0.f)) && properties.x14c_) {
    mIdleTime = 0.f;
  } else {
    // Runs down, or goes back to where it was, by a curve.
    const float factor = properties.xe8_.EvaluateAt(mIdleTime, nullptr);
    const SLdrAnalogDriver& after = Properties< SLdrAnalogDriver >();
    const float idleTime = mIdleTime;
    if (after.x14b_) {
      if (idleTime == 0.f) {
        mIdleStart = mRate;
      }
      mRate = factor * (after.x14a_ ? mRate : mIdleStart);
    } else {
      if (idleTime == 0.f) {
        mIdleStart = mTime;
      }
      const float place = factor * (after.x14a_ ? mTime : mIdleStart);
      mRate = mRate + after.x140_ * ((place - mTime) * ReciprocalEstimateF(dt) - mRate);
    }
    mIdleTime = idleTime + dt;
  }
  if (mForwardPulse > 0.f) {
    const CMayaSpline& pulse = Properties< SLdrAnalogDriver >().xb0_;
    mRate = mRate + pulse.EvaluateAt(pulse.GetDuration() - mForwardPulse, nullptr) * dt;
    mForwardPulse = mForwardPulse - dt;
  }
  if (mBackwardPulse > 0.f) {
    const CMayaSpline& pulse = Properties< SLdrAnalogDriver >().xb0_;
    mRate = mRate - pulse.EvaluateAt(pulse.GetDuration() - mBackwardPulse, nullptr) * dt;
    mBackwardPulse = mBackwardPulse - dt;
  }
  if (mMaxRateLocked) {
    mRate = CMath::FastMin(Properties< SLdrAnalogDriver >().x138_, mRate);
  }
  if (mMinRateLocked) {
    mRate = CMath::FastMax(Properties< SLdrAnalogDriver >().x13c_, mRate);
  }
  const bool stoodStill = __builtin_fabsf(previousRate) < skEpsilon;
  const bool standsStill = __builtin_fabsf(mRate) < skEpsilon;
  if (!stoodStill && standsStill) {
    QueueScriptMsgs(skSE_Stopped, mgr);
    mRate = 0.f;
  } else if (stoodStill && !standsStill) {
    QueueScriptMsgs(skSE_Started, mgr);
  }

  // The rate can be the speed along a path.
  float scale = 1.f;
  if (Properties< SLdrAnalogDriver >().x14d_ && Properties< SLdrAnalogDriver >().x144_ &&
      !Properties< SLdrAnalogDriver >().x145_ && mSplineMotions.size() == 1) {
    if (const CSplineMotionGOC* const motion =
            CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSplineMotions[0]))) {
      if (const CPathControlGOC* const path = motion->GetPathControl(mgr)) {
        scale = ReciprocalEstimateF(path->GetSpline().GetLength());
      }
    }
  }
  const CMayaSpline& curve = Properties< SLdrAnalogDriver >().x8_;
  mTime = mTime + scale * mRate * dt;
  const float first = curve.GetMinTime();
  const float last = curve.GetMaxTime();
  if (mTime < first) {
    if (curve.GetPreInfinity() == 0) {
      mTime = first;
      if (mRate < 0.f) {
        mRate = 0.f;
      }
    } else {
      mTime = last - first + mTime;
    }
  } else if (mTime > last) {
    if (curve.GetPostInfinity() == 0) {
      mTime = last;
      if (mRate > 0.f) {
        mRate = 0.f;
      }
    } else {
      mTime = mTime - (last - first);
    }
  }
  const float value = curve.EvaluateAt(mTime, nullptr);
  if (Properties< SLdrAnalogDriver >().x144_) {
    for (const TUniqueId& id : mSplineMotions) {
      if (CSplineMotionGOC* const motion = CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
        motion->SetTimePercentage(mgr, value, CSplineMotionGOC::kSTMD_FromChange, CSplineMotionGOC::kSTFTU_No);
      }
    }
  }
  if (Properties< SLdrAnalogDriver >().x145_) {
    const float from = AsReal(Properties< SLdrAnalogDriver >().x128_);
    const CVector2f parameters(from + value * (Properties< SLdrAnalogDriver >().x12c_ - from), 0.f);
    for (const TUniqueId& id : mGridTargets) {
      const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
      CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
      if (entity == nullptr) {
        continue;
      }
      if (CActorKeyframeGOC* const keyframe = KeyframeOf(mgr.ObjectManager(), *entity)) {
        keyframe->SetGridParametersForCurrentAnimation(mgr, parameters);
      }
      if (entity->HasRenderMethod()) {
        CSetGridVisitor visitor(parameters);
        entity->VisitRenderMethodsNc(mgr, visitor);
      }
    }
  }
  if (Properties< SLdrAnalogDriver >().x146_) {
    const float from = AsReal(Properties< SLdrAnalogDriver >().x130_);
    const float phase =
        CMath::Clamp(0.f, from + value * (Properties< SLdrAnalogDriver >().x134_ - from), 1.f);
    for (const TUniqueId& id : mPhaseTargets) {
      const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
      CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
      if (entity == nullptr) {
        continue;
      }
      if (CActorKeyframeGOC* const keyframe = KeyframeOf(mgr.ObjectManager(), *entity)) {
        keyframe->SetPhaseForCurrentAnimation(mgr, phase);
      }
      if (entity->HasRenderMethod()) {
        CSetPhaseVisitor visitor(phase);
        entity->VisitRenderMethodsNc(mgr, visitor);
      }
    }
  }
}

void CAnalogDriverGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RebuildScriptDataCache(mgr);
}

void CAnalogDriverGOC::RebuildScriptDataCache(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  FindLinkedComponents(objects, skSL_SplineMotion, skSplineMotionInterface, mSplineMotions);
  FindLinkedObjects(objects, skSL_GridTarget, mGridTargets);
  FindLinkedObjects(objects, skSL_PhaseTarget, mPhaseTargets);
  CGameArea* const area = EntityGOC()->GetArea();
  const TUniqueId* const end = mSplineMotions.data() + mSplineMotions.size();
  for (const TUniqueId* it = mSplineMotions.data(); it != end; ++it) {
    if (CSplineMotionGOC* const motion = CSplineMotionGOC::CastToPtr(objects.ComponentById(*it))) {
      motion->SetUseExternalTime(mgr, true);
      area->QueueScriptMsg(CScriptMsg::Create(CSplineMotionGOC::GetResetToInitialTimeAndStartAction(), GetUniqueId(),
                                              motion->GetUniqueId(), rstl::rc_ptr< const SLdrActionPayload >(),
                                              NScriptMsg::skNoEvent));
    }
  }
}

void CAnalogDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (!active) {
    mRate = 0.f;
  } else if (Properties< SLdrAnalogDriver >().x144_ && !Properties< SLdrAnalogDriver >().x145_ &&
             mSplineMotions.size() == 1) {
    if (const CSplineMotionGOC* const motion =
            CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSplineMotions[0]))) {
      const CMayaSpline& curve = Properties< SLdrAnalogDriver >().x8_;
      float time;
      if (curve.FindFirstSolution(motion->GetTimePercentage(), time)) {
        mTime = time;
      }
    }
  }
}

COMPONENT_CONSTRUCT(CAnalogDriverGOC)
COMPONENT_SIZE(CAnalogDriverGOC)
