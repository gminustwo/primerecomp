#include "MetroidPrime/Components/CLevelDarkenerGOC.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGroupGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLevelDarkener.hpp"

// The name is a guess.
static const NScriptMsg::EScriptLink skSL_RenderGroup = {0x80ccbfb6};

static inline float RateOf(float time) {
  return time > __FLT_EPSILON__ ? FastReciprocalF(time) : 10000.f;
}

COMPONENT_CASTS_SOURCE(CLevelDarkenerGOC, 0xbd040603)

CLevelDarkenerGOC::~CLevelDarkenerGOC() {}

COMPONENT_TYPE_SOURCE(CLevelDarkenerGOC, 0xbd040603)

COMPONENT_INTERFACE_SOURCE(CLevelDarkenerGOC, 0xbd040603)

void CLevelDarkenerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x509ca3af:
    OnAction_Decrement(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xbdd4ae97:
    OnAction_Increment(mgr, msg);
    break;
  }
}

void CLevelDarkenerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

CLevelDarkenerGOC::CLevelDarkenerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CLevelDarkenerGOC::Think)
, mRate(RateOf(Properties< SLdrLevelDarkener >().x18_))
, mAmount(0.f)
, mTarget(0.f)
, mChanging(false)
, mDarkening(false) {}

void CLevelDarkenerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mDarkening) {
    SetDarkenAmountExternal(mgr, 0.f);
  }
  mThinkSlot.Disconnect();
}

void CLevelDarkenerGOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTarget = 1.f;
  }
}

void CLevelDarkenerGOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTarget = 0.f;
  }
}

void CLevelDarkenerGOC::Think(CStateManager& mgr, float dt) {
  if (!mChanging) {
    if (mTarget == mAmount) {
      return;
    }
    SetDarkenerEnabled(mgr, true);
    mChanging = true;
  }
  if (mTarget > mAmount) {
    const float next = mAmount + mRate * dt;
    mAmount = next > mTarget ? mTarget : next;
  } else if (mTarget < mAmount) {
    const float next = mAmount - mRate * dt;
    mAmount = next < mTarget ? mTarget : next;
  }
  SetDarkenAmountExternal(mgr, mAmount);
  if (mChanging && mAmount == mTarget) {
    if (mAmount == 0.f) {
      SetDarkenerEnabled(mgr, false);
    }
    mChanging = false;
  }
}

void CLevelDarkenerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (Properties< SLdrLevelDarkener >().x1c_) {
    mAmount = 0.999f; // so that the first frame still turns it on
    mTarget = 1.f;
  }
}

void CLevelDarkenerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (!active && mDarkening) {
    SetDarkenAmountExternal(mgr, 0.f);
  }
}

void CLevelDarkenerGOC::SetDarkenAmountExternal(CStateManager& mgr, float amount) {
  const CColor4f& color = Properties< SLdrLevelDarkener >().x8_;
  mgr.SceneManager()->SetCover(color, color.GetAlpha() * amount);
}

void CLevelDarkenerGOC::SetDarkenerEnabled(CStateManager& mgr, bool enable) {
  mDarkening = enable;
  if (CRenderGroupGOC* const group = CRenderGroupGOC::CastToPtr(
          mgr.ObjectManager().ComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_RenderGroup)))) {
    group->EnableRenderGroup(mgr, enable);
  }
}

COMPONENT_CONSTRUCT(CLevelDarkenerGOC)
COMPONENT_SIZE(CLevelDarkenerGOC)
