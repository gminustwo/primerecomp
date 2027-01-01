#include "Kyoto/Materials/CSimpleFeatureInstance.hpp"

#include "Kyoto/Materials/CFeatureDefinitionCache.hpp"
#include "Kyoto/Materials/NGraphicsMaterial.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

using namespace NBoolExpressionEvaluator;

namespace NMaterialUtil {

SSimpleFeatureInstanceShaderBinding::SSimpleFeatureInstanceShaderBinding() {}

SSimpleFeatureInstanceShaderBinding::SSimpleFeatureInstanceShaderBinding(CInputStream& in)
: x0_(in), x18_(in) {}

SSimpleFeatureInstanceShaderBinding::SSimpleFeatureInstanceShaderBinding(
    SSimpleFeatureInstanceShaderBinding&& other) = default;

SSimpleFeatureInstanceShaderBinding& SSimpleFeatureInstanceShaderBinding::operator=(
    SSimpleFeatureInstanceShaderBinding&& other) = default;

void SSimpleFeatureInstanceShaderBinding::PutTo(COutputStream& out) const {
  x0_.PutTo(out);
  x18_.PutTo(out);
}

SSimpleFeatureInstanceInternalOption::SSimpleFeatureInstanceInternalOption()
: mDefinitionOption(IFeatureInstance::kNoOption) {}

SSimpleFeatureInstanceInternalOption::SSimpleFeatureInstanceInternalOption(CInputStream& in)
: mDefinitionOption(in.ReadUint32()), mDefines(in), mBindings(in) {}

SSimpleFeatureInstanceInternalOption::SSimpleFeatureInstanceInternalOption(
    SSimpleFeatureInstanceInternalOption&& other) = default;

SSimpleFeatureInstanceInternalOption& SSimpleFeatureInstanceInternalOption::operator=(
    SSimpleFeatureInstanceInternalOption&& other) = default;

void SSimpleFeatureInstanceInternalOption::PutTo(COutputStream& out) const {
  out.WriteUint32(mDefinitionOption);
  mDefines.PutTo(out);
  mBindings.PutTo(out);
}

SSimpleFeatureInstanceInternalOptionRequirement::SSimpleFeatureInstanceInternalOptionRequirement()
: mOptionMask(0) {}

SSimpleFeatureInstanceInternalOptionRequirement::SSimpleFeatureInstanceInternalOptionRequirement(
    CInputStream& in)
: mOptionMask(in.ReadUint32()), mCondition(in) {}

SSimpleFeatureInstanceInternalOptionRequirement::SSimpleFeatureInstanceInternalOptionRequirement(
    SSimpleFeatureInstanceInternalOptionRequirement&& other) = default;

SSimpleFeatureInstanceInternalOptionRequirement&
SSimpleFeatureInstanceInternalOptionRequirement::operator=(
    SSimpleFeatureInstanceInternalOptionRequirement&& other) = default;

void SSimpleFeatureInstanceInternalOptionRequirement::PutTo(COutputStream& out) const {
  out.WriteUint32(mOptionMask);
  mCondition.PutTo(out);
}

CSimpleFeatureInstance::CSimpleFeatureInstance(
    const rstl::string& name, EFeatureDataOrigin origin,
    const rstl::rc_ptr< IFeatureDefinition >& definition, TFeatureDataIds&& dataIds,
    rstl::vector< CBoolExpressionEvaluator >&& bindingFlagConditions,
    rstl::vector< SSimpleFeatureInstanceInternalOption >&& options,
    rstl::vector< SSimpleFeatureInstanceInternalOptionRequirement >&& requirements)
: IFeatureInstance(name, origin, uint(options.size()))
, mDefinition(definition)
, mDataIds(dataIds)
, mBindingFlagConditions(rstl::move(bindingFlagConditions))
, mOptions(rstl::move(options))
, mDefinitionOptionMask(0)
, mRequirements(rstl::move(requirements))
, mDefinitionOptionCount(uint(mDefinition->GetOptionNames().size())) {
  dataIds.clear();
  mOptionByDefinitionOption.resize(int(mDefinition->GetOptionNames().size()), kNoOption);
  const uint count = uint(mOptions.size());
  for (uint i = 0; i != count; ++i) {
    mOptionByDefinitionOption.data()[mOptions[i].mDefinitionOption] = i;
    mDefinitionOptionMask |= 1 << mOptions[i].mDefinitionOption;
  }
}

CSimpleFeatureInstance::CSimpleFeatureInstance(CInputStream& in)
: IFeatureInstance(in)
, mDefinition(CFeatureDefinitionCache::GetInstance().GetFeatureDefinitionPtr(in.ReadUint32()))
, mDataIds(in)
, mBindingFlagConditions(in)
, mOptions(in)
, mDefinitionOptionMask(in.ReadUint32())
, mOptionByDefinitionOption(in)
, mRequirements(in)
, mDefinitionOptionCount(uint(mDefinition->GetOptionNames().size())) {}

CSimpleFeatureInstance::~CSimpleFeatureInstance() {}

void CSimpleFeatureInstance::PutTo(COutputStream& out) const {
  IFeatureInstance::PutTo(out);
  out.WriteUint32(mDefinition->GetFeatureType().GetValue());
  mDataIds.PutTo(out);
  mBindingFlagConditions.PutTo(out);
  mOptions.PutTo(out);
  out.WriteUint32(mDefinitionOptionMask);
  mOptionByDefinitionOption.PutTo(out);
  mRequirements.PutTo(out);
}

EFeatureInstanceType CSimpleFeatureInstance::GetType() const { return kFIT_Simple; }

const IFeatureDefinition* CSimpleFeatureInstance::GetDefinitionPtr() const {
  return mDefinition.get();
}

const rstl::string& CSimpleFeatureInstance::GetOptionName(uint option) const {
  const uint definitionOption = mOptions[option].mDefinitionOption;
  return mDefinition->GetOptionNames().begin()[definitionOption];
}

uint CSimpleFeatureInstance::SelectOption(const CMaterialInstance& material,
                                          const TFeatureOptionValues& values) const {
  if (GetOptionCount() == 1) {
    return 0;
  }
  uint available = mDefinitionOptionMask;
  for (const SSimpleFeatureInstanceInternalOptionRequirement& requirement : mRequirements) {
    if ((requirement.mOptionMask & available) != 0 && requirement.mCondition.IsValid() &&
        !requirement.mCondition.Evaluate(
            CRefBitSetIdentifierValues< TFeatureOptionValues >(values))) {
      available &= ~requirement.mOptionMask;
    }
  }
  if (CMath::CountBits(available) == 1) {
    return mOptionByDefinitionOption.data()[CMath::LogBase2(available)];
  }
  return SelectInternalOption(material, available);
}

uint CSimpleFeatureInstance::SelectInternalOption(const CMaterialInstance& material,
                                                  uint available) const {
  const uint option = mDefinition->SelectOption(material, mDataIds, available);
  return option < mDefinitionOptionCount ? mOptionByDefinitionOption.data()[option] : kNoOption;
}

uint CSimpleFeatureInstance::SelectOptionIgnoreRequirements(
    const CMaterialInstance& material) const {
  if (GetOptionCount() == 1) {
    return 0;
  }
  return SelectInternalOption(material, mDefinitionOptionMask);
}

uint CSimpleFeatureInstance::GetOptionBindFuncReserveCount() const { return 1; }

bool CSimpleFeatureInstance::AccumulateOptionBindVariablesFuncs(
    rstl::vector< SFeatureOptionBindVariablesFunc >& funcs, uint option,
    const TFeatureOptionValues& values,
    rstl::memory_array< const CShaderVariable >& variables) const {
  if (ulong(variables.size()) < mDefinition->GetSemanticIdNames().size()) {
    return false;
  }
  uint bindingFlags = 0;
  const uint count = uint(mBindingFlagConditions.size());
  for (uint i = 0; i != count; ++i) {
    const CBoolExpressionEvaluator& condition = mBindingFlagConditions[i];
    if (condition.IsValid()) {
      const bool value =
          condition.Evaluate(CRefBitSetIdentifierValues< TFeatureOptionValues >(values));
      bindingFlags |= value ? 1 << i : 0;
    }
  }
  const SSimpleFeatureInstanceInternalOption& internal = mOptions[option];
  if (TBindVariablesFunc func =
          mDefinition->BuildOptionBindVariablesFunc(internal.mDefinitionOption, bindingFlags)) {
    SFeatureOptionBindVariablesFunc bind;
    bind.mFunc = func;
    bind.mDefinition = mDefinition.get();
    bind.mOption = internal.mDefinitionOption;
    bind.mDataIds = &mDataIds;
    bind.mVariables = rstl::memory_array< const CShaderVariable >(
        variables.begin(), long(mDefinition->GetSemanticIdNames().size()));
    bind.mBindingFlags = bindingFlags;
    funcs.push_back(bind);
  }
  const CShaderVariable* rest = variables.begin() + mDefinition->GetSemanticIdNames().size();
  variables = rstl::memory_array< const CShaderVariable >(
      rest, variables.size() - long(mDefinition->GetSemanticIdNames().size()));
  return true;
}

void CSimpleFeatureInstance::AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(
    rstl::vector< const CSimpleFeatureInstance* >& instances) const {
  const ulong count = ulong(instances.size() + 1l);
  if (count > ulong(instances.capacity())) {
    ulong capacity = ulong(long(instances.capacity() == 0 ? 1 : instances.capacity() * 2));
    while (capacity < count) {
      capacity *= 2;
    }
    instances.reserve(capacity);
  }
  instances.push_back(this);
}

rstl::optional_object< bool >
CSimpleFeatureInstance::GetOptionAvailability(uint option,
                                              const TFeatureOptionAvailability& values) const {
  for (const SSimpleFeatureInstanceInternalOptionRequirement& requirement : mRequirements) {
    if ((requirement.mOptionMask & 1 << mOptions[option].mDefinitionOption) != 0) {
      return requirement.mCondition.EvaluateOptional(
          CRefBitSetOptionalIdentifierValues< TFeatureOptionAvailability >(values));
    }
  }
  return rstl::optional_object< bool >();
}

} // namespace NMaterialUtil

template class NBoolExpressionEvaluator::CRefBitSetOptionalIdentifierValues<
    NMaterialUtil::TFeatureOptionAvailability >;
