#include "MetroidPrime/Components/CColorSamplerGOC.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CColorModifierGOC.hpp"
#include "MetroidPrime/NColorModifierUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColorSampler.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSource = {0x2cdeefc9};
static const NScriptMsg::EScriptLink skTargets = {0x47a3b1d2};

COMPONENT_CASTS_SOURCE(CColorSamplerGOC, 0x12931ce3)

CColorSamplerGOC::~CColorSamplerGOC() {}

COMPONENT_TYPE_SOURCE(CColorSamplerGOC, 0x12931ce3)

COMPONENT_INTERFACE_SOURCE(CColorSamplerGOC, 0x12931ce3)

void CColorSamplerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x380b1b23:
    OnAction_ActivateAutoColorSampling(mgr, msg);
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
  case 0xb5074cd8:
    OnAction_SampleColor(mgr, msg);
    break;
  case 0xfdf41184:
    OnAction_DeactivateAutoColorSampling(mgr, msg);
    break;
  }
}

void CColorSamplerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CColorSamplerGOC::CColorSamplerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CColorSamplerGOC::Think)
, mAutoSampling(Properties< SLdrColorSampler >().x8_)
, mSourceId(TUniqueId(~0u)) {}

void CColorSamplerGOC::OnAction_SampleColor(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    UpdateTargetColors(mgr);
  }
}

void CColorSamplerGOC::OnAction_ActivateAutoColorSampling(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mAutoSampling = true;
    if (!mThinkSlot.IsActive()) {
      mThinkSlot.SetActive(true);
    }
    UpdateTargetColors(mgr);
  }
}

void CColorSamplerGOC::OnAction_DeactivateAutoColorSampling(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mAutoSampling = false;
    if (mThinkSlot.IsActive()) {
      mThinkSlot.SetActive(false);
    }
  }
}

void CColorSamplerGOC::Think(CStateManager& mgr, float dt) {
  if (mAutoSampling) {
    UpdateTargetColors(mgr);
  } else {
    mThinkSlot.SetActive(false);
  }
}

void CColorSamplerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive() && mAutoSampling);
}

void CColorSamplerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateModifyTargets(mgr);
}

void CColorSamplerGOC::UpdateModifyTargets(CStateManager& mgr) {
  mSourceId = FindLinkedComponent(mgr.ObjectManager(), skSource, EComponentInterfaceType(0xb85d6790));
}

void CColorSamplerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && mAutoSampling);
}

void CColorSamplerGOC::UpdateTargetColors(CStateManager& mgr) {
  if (const CColorModifierGOC* const source =
          CColorModifierGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSourceId))) {
    const CColor4f color = source->GetColorAtCurrentTime();
    NColorModifierUtils::ApplyNewColor(mgr, color, source->GetColorModifierMode(), *this, skTargets);
  }
}

COMPONENT_CONSTRUCT(CColorSamplerGOC)
COMPONENT_SIZE(CColorSamplerGOC)
