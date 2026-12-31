#pragma once

#include "Kyoto/Materials/CBoolExpressionEvaluator.hpp"
#include "Kyoto/Materials/CFeatureSet.hpp"
#include "Kyoto/Materials/CPermutation.hpp"
#include "Kyoto/Materials/CShaderDefines.hpp"
#include "Kyoto/Materials/IFeatureInstance.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NMaterialUtil {

// A value the set inside gets, worked out from those of the set around it.
struct SCompositeFeatureInstanceArgument {
  SCompositeFeatureInstanceArgument();
  SCompositeFeatureInstanceArgument(CInputStream& in);
  SCompositeFeatureInstanceArgument(SCompositeFeatureInstanceArgument&& other);
  SCompositeFeatureInstanceArgument& operator=(SCompositeFeatureInstanceArgument&& other);

  void PutTo(COutputStream& out) const;

  rstl::string mName;
  CBoolExpressionEvaluator mValue;
};
CHECK_SIZEOF(SCompositeFeatureInstanceArgument, 0x28);

struct SCompositeFeatureInstanceInternalOption {
  SCompositeFeatureInstanceInternalOption();
  SCompositeFeatureInstanceInternalOption(CInputStream& in);
  SCompositeFeatureInstanceInternalOption(SCompositeFeatureInstanceInternalOption&& other);
  SCompositeFeatureInstanceInternalOption&
  operator=(SCompositeFeatureInstanceInternalOption&& other);

  void PutTo(COutputStream& out) const;

  rstl::string mName;
  CPermutation mPermutation; // of the set inside
  CShaderDefines mDefines;
};
CHECK_SIZEOF(SCompositeFeatureInstanceInternalOption, 0x50);

// What must hold for the options in a mask.
struct SCompositeFeatureInstanceInternalOptionRequirement {
  SCompositeFeatureInstanceInternalOptionRequirement();
  SCompositeFeatureInstanceInternalOptionRequirement(CInputStream& in);
  SCompositeFeatureInstanceInternalOptionRequirement(
      SCompositeFeatureInstanceInternalOptionRequirement&& other);
  SCompositeFeatureInstanceInternalOptionRequirement&
  operator=(SCompositeFeatureInstanceInternalOptionRequirement&& other);

  void PutTo(COutputStream& out) const;

  uint mOptionMask;
  CBoolExpressionEvaluator mCondition;
};
CHECK_SIZEOF(SCompositeFeatureInstanceInternalOptionRequirement, 0x18);

// Several features that act as one: its options are permutations of the set inside, the last one
// standing for all that have no option of their own.
class CCompositeFeatureInstance : public IFeatureInstance {
public:
  CCompositeFeatureInstance(
      const rstl::string& name, EFeatureDataOrigin origin,
      rstl::vector< rstl::rc_ptr< IFeatureInstance > >&& instances,
      rstl::vector< SCompositeFeatureInstanceArgument >&& selectArguments,
      rstl::vector< SCompositeFeatureInstanceArgument >&& bindArguments,
      rstl::vector< SCompositeFeatureInstanceInternalOption >&& options,
      rstl::vector< SCompositeFeatureInstanceInternalOptionRequirement >&& requirements);
  CCompositeFeatureInstance(CInputStream& in);

  ~CCompositeFeatureInstance() override;
  void PutTo(COutputStream& out) const override;
  EFeatureInstanceType GetType() const override;
  const rstl::string& GetOptionName(uint option) const override;
  uint SelectOption(const CMaterialInstance& material,
                    const TFeatureOptionValues& values) const override;
  uint SelectOptionIgnoreRequirements(const CMaterialInstance& material) const override;
  uint GetOptionBindFuncReserveCount() const override;
  bool AccumulateOptionBindVariablesFuncs(
      rstl::vector< SFeatureOptionBindVariablesFunc >& funcs, uint option,
      const TFeatureOptionValues& values,
      rstl::memory_array< const CShaderVariable >& variables) const override;
  void AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(
      rstl::vector< const CSimpleFeatureInstance* >& instances) const override;
  rstl::optional_object< bool >
  GetOptionAvailability(uint option, const TFeatureOptionAvailability& values) const override;

  // Among the options that have a bit in available.
  uint SelectInternalOption(const CPermutation& permutation, uint available) const;

private:
  CFeatureSet mSet;
  rstl::vector< SCompositeFeatureInstanceArgument > mSelectArguments;
  rstl::vector< SCompositeFeatureInstanceArgument > mBindArguments;
  rstl::vector< SCompositeFeatureInstanceInternalOption > mOptions;
  rstl::vector< SCompositeFeatureInstanceInternalOptionRequirement > mRequirements;
};
CHECK_SIZEOF(CCompositeFeatureInstance, 0xb8);

// One whose option another feature selects.
class CExplicitCompositeFeatureInstance : public CCompositeFeatureInstance {
public:
  CExplicitCompositeFeatureInstance(
      const rstl::string& name, EFeatureDataOrigin origin,
      rstl::vector< rstl::rc_ptr< IFeatureInstance > >&& instances,
      rstl::vector< SCompositeFeatureInstanceArgument >&& bindArguments,
      rstl::vector< SCompositeFeatureInstanceInternalOption >&& options,
      const rstl::rc_ptr< IFeatureInstance >& selector);
  CExplicitCompositeFeatureInstance(CInputStream& in);

  ~CExplicitCompositeFeatureInstance() override;
  void PutTo(COutputStream& out) const override;
  EFeatureInstanceType GetType() const override;
  uint SelectOption(const CMaterialInstance& material,
                    const TFeatureOptionValues& values) const override;
  uint SelectOptionIgnoreRequirements(const CMaterialInstance& material) const override;
  void AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(
      rstl::vector< const CSimpleFeatureInstance* >& instances) const override;
  rstl::optional_object< bool >
  GetOptionAvailability(uint option, const TFeatureOptionAvailability& values) const override;

private:
  rstl::rc_ptr< IFeatureInstance > mSelector;
};
CHECK_SIZEOF(CExplicitCompositeFeatureInstance, 0xc8);

} // namespace NMaterialUtil
