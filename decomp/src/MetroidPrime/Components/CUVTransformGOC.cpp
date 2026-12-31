#include "MetroidPrime/Components/CUVTransformGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUVTransform.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethodVisitor.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0x61db5dda};
static const NScriptMsg::EScriptEvent skSE_ReachedBeginning = {0xb82d69cb};
static const NScriptMsg::EScriptLink skTargetLink = {0x3989b703};

namespace {
class CSetPhaseVisitor : public IRenderMethodVisitorNc {
public:
  inline explicit CSetPhaseVisitor(float phase) : mPhase(phase) {}
  void Visit(CStateManager& mgr, IRenderMethod& method) override {
    method.SetAnimUvPhase(mPhase);
    method.SetAnimUvRate(0.f);
  }

private:
  float mPhase;
};

class CSetRateVisitor : public IRenderMethodVisitorNc {
public:
  inline explicit CSetRateVisitor(float rate) : mRate(rate) {}
  void Visit(CStateManager& mgr, IRenderMethod& method) override { method.SetAnimUvRate(mRate); }

private:
  float mRate;
};
} // namespace

COMPONENT_CASTS_SOURCE(CUVTransformGOC, 0x6302bbb3)

CUVTransformGOC::CUVTransformGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CUVTransformGOC::Think)
, mDirection(kD_Forward)
, mTime(AsReal(Properties< SLdrUVTransform >().x40_))
, mRunning(false) {}

COMPONENT_TYPE_SOURCE(CUVTransformGOC, 0x6302bbb3)

COMPONENT_INTERFACE_SOURCE(CUVTransformGOC, 0x6302bbb3)

void CUVTransformGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x139d7d2e:
    OnAction_ResetAndStop(mgr, msg);
    break;
  case 0x140b0344:
    OnAction_SetToBeginning(mgr, msg);
    break;
  case 0x2d0c3414:
    OnAction_SetDirectionForward(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x48a56429:
    OnAction_SetTimeAndStop(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x5517eef8:
    OnAction_Start(mgr, msg);
    break;
  case 0x5625d467:
    OnAction_Reset(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x5fa6dded:
    OnAction_SetTime(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0x70f45935:
    OnAction_SetToEnd(mgr, msg);
    break;
  case 0x95960d6f:
    OnAction_SetDirectionBackward(mgr, msg);
    break;
  case 0xcb417e49:
    OnAction_ToggleDirection(mgr, msg);
    break;
  case 0xebcd7f0e:
    OnAction_SetTimeAndStart(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xfa01b85b:
    OnAction_Stop(mgr, msg);
    break;
  }
}

void CUVTransformGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CUVTransformGOC::~CUVTransformGOC() {}

void CUVTransformGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRunning = true;
    mThinkSlot.SetActive(true);
  }
}

void CUVTransformGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRunning = false;
    mThinkSlot.SetActive(false);
  }
}

void CUVTransformGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = 0.f;
    SetPhaseForSplineTime(mgr, mTime);
  }
}

void CUVTransformGOC::OnAction_ResetAndStop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = 0.f;
    SetPhaseForSplineTime(mgr, mTime);
    mRunning = false;
    mThinkSlot.SetActive(false);
  }
}

void CUVTransformGOC::OnAction_SetDirectionForward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mDirection = kD_Forward;
  }
}

void CUVTransformGOC::OnAction_SetDirectionBackward(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mDirection = kD_Backward;
  }
}

void CUVTransformGOC::OnAction_ToggleDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mDirection = mDirection == kD_Forward ? kD_Backward : kD_Forward;
  }
}

void CUVTransformGOC::OnAction_SetToBeginning(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = Properties< SLdrUVTransform >().mSpline.GetMinTime();
    SetPhaseForSplineTime(mgr, mTime);
  }
}

void CUVTransformGOC::OnAction_SetToEnd(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTime = Properties< SLdrUVTransform >().mSpline.GetMaxTime();
    SetPhaseForSplineTime(mgr, mTime);
  }
}

void CUVTransformGOC::OnAction_SetTime(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mTime = payload.mValue;
    SetPhaseForSplineTime(mgr, mTime);
  }
}

void CUVTransformGOC::OnAction_SetTimeAndStart(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    OnAction_SetTime(mgr, msg, payload);
    OnAction_Start(mgr, msg);
  }
}

void CUVTransformGOC::OnAction_SetTimeAndStop(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    OnAction_SetTime(mgr, msg, payload);
    OnAction_Stop(mgr, msg);
  }
}

void CUVTransformGOC::Think(CStateManager& mgr, float dt) {
  const float before = mTime;
  if (mDirection == kD_Forward) {
    mTime = before + dt;
    if (mTime >= Properties< SLdrUVTransform >().mSpline.GetMaxTime()) {
      mTime = Properties< SLdrUVTransform >().x4a_ ? mTime - Properties< SLdrUVTransform >().mSpline.GetMaxTime() : Properties< SLdrUVTransform >().mSpline.GetMaxTime();
      if (before < Properties< SLdrUVTransform >().mSpline.GetMaxTime()) {
        QueueScriptMsgs(skSE_ReachedEnd, mgr);
      }
    }
  } else {
    mTime = before - dt;
    if (mTime <= 0.f) {
      mTime = Properties< SLdrUVTransform >().x4a_ ? mTime + Properties< SLdrUVTransform >().mSpline.GetMaxTime() : 0.f;
      if (before > 0.f) {
        QueueScriptMsgs(skSE_ReachedBeginning, mgr);
      }
    }
  }
  SetPhaseForSplineTime(mgr, mTime);
}

void CUVTransformGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const float spread = AsReal(Properties< SLdrUVTransform >().x44_);
  if (spread > 0.f) {
    const float left = Properties< SLdrUVTransform >().mSpline.GetMaxTime() - AsReal(Properties< SLdrUVTransform >().x40_);
    mTime += EntityGOC()->GetArea()->Random().RangeF(0.f, CMath::FastMin(CMath::FastMax(0.f, spread), left));
  }
  UpdateTransformTargets(mgr);
  if (Properties< SLdrUVTransform >().x48_) {
    mRunning = true;
  }
}

void CUVTransformGOC::UpdateTransformTargets(CStateManager& mgr) {
  mTargets.clear();
  FindLinkedObjects(mgr.GetObjectManager(), skTargetLink, mTargets);
}

void CUVTransformGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkStatus();
}

void CUVTransformGOC::UpdateThinkStatus() { mThinkSlot.SetActive(ShouldThink()); }

void CUVTransformGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrUVTransform >().x49_) {
    SetRate(mgr, 0.f);
  }
}

void CUVTransformGOC::SetRate(CStateManager& mgr, float rate) {
  for (const TUniqueId& id : mTargets) {
    if (CGameObjectComponent* target = mgr.ObjectManager().ComponentById(id)) {
      if (CEntityGOC* entity = target->EntityGOC()) {
        CSetRateVisitor visitor(rate);
        entity->VisitRenderMethodsNc(mgr, visitor);
      }
    }
  }
}

void CUVTransformGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThinkStatus(); }

void CUVTransformGOC::SetPhaseForSplineTime(CStateManager& mgr, float time) {
  float phase = Properties< SLdrUVTransform >().mSpline.EvaluateAt(time, nullptr);
  if (!Properties< SLdrUVTransform >().x4a_) {
    phase = __builtin_fminf(phase, 0.99f); // one that doesn't repeat stops before it is back at the start
  }
  SetPhase(mgr, phase);
}

void CUVTransformGOC::SetPhaseExternal(CStateManager& mgr, float phase) {
  SetPhaseForSplineTime(mgr, Properties< SLdrUVTransform >().mSpline.GetMaxTime() * phase);
}

void CUVTransformGOC::SetTimeExternal(CStateManager& mgr, float time) {
  mTime = time;
  SetPhaseForSplineTime(mgr, mTime);
}

bool CUVTransformGOC::ShouldThink() const { return IsReallyActive() && mRunning; }

void CUVTransformGOC::SetPhase(CStateManager& mgr, float phase) {
  for (const TUniqueId& id : mTargets) {
    if (CGameObjectComponent* target = mgr.ObjectManager().ComponentById(id)) {
      if (CEntityGOC* entity = target->EntityGOC()) {
        CSetPhaseVisitor visitor(phase);
        entity->VisitRenderMethodsNc(mgr, visitor);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CUVTransformGOC)
COMPONENT_SIZE(CUVTransformGOC)
