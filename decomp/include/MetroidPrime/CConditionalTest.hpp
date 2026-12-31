#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGameObjectComponent;
class CStateManager;
struct SLdrRelayConditionalTest;

// Compares two numbers of the game: the player's items, variables of the area, other objects or an amount.
class CConditionalTest {
public:
  // The names of the values are guesses.
  enum EBooleanTest { kBT_None, kBT_And, kBT_Or };
  enum EArithmeticTest { kAT_Equal, kAT_NotEqual, kAT_Greater, kAT_Less, kAT_GreaterOrEqual, kAT_LessOrEqual };
  enum EInput {
    kI_ItemCount,
    kI_ItemCapacity,
    kI_ItemPercentage,
    kI_Amount,
    kI_EnvironmentVar1,
    kI_EnvironmentVar2,
    kI_ProductionFlag,
    kI_Source7,
    kI_Source8,
    kI_Source9,
    kI_Source10,
  };
  enum EProductionFlags {
    kPF_Demo,
    kPF_EPD,
    kPF_Tester,
    kPF_ProductionFrontEnd,
    kPF_IgnorePreviouslySeen,
    kPF_Marketing
  };

  CConditionalTest(const CGameObjectComponent& component, EBooleanTest booleanTest, const CDataEnumValue& item,
                   EArithmeticTest arithmeticTest, EInput input1, EInput input2, int amount,
                   const CGuid& environmentVar1, const CGuid& environmentVar2, EProductionFlags flag);

  static CConditionalTest BuildConditionalTest(const SLdrRelayConditionalTest& data,
                                               const CGameObjectComponent& component);

  bool TestIsEnabled() const;
  bool PassesCondition(const CStateManager& mgr, const CGameObjectComponent& component) const;
  rstl::optional_object< double > GetInputValue(const CStateManager& mgr, const CGameObjectComponent& component,
                                                EInput input, TUniqueId source) const;
  bool IsPlayerItemIndeterminate(const CStateManager& mgr) const;
  rstl::optional_object< double > GetPlayerItemValue(const CStateManager& mgr) const;
  rstl::optional_object< double > GetPlayerItemCapacity(const CStateManager& mgr) const;
  rstl::optional_object< double > GetPlayerItemPercentage(const CStateManager& mgr) const;
  rstl::optional_object< double > GetEnvironmentVarValue(const CStateManager& mgr,
                                                         const CGameObjectComponent& component, const CGuid& id) const;
  rstl::optional_object< double > GetSourceValue(const CStateManager& mgr, const CGameObjectComponent& component,
                                                 const TUniqueId& source) const;
  rstl::optional_object< double > GetProductionFlagValue(const CGameObjectComponent& component,
                                                         EProductionFlags flag) const;

  inline EBooleanTest GetBooleanTest() const { return mBooleanTest; } // the name is a guess
  // Which components the inputs 7 to 10 stand for. The game inlines it; the name is a guess.
  inline void SetSources(const TUniqueId* sources) {
    if (uint(mInput1 - kI_Source7) < 4) {
      mSource1 = sources[mInput1 - kI_Source7];
    }
    if (uint(mInput2 - kI_Source7) < 4) {
      mSource2 = sources[mInput2 - kI_Source7];
    }
  }

private:
  EBooleanTest mBooleanTest;
  CDataEnumValue mItem;
  EArithmeticTest mArithmeticTest;
  EInput mInput1;
  EInput mInput2;
  int mAmount;
  CGuid mEnvironmentVar1;
  CGuid mEnvironmentVar2;
  EProductionFlags mProductionFlag;
  TUniqueId mSource1;
  TUniqueId mSource2;
};
CHECK_SIZEOF(CConditionalTest, 0x44);
