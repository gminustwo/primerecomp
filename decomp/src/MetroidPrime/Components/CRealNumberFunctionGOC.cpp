#include "MetroidPrime/Components/CRealNumberFunctionGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRealNumberGOC.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealNumberFunction.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Input = {0xf2833aa4};
static const NScriptMsg::EScriptLink skSL_Output = {0x3308e76e};
static const EComponentInterfaceType skRealNumberInterface = EComponentInterfaceType(0xd855b36e);

enum { kRNF_Sum, kRNF_Product, kRNF_Minimum, kRNF_Maximum };

COMPONENT_CASTS_SOURCE(CRealNumberFunctionGOC, 0x2cdaf986)

CRealNumberFunctionGOC::CRealNumberFunctionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CRealNumberFunctionGOC, 0x2cdaf986)

COMPONENT_INTERFACE_SOURCE(CRealNumberFunctionGOC, 0x2cdaf986)

void CRealNumberFunctionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

CRealNumberFunctionGOC::~CRealNumberFunctionGOC() {}

void CRealNumberFunctionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  InitializeOutput(mgr);
}

void CRealNumberFunctionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CalculateOutputValue(mgr);
  }
}

void CRealNumberFunctionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mInputSlots.clear();
}

void CRealNumberFunctionGOC::OnInputValueChangedEvent(CStateManager& mgr) {
  if (IsReallyActive()) {
    CalculateOutputValue(mgr);
  }
}

void CRealNumberFunctionGOC::InitializeOutput(CStateManager& mgr) {
  NGOCIter::CLinkedComponentRange inputs =
      LinkedComponentRange(mgr.GetObjectManager(), skSL_Input, skRealNumberInterface, nullptr);
  mInputSlots.reserve(rstl::distance(inputs.begin(), inputs.end()));
  for (const TUniqueId& id : inputs) {
    if (CRealNumberGOC* const number = CRealNumberGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      mInputSlots.push_back(number->ConnectValueChangedEvent(
          TFunctorR< void, CStateManager& >(this, &CRealNumberFunctionGOC::OnInputValueChangedEvent)));
    }
  }
  CalculateOutputValue(mgr);
}

void CRealNumberFunctionGOC::CalculateOutputValue(CStateManager& mgr) {
  const TUniqueId outputId = FindLinkedComponent_if(mgr.GetObjectManager(), skSL_Output, skRealNumberInterface,
                                                    NGOCUtils::CIsActiveGOCPredicate());
  CRealNumberGOC* const output = static_cast< CRealNumberGOC* >(mgr.ObjectManager().ComponentById(outputId));
  if (output == nullptr) {
    return;
  }
  const NGOCUtils::CIsActiveGOCPredicate isActive;
  NGOCIter::CLinkedComponentRange inputs =
      LinkedComponentRange(mgr.GetObjectManager(), skSL_Input, skRealNumberInterface, &isActive);
  float result = 0.f;
  switch (int(Properties< SLdrRealNumberFunction >().mRealNumberFunctionType)) {
  case kRNF_Sum:
    for (const TUniqueId& id : inputs) {
      if (const CGameObjectComponent* const input = mgr.GetObjectManager().GetComponentById(id)) {
        result += static_cast< const CRealNumberGOC* >(input)->GetValue();
      }
    }
    break;
  case kRNF_Product: {
    float product = 1.f;
    bool any = false;
    for (const TUniqueId& id : inputs) {
      if (const CGameObjectComponent* const input = mgr.GetObjectManager().GetComponentById(id)) {
        product *= static_cast< const CRealNumberGOC* >(input)->GetValue();
        any = true;
      }
    }
    result = any ? product : 0.f;
    break;
  }
  case kRNF_Minimum: {
    float minimum = __FLT_MAX__;
    bool any = false;
    for (const TUniqueId& id : inputs) {
      if (const CGameObjectComponent* const input = mgr.GetObjectManager().GetComponentById(id)) {
        minimum = CMath::FastMin(static_cast< const CRealNumberGOC* >(input)->GetValue(), minimum);
        any = true;
      }
    }
    result = any ? minimum : 0.f;
    break;
  }
  case kRNF_Maximum: {
    float maximum = -__FLT_MAX__;
    bool any = false;
    for (const TUniqueId& id : inputs) {
      if (const CGameObjectComponent* const input = mgr.GetObjectManager().GetComponentById(id)) {
        maximum = CMath::FastMax(static_cast< const CRealNumberGOC* >(input)->GetValue(), maximum);
        any = true;
      }
    }
    result = any ? maximum : 0.f;
    break;
  }
  }
  output->SetValue(mgr, result);
}

COMPONENT_CONSTRUCT(CRealNumberFunctionGOC)
COMPONENT_SIZE(CRealNumberFunctionGOC)
