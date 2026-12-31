#include "MetroidPrime/Components/CRealNumberComparisonGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CBooleanGOC.hpp"
#include "MetroidPrime/Components/CRealNumberGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealNumberComparison.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Left = {0x9ae42085};
static const NScriptMsg::EScriptLink skSL_Right = {0xb87ca9b5};
static const NScriptMsg::EScriptLink skSL_Output = {0x85ca63e3};
static const EComponentInterfaceType skRealNumberInterface = EComponentInterfaceType(0xd855b36e);
static const EComponentInterfaceType skBooleanInterface = EComponentInterfaceType(0x05dd288e);

enum { kRO_Equal, kRO_NotEqual, kRO_Greater, kRO_GreaterOrEqual, kRO_Less, kRO_LessOrEqual };

COMPONENT_CASTS_SOURCE(CRealNumberComparisonGOC, 0xbc121d69)

CRealNumberComparisonGOC::CRealNumberComparisonGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CRealNumberComparisonGOC, 0xbc121d69)

COMPONENT_INTERFACE_SOURCE(CRealNumberComparisonGOC, 0xbc121d69)

void CRealNumberComparisonGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CRealNumberComparisonGOC::~CRealNumberComparisonGOC() {}

void CRealNumberComparisonGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  InitializeOutput(mgr);
}

void CRealNumberComparisonGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CalculateOutputValue(mgr);
  }
}

void CRealNumberComparisonGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mInputSlots.clear();
}

void CRealNumberComparisonGOC::OnInputValueChangedEvent(CStateManager& mgr) {
  if (IsReallyActive()) {
    CalculateOutputValue(mgr);
  }
}

void CRealNumberComparisonGOC::InitializeOutput(CStateManager& mgr) {
  NGOCIter::CLinkedComponentRange left =
      LinkedComponentRange(mgr.GetObjectManager(), skSL_Left, skRealNumberInterface, nullptr);
  NGOCIter::CLinkedComponentRange right =
      LinkedComponentRange(mgr.GetObjectManager(), skSL_Right, skRealNumberInterface, nullptr);
  mInputSlots.reserve(rstl::distance(left.begin(), left.end()) + rstl::distance(right.begin(), right.end()));
  AddInputRange(mgr, left);
  AddInputRange(mgr, right);
  if (IsReallyActive()) {
    CalculateOutputValue(mgr);
  }
}

void CRealNumberComparisonGOC::AddInputRange(CStateManager& mgr, NGOCIter::CLinkedComponentRange& range) {
  for (const TUniqueId& id : range) {
    if (CRealNumberGOC* const number = CRealNumberGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      mInputSlots.push_back(number->ConnectValueChangedEvent(
          TFunctorR< void, CStateManager& >(this, &CRealNumberComparisonGOC::OnInputValueChangedEvent)));
    }
  }
}

inline const CRealNumberGOC* CRealNumberComparisonGOC::GetInput(const CStateManager& mgr,
                                                                NScriptMsg::EScriptLink link) const {
  const TUniqueId id = FindLinkedComponent_if(mgr.GetObjectManager(), link, skRealNumberInterface,
                                              NGOCUtils::CIsActiveGOCPredicate());
  return static_cast< const CRealNumberGOC* >(mgr.GetObjectManager().GetComponentById(id));
}

void CRealNumberComparisonGOC::CalculateOutputValue(CStateManager& mgr) {
  const TUniqueId outputId = FindLinkedComponent_if(mgr.GetObjectManager(), skSL_Output, skBooleanInterface,
                                                    NGOCUtils::CIsActiveGOCPredicate());
  CBooleanGOC* const output = static_cast< CBooleanGOC* >(mgr.ObjectManager().ComponentById(outputId));
  if (output == nullptr) {
    return;
  }
  const CRealNumberGOC* const left = GetInput(mgr, skSL_Left);
  const CRealNumberGOC* const right = left != nullptr ? GetInput(mgr, skSL_Right) : nullptr;
  bool result = false;
  if (right != nullptr) {
    const float a = left->GetValue();
    const float b = right->GetValue();
    switch (int(Properties< SLdrRealNumberComparison >().mRelationalOperator)) {
    case kRO_Equal:
      result = __builtin_fabsf(a - b) < __FLT_EPSILON__;
      break;
    case kRO_NotEqual:
      result = !(__builtin_fabsf(a - b) < __FLT_EPSILON__);
      break;
    case kRO_Greater:
      result = a > b && !(__builtin_fabsf(a - b) < __FLT_EPSILON__);
      break;
    case kRO_GreaterOrEqual:
      result = a >= b || __builtin_fabsf(b - a) < __FLT_EPSILON__;
      break;
    case kRO_Less:
      result = a < b && !(__builtin_fabsf(a - b) < __FLT_EPSILON__);
      break;
    case kRO_LessOrEqual:
      result = a <= b || __builtin_fabsf(b - a) < __FLT_EPSILON__;
      break;
    }
  }
  output->SetState(mgr, result);
}

COMPONENT_CONSTRUCT(CRealNumberComparisonGOC)
COMPONENT_SIZE(CRealNumberComparisonGOC)
