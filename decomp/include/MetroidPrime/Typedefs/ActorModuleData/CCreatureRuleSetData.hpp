#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CStringCRC32.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureRuleSetData.hpp"
#include "MetroidPrime/Typedefs/ActorModuleData/IActorModuleData.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"

// The codes by which an actor's rules know its attacks and conditions.
class CCreatureRuleSetData : public IActorModuleData {
public:
  CCreatureRuleSetData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureRuleSetData() override;

  TYPEDEF_CLASS(CreatureRuleSetData);

  uint GetSelfAttackType4CC(const CDataEnumValue& type) const;
  uint GetOtherAttackType4CC(const CDataEnumValue& type) const;
  const rstl::string& GetSelfAttackTypeName(const CDataEnumValue& type) const;
  const rstl::string& GetOtherAttackTypeName(const CDataEnumValue& type) const;

  // The game inlines these; the names are guesses.
  inline const SLdrCreatureRuleSetData& GetScriptData() const { return GetData(); }
  inline const CStringCRC32& GetRuleConditionName(int i) const { return mRuleConditions[i].mName; }
  inline uint GetRuleCondition4CC(int i, bool self) const {
    return self ? mRuleConditions[i].mSelf4CC : mRuleConditions[i].mOther4CC;
  }

  struct SAttackTypeData {
    uint m4CC;
    rstl::string mName;
  };

private:
  const SLdrCreatureRuleSetData& GetData() const { return static_cast< const SLdrCreatureRuleSetData& >(*mProperties); }

  struct SRuleCondition { // the names are guesses
    CStringCRC32 mName;
    uint mSelf4CC;
    uint mOther4CC;
  };

  rstl::vector< SRuleCondition > mRuleConditions;
  rstl::key_value_vector< CDataEnumValue, SAttackTypeData > mSelfAttackTypes;
  rstl::key_value_vector< CDataEnumValue, SAttackTypeData > mOtherAttackTypes;
};
CHECK_SIZEOF(CCreatureRuleSetData, 0x78);
