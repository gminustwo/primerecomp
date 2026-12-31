#pragma once

#include "Kyoto/Materials/CBoolExpressionEvaluator.hpp"
#include "Kyoto/Materials/CShaderDefines.hpp"
#include "Kyoto/Materials/IFeatureInstance.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NMaterialUtil {

struct SSimpleFeatureInstanceShaderBinding {
  SSimpleFeatureInstanceShaderBinding();
  SSimpleFeatureInstanceShaderBinding(CInputStream& in);
  SSimpleFeatureInstanceShaderBinding(SSimpleFeatureInstanceShaderBinding&& other);
  SSimpleFeatureInstanceShaderBinding& operator=(SSimpleFeatureInstanceShaderBinding&& other);

  void PutTo(COutputStream& out) const;

  rstl::string x0_;
  rstl::string x18_;
};
CHECK_SIZEOF(SSimpleFeatureInstanceShaderBinding, 0x30);

// One of the definition's options this instance has, and what the shader needs for it.
struct SSimpleFeatureInstanceInternalOption {
  SSimpleFeatureInstanceInternalOption();
  SSimpleFeatureInstanceInternalOption(CInputStream& in);
  SSimpleFeatureInstanceInternalOption(SSimpleFeatureInstanceInternalOption&& other);
  SSimpleFeatureInstanceInternalOption& operator=(SSimpleFeatureInstanceInternalOption&& other);

  void PutTo(COutputStream& out) const;

  uint mDefinitionOption;
  CShaderDefines mDefines;
  rstl::vector< SSimpleFeatureInstanceShaderBinding > mBindings;
};
CHECK_SIZEOF(SSimpleFeatureInstanceInternalOption, 0x40);

// What must hold for the definition's options in a mask.
struct SSimpleFeatureInstanceInternalOptionRequirement {
  SSimpleFeatureInstanceInternalOptionRequirement();
  SSimpleFeatureInstanceInternalOptionRequirement(CInputStream& in);
  SSimpleFeatureInstanceInternalOptionRequirement(
      SSimpleFeatureInstanceInternalOptionRequirement&& other);
  SSimpleFeatureInstanceInternalOptionRequirement&
  operator=(SSimpleFeatureInstanceInternalOptionRequirement&& other);

  void PutTo(COutputStream& out) const;

  uint mOptionMask;
  CBoolExpressionEvaluator mCondition;
};
CHECK_SIZEOF(SSimpleFeatureInstanceInternalOptionRequirement, 0x18);

// A feature with some of the options its definition has.
class CSimpleFeatureInstance final : public IFeatureInstance {
public:
  CSimpleFeatureInstance(
      const rstl::string& name, EFeatureDataOrigin origin,
      const rstl::rc_ptr< IFeatureDefinition >& definition, TFeatureDataIds&& dataIds,
      rstl::vector< CBoolExpressionEvaluator >&& bindingFlagConditions,
      rstl::vector< SSimpleFeatureInstanceInternalOption >&& options,
      rstl::vector< SSimpleFeatureInstanceInternalOptionRequirement >&& requirements);
  CSimpleFeatureInstance(CInputStream& in);

  ~CSimpleFeatureInstance() override;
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

  const IFeatureDefinition* GetDefinitionPtr() const;
  // Among those of the definition's options that have a bit in available.
  uint SelectInternalOption(const CMaterialInstance& material, uint available) const;

private:
  rstl::rc_ptr< IFeatureDefinition > mDefinition;
  TFeatureDataIds mDataIds;
  rstl::vector< CBoolExpressionEvaluator > mBindingFlagConditions;
  rstl::vector< SSimpleFeatureInstanceInternalOption > mOptions;
  uint mDefinitionOptionMask;
  rstl::reserved_vector< uint, 32 > mOptionByDefinitionOption;
  rstl::vector< SSimpleFeatureInstanceInternalOptionRequirement > mRequirements;
  uint mDefinitionOptionCount;
};
CHECK_SIZEOF(CSimpleFeatureInstance, 0x148);

} // namespace NMaterialUtil
