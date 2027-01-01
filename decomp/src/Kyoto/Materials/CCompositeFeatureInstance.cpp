#include "Kyoto/Materials/CCompositeFeatureInstance.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

using namespace NBoolExpressionEvaluator;

namespace NMaterialUtil {

SCompositeFeatureInstanceArgument::SCompositeFeatureInstanceArgument() {}

SCompositeFeatureInstanceArgument::SCompositeFeatureInstanceArgument(CInputStream& in)
: mName(in), mValue(in) {}

SCompositeFeatureInstanceArgument::SCompositeFeatureInstanceArgument(
    SCompositeFeatureInstanceArgument&& other) = default;

SCompositeFeatureInstanceArgument&
SCompositeFeatureInstanceArgument::operator=(SCompositeFeatureInstanceArgument&& other) = default;

void SCompositeFeatureInstanceArgument::PutTo(COutputStream& out) const {
  mName.PutTo(out);
  mValue.PutTo(out);
}

SCompositeFeatureInstanceInternalOption::SCompositeFeatureInstanceInternalOption() {}

SCompositeFeatureInstanceInternalOption::SCompositeFeatureInstanceInternalOption(CInputStream& in)
: mName(in), mPermutation(in), mDefines(in) {}

SCompositeFeatureInstanceInternalOption::SCompositeFeatureInstanceInternalOption(
    SCompositeFeatureInstanceInternalOption&& other) = default;

SCompositeFeatureInstanceInternalOption& SCompositeFeatureInstanceInternalOption::operator=(
    SCompositeFeatureInstanceInternalOption&& other) = default;

void SCompositeFeatureInstanceInternalOption::PutTo(COutputStream& out) const {
  mName.PutTo(out);
  mPermutation.PutTo(out);
  mDefines.PutTo(out);
}

SCompositeFeatureInstanceInternalOptionRequirement::
    SCompositeFeatureInstanceInternalOptionRequirement()
: mOptionMask(0) {}

SCompositeFeatureInstanceInternalOptionRequirement::
    SCompositeFeatureInstanceInternalOptionRequirement(CInputStream& in)
: mOptionMask(in.ReadUint32()), mCondition(in) {}

SCompositeFeatureInstanceInternalOptionRequirement::
    SCompositeFeatureInstanceInternalOptionRequirement(
        SCompositeFeatureInstanceInternalOptionRequirement&& other) = default;

SCompositeFeatureInstanceInternalOptionRequirement&
SCompositeFeatureInstanceInternalOptionRequirement::operator=(
    SCompositeFeatureInstanceInternalOptionRequirement&& other) = default;

void SCompositeFeatureInstanceInternalOptionRequirement::PutTo(COutputStream& out) const {
  out.WriteUint32(mOptionMask);
  mCondition.PutTo(out);
}

// Gives the set inside its first values.
static void
AppendArgumentValues(TFeatureOptionValues& inner, const TFeatureOptionValues& values,
                     const rstl::vector< SCompositeFeatureInstanceArgument >& arguments) {
  for (const SCompositeFeatureInstanceArgument& argument : arguments) {
    if (argument.mValue.IsValid()) {
      inner.push_back(
          argument.mValue.Evaluate(CRefBitSetIdentifierValues< TFeatureOptionValues >(values)));
    } else {
      inner.push_back(false);
    }
  }
}

CCompositeFeatureInstance::CCompositeFeatureInstance(
    const rstl::string& name, EFeatureDataOrigin origin,
    rstl::vector< rstl::rc_ptr< IFeatureInstance > >&& instances,
    rstl::vector< SCompositeFeatureInstanceArgument >&& selectArguments,
    rstl::vector< SCompositeFeatureInstanceArgument >&& bindArguments,
    rstl::vector< SCompositeFeatureInstanceInternalOption >&& options,
    rstl::vector< SCompositeFeatureInstanceInternalOptionRequirement >&& requirements)
: IFeatureInstance(name, origin, uint(options.size()))
, mSet(rstl::move(instances), CBoolExpressionEvaluator())
, mSelectArguments(rstl::move(selectArguments))
, mBindArguments(rstl::move(bindArguments))
, mOptions(rstl::move(options))
, mRequirements(rstl::move(requirements)) {}

CCompositeFeatureInstance::CCompositeFeatureInstance(CInputStream& in)
: IFeatureInstance(in)
, mSet(in)
, mSelectArguments(in)
, mBindArguments(in)
, mOptions(in)
, mRequirements(in) {}

CCompositeFeatureInstance::~CCompositeFeatureInstance() {}

void CCompositeFeatureInstance::PutTo(COutputStream& out) const {
  IFeatureInstance::PutTo(out);
  mSet.PutTo(out);
  mSelectArguments.PutTo(out);
  mBindArguments.PutTo(out);
  mOptions.PutTo(out);
  mRequirements.PutTo(out);
}

EFeatureInstanceType CCompositeFeatureInstance::GetType() const { return kFIT_Composite; }

const rstl::string& CCompositeFeatureInstance::GetOptionName(uint option) const {
  return mOptions[option].mName;
}

static inline uint get_option_mask(uint count) { return count > 31 ? ~0u : ~(~0u << count); }

uint CCompositeFeatureInstance::SelectOption(const CMaterialInstance& material,
                                             const TFeatureOptionValues& values) const {
  if (GetOptionCount() == 1) {
    return 0;
  }
  uint available = get_option_mask(GetOptionCount());
  for (const SCompositeFeatureInstanceInternalOptionRequirement& requirement : mRequirements) {
    if (requirement.mCondition.IsValid() &&
        !requirement.mCondition.Evaluate(
            CRefBitSetIdentifierValues< TFeatureOptionValues >(values))) {
      available &= ~requirement.mOptionMask;
    }
  }
  if (CMath::CountBits(available) == 1) {
    return CMath::LogBase2(available);
  }
  TFeatureOptionValues inner;
  inner.reserve(mSet.GetTotalOptionCount());
  AppendArgumentValues(inner, values, mSelectArguments);
  const rstl::optional_object< CPermutation > permutation = mSet.SelectPermutation(inner, material);
  return permutation.valid() ? SelectInternalOption(*permutation, available) : kNoOption;
}

uint CCompositeFeatureInstance::SelectInternalOption(const CPermutation& permutation,
                                                     uint available) const {
  const uint last = GetOptionCount() - 1;
  for (uint i = 0; i < last; ++i) {
    if ((available >> i & 1) != 0 && mOptions[i].mPermutation == permutation) {
      return i;
    }
  }
  return last;
}

uint CCompositeFeatureInstance::SelectOptionIgnoreRequirements(
    const CMaterialInstance& material) const {
  if (GetOptionCount() == 1) {
    return 0;
  }
  const rstl::optional_object< CPermutation > permutation =
      mSet.SelectPermutationIgnoreRequirements(material);
  return permutation.valid() ? SelectInternalOption(*permutation, ~0u)
                     : kNoOption;
}

uint CCompositeFeatureInstance::GetOptionBindFuncReserveCount() const {
  return mSet.GetOptionBindFuncReserveCount();
}

bool CCompositeFeatureInstance::AccumulateOptionBindVariablesFuncs(
    rstl::vector< SFeatureOptionBindVariablesFunc >& funcs, uint option,
    const TFeatureOptionValues& values,
    rstl::memory_array< const CShaderVariable >& variables) const {
  TFeatureOptionValues inner;
  inner.reserve(mSet.GetTotalOptionCount());
  AppendArgumentValues(inner, values, mBindArguments);
  return mSet.AccumulateOptionBindVariablesFuncs(funcs, inner, mOptions[option].mPermutation,
                                                 variables);
}

void CCompositeFeatureInstance::AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(
    rstl::vector< const CSimpleFeatureInstance* >& instances) const {
  for (const rstl::rc_ptr< IFeatureInstance >& instance : mSet.GetFeatureInstancePtrs()) {
    instance->AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(instances);
  }
}

rstl::optional_object< bool >
CCompositeFeatureInstance::GetOptionAvailability(uint option,
                                                 const TFeatureOptionAvailability& values) const {
  TFeatureOptionAvailability inner;
  inner.reserve(mSet.GetTotalOptionCount());
  for (const SCompositeFeatureInstanceArgument& argument : mSelectArguments) {
    inner.push_back(argument.mValue.IsValid()
                        ? argument.mValue.EvaluateOptional(
                              CRefBitSetOptionalIdentifierValues< TFeatureOptionAvailability >(
                                  values))
                        : rstl::optional_object< bool >(false));
  }
  rstl::optional_object< bool > result(true);
  for (const CSelectedFeatureOption& selected :
       mSet.GetSelectedOptions(mOptions[option].mPermutation)) {
    const IFeatureInstance* instance = selected.GetFeatureInstancePtr();
    result = tristate_logical_and(
        result, instance->GetOptionAvailability(selected.GetOptionIndex(), inner));
    const uint count = instance->GetOptionCount();
    for (uint i = 0; i != count; ++i) {
      inner.push_back(instance->GetOptionAvailability(i, inner));
    }
  }
  return result;
}

} // namespace NMaterialUtil
