#include "MetroidPrime/CConditionalTest.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CBooleanGOC.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/Components/CEnumerationGOC.hpp"
#include "MetroidPrime/Components/CRelayMemoryGOC.hpp"
#include "MetroidPrime/Components/CUIListViewGOC.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayConditionalTest.hpp"

// Only what this needs.
class CGameState {
public:
  const CPlayerState& GetPlayerState() const;
};

CConditionalTest::CConditionalTest(const CGameObjectComponent& component, EBooleanTest booleanTest,
                                   const CDataEnumValue& item, EArithmeticTest arithmeticTest, EInput input1,
                                   EInput input2, int amount, const CGuid& environmentVar1,
                                   const CGuid& environmentVar2, EProductionFlags flag)
: mBooleanTest(booleanTest)
, mItem(item)
, mArithmeticTest(arithmeticTest)
, mInput1(input1)
, mInput2(input2)
, mAmount(amount)
, mEnvironmentVar1(environmentVar1)
, mEnvironmentVar2(environmentVar2)
, mProductionFlag(flag)
, mSource1(kInvalidUniqueId)
, mSource2(kInvalidUniqueId) {}

CConditionalTest CConditionalTest::BuildConditionalTest(const SLdrRelayConditionalTest& data,
                                                        const CGameObjectComponent& component) {
  return CConditionalTest(component, EBooleanTest(data.mRelayConditional_BooleanTest), data.mPlayerItem,
                          EArithmeticTest(data.mRelayConditional_ArithmeticTest), EInput(data.mInput1),
                          EInput(data.mInput2), data.mAmount, data.mEnvironmentVar1, data.mEnvironmentVar2,
                          EProductionFlags(data.mRelayConditional_ProductionFlags));
}

bool CConditionalTest::PassesCondition(const CStateManager& mgr, const CGameObjectComponent& component) const {
  const rstl::optional_object< double > a = GetInputValue(mgr, component, mInput1, mSource1);
  const rstl::optional_object< double > b = GetInputValue(mgr, component, mInput2, mSource2);
  if (!a.valid() || !b.valid()) {
    return false;
  }
  // To the nearest 65536th.
  const long left = static_cast< long >(__builtin_floor(*a * 65536.0 + 0.5));
  const long right = static_cast< long >(__builtin_floor(*b * 65536.0 + 0.5));
  switch (mArithmeticTest) {
  case kAT_Equal:
    return left == right;
  case kAT_NotEqual:
    return left != right;
  case kAT_Greater:
    return left > right;
  case kAT_Less:
    return left < right;
  case kAT_GreaterOrEqual:
    return left >= right;
  case kAT_LessOrEqual:
    return left <= right;
  }
  return false;
}

rstl::optional_object< double > CConditionalTest::GetInputValue(const CStateManager& mgr,
                                                                const CGameObjectComponent& component, EInput input,
                                                                TUniqueId source) const {
  switch (input) {
  case kI_ItemCount:
    return GetPlayerItemValue(mgr);
  case kI_ItemCapacity:
    return GetPlayerItemCapacity(mgr);
  case kI_ItemPercentage:
    return GetPlayerItemPercentage(mgr);
  case kI_Amount:
    return double(mAmount);
  case kI_EnvironmentVar1:
    return GetEnvironmentVarValue(mgr, component, mEnvironmentVar1);
  case kI_EnvironmentVar2:
    return GetEnvironmentVarValue(mgr, component, mEnvironmentVar2);
  case kI_ProductionFlag:
    return GetProductionFlagValue(component, mProductionFlag);
  case kI_Source7:
  case kI_Source8:
  case kI_Source9:
  case kI_Source10:
    return GetSourceValue(mgr, component, source);
  }
  return rstl::optional_object< double >();
}

bool CConditionalTest::IsPlayerItemIndeterminate(const CStateManager& mgr) const { return false; }

rstl::optional_object< double > CConditionalTest::GetPlayerItemValue(const CStateManager& mgr) const {
  return double(mgr.GetGameState().GetPlayerState().GetInventoryCountReal32(mItem));
}

rstl::optional_object< double > CConditionalTest::GetPlayerItemCapacity(const CStateManager& mgr) const {
  return double(mgr.GetGameState().GetPlayerState().GetInventoryCapacityReal32(mItem));
}

rstl::optional_object< double > CConditionalTest::GetPlayerItemPercentage(const CStateManager& mgr) const {
  const CPlayerState& player = mgr.GetGameState().GetPlayerState();
  const float count = player.GetInventoryCountReal32(mItem);
  const float capacity = player.GetInventoryCapacityReal32(mItem);
  return capacity > 0.f ? double(count / capacity * 100.f) : 0.0;
}

rstl::optional_object< double > CConditionalTest::GetEnvironmentVarValue(const CStateManager& mgr,
                                                                         const CGameObjectComponent& component,
                                                                         const CGuid& id) const {
  const rstl::optional_object< int > value = component.EntityGOC()->GetArea()->GetEnvironmentVarValue(mgr, id);
  rstl::optional_object< double > result = double(*value); // converted even when there is none
  if (!value.valid()) {
    result.clear();
  }
  return result;
}

rstl::optional_object< double > CConditionalTest::GetSourceValue(const CStateManager& mgr,
                                                                 const CGameObjectComponent& component,
                                                                 const TUniqueId& source) const {
  const CGameObjectComponent* object = mgr.GetObjectManager().GetComponentById(source);
  if (!object) {
    return rstl::optional_object< double >();
  }
  if (const CCounterGOC* counter = CCounterGOC::CastToConstPtr(object)) {
    return double(counter->GetValue());
  }
  if (const CRelayMemoryGOC* memory = CRelayMemoryGOC::CastToConstPtr(object)) {
    return double(memory->GetValue(mgr));
  }
  if (const CBooleanGOC* boolean = CBooleanGOC::CastToConstPtr(object)) {
    return boolean->GetValue() ? 1.0 : 0.0;
  }
  if (const CEnumerationGOC* enumeration = CEnumerationGOC::CastToConstPtr(object)) {
    return double(enumeration->GetValue().GetId());
  }
  if (const CUIListViewGOC* list = CUIListViewGOC::CastToConstPtr(object)) {
    return double(list->GetCurrentValue());
  }
  return rstl::optional_object< double >();
}

rstl::optional_object< double > CConditionalTest::GetProductionFlagValue(const CGameObjectComponent& component,
                                                                         EProductionFlags flag) const {
  switch (flag) {
  case kPF_Demo:
    return RProductionFlags::gIsDemoVersion ? 1.0 : 0.0;
  case kPF_EPD:
    return RProductionFlags::gIsEPDVersionForScripting ? 1.0 : 0.0;
  case kPF_Tester:
    return RProductionFlags::gIsTesterVersionForScripting ? 1.0 : 0.0;
  case kPF_ProductionFrontEnd:
    return RProductionFlags::gUseProductionFrontEnd ? 1.0 : 0.0;
  case kPF_IgnorePreviouslySeen:
    return RProductionFlags::gCinemaSkipIgnorePreviouslySeenFlag ? 1.0 : 0.0;
  case kPF_Marketing:
    return RProductionFlags::gMarketingBuild ? 1.0 : 0.0;
  }
  return rstl::optional_object< double >();
}

bool CConditionalTest::TestIsEnabled() const { return mBooleanTest != kBT_None; }
