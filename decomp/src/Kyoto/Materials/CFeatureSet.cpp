#include "Kyoto/Materials/CFeatureSet.hpp"

#include "Kyoto/Materials/CSimpleFeatureInstance.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

using namespace NBoolExpressionEvaluator;

namespace NMaterialUtil {

CPermutationExportFilter::CPermutationExportFilter(CBoolExpressionEvaluator&& condition)
: mCondition(rstl::move(condition)) {}

CPermutationExportFilter::CPermutationExportFilter(CInputStream& in) : mCondition(in) {}

CPermutationExportFilter::~CPermutationExportFilter() {}

void CPermutationExportFilter::PutTo(COutputStream& out) const { mCondition.PutTo(out); }

bool CPermutationExportFilter::IsValidFilterExpression() const { return mCondition.IsValid(); }

const CBoolExpressionEvaluator& CPermutationExportFilter::GetCondition() const {
  return mCondition;
}

bool CPermutationExportFilter::IsValidPermutation(const CFeatureSet& set,
                                                  const CPermutation& permutation) const {
  TFeatureOptionValues values;
  accumulate_feature_set_option_values(values, set, permutation);
  if (!mCondition.IsValid()) {
    return true;
  }
  return mCondition.Evaluate(CRefBitSetIdentifierValues< TFeatureOptionValues >(values));
}

typedef rstl::vector< rstl::rc_ptr< IFeatureInstance > > TFeatureInstances;

static inline ulong calculate_unfiltered_permutation_count(const TFeatureInstances& instances) {
  ulong result = 1;
  for (const rstl::rc_ptr< IFeatureInstance >& instance : instances) {
    result *= instance->GetOptionCount();
  }
  return result;
}

static inline uint calculate_option_bind_func_reserve_count(const TFeatureInstances& instances) {
  uint result = 0;
  for (const rstl::rc_ptr< IFeatureInstance >& instance : instances) {
    result += instance->GetOptionBindFuncReserveCount();
  }
  return result;
}

inline void CFeatureSet::FindDynamicRuntimeInstances() {
  for (const rstl::rc_ptr< IFeatureInstance >& instance : mInstances) {
    if (instance->GetOrigin() == kFDO_DynamicRuntime) {
      instance->AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(mDynamicRuntimeInstances);
    }
  }
}

CFeatureSet::CFeatureSet(rstl::vector< rstl::rc_ptr< IFeatureInstance > >&& instances,
                         CBoolExpressionEvaluator&& filter)
: mInstances(rstl::move(instances))
, mUnfilteredPermutationCount(calculate_unfiltered_permutation_count(mInstances))
, mTotalOptionCount(calculate_total_option_count(mInstances))
, mTotalOptionIndexBitCount(ushort(calculate_total_option_index_bit_count(mInstances)))
, mOptionBindFuncReserveCount(calculate_option_bind_func_reserve_count(mInstances))
, mFilter(rstl::move(filter)) {
  FindDynamicRuntimeInstances();
}

CFeatureSet::CFeatureSet(CInputStream& in)
: mInstances(in)
, mUnfilteredPermutationCount(calculate_unfiltered_permutation_count(mInstances))
, mTotalOptionCount(calculate_total_option_count(mInstances))
, mTotalOptionIndexBitCount(ushort(calculate_total_option_index_bit_count(mInstances)))
, mOptionBindFuncReserveCount(calculate_option_bind_func_reserve_count(mInstances))
, mFilter(in) {
  FindDynamicRuntimeInstances();
}

CFeatureSet::~CFeatureSet() {}

void CFeatureSet::PutTo(COutputStream& out) const {
  mInstances.PutTo(out);
  mFilter.PutTo(out);
}

const rstl::vector< rstl::rc_ptr< IFeatureInstance > >& CFeatureSet::GetFeatureInstancePtrs() const {
  return mInstances;
}

const CPermutationExportFilter& CFeatureSet::GetPermutationFilter() const { return mFilter; }

const rstl::vector< const CSimpleFeatureInstance* >&
CFeatureSet::GetDynamicRuntimeFeatureInstancePtrs() const {
  return mDynamicRuntimeInstances;
}

uint CFeatureSet::GetTotalOptionCount() const { return mTotalOptionCount; }

ushort CFeatureSet::GetTotalOptionIndexBitCount() const { return mTotalOptionIndexBitCount; }

uint CFeatureSet::GetOptionBindFuncReserveCount() const { return mOptionBindFuncReserveCount; }

ulong CFeatureSet::GetUnfilteredPermutationCount() const { return mUnfilteredPermutationCount; }

rstl::optional_object< CPermutation >
CFeatureSet::SelectPermutation(const CMaterialInstance& material) const {
  TFeatureOptionValues values;
  return SelectPermutation(values, material);
}

rstl::optional_object< CPermutation >
CFeatureSet::SelectPermutation(TFeatureOptionValues& values,
                               const CMaterialInstance& material) const {
  CPermutationBuilder builder;
  for (const rstl::rc_ptr< IFeatureInstance >& instance : mInstances) {
    const uint option = instance->SelectOption(material, values);
    if (option == IFeatureInstance::kNoOption) {
      return rstl::optional_object< CPermutation >();
    }
    append_feature_set_option_value(values, instance->GetOptionCount(), option);
    builder.AppendValue(option, instance->GetOptionIndexBitCount());
  }
  return builder.GetResult();
}

rstl::optional_object< CPermutation >
CFeatureSet::SelectPermutationIgnoreRequirements(const CMaterialInstance& material) const {
  CPermutationBuilder builder;
  for (const rstl::rc_ptr< IFeatureInstance >& instance : mInstances) {
    const uint option = instance->SelectOptionIgnoreRequirements(material);
    if (option == IFeatureInstance::kNoOption) {
      return rstl::optional_object< CPermutation >();
    }
    builder.AppendValue(option, instance->GetOptionIndexBitCount());
  }
  return builder.GetResult();
}

rstl::optional_object< CDynamicRuntimeId >
CFeatureSet::SelectDynamicRuntimeId(const CMaterialInstance& material,
                                    uint implicitStaticFeatureMask) const {
  CDynamicRuntimeIdBuilder builder;
  const uint count = uint(mDynamicRuntimeInstances.size());
  for (uint i = 0; i != count; ++i) {
    if ((implicitStaticFeatureMask >> (i % 32) & 1) != 0) {
      continue;
    }
    const CSimpleFeatureInstance* instance = mDynamicRuntimeInstances[i];
    const uint option = instance->SelectOptionIgnoreRequirements(material);
    if (option == IFeatureInstance::kNoOption) {
      return rstl::optional_object< CDynamicRuntimeId >();
    }
    builder.AppendValue(option, instance->GetOptionIndexBitCount());
  }
  return builder.GetResult();
}

bool CFeatureSet::AccumulateOptionBindVariablesFuncs(
    rstl::vector< SFeatureOptionBindVariablesFunc >& funcs, const CPermutation& permutation,
    const rstl::vector< CShaderVariable >& variables) const {
  TFeatureOptionValues values;
  rstl::memory_array< const CShaderVariable > left(variables.data(), variables.size());
  return AccumulateOptionBindVariablesFuncs(funcs, values, permutation, left);
}

bool CFeatureSet::AccumulateOptionBindVariablesFuncs(
    rstl::vector< SFeatureOptionBindVariablesFunc >& funcs, TFeatureOptionValues& values,
    const CPermutation& permutation,
    rstl::memory_array< const CShaderVariable >& variables) const {
  accumulate_feature_set_option_values(values, *this, permutation);
  funcs.reserve(uint(funcs.size()) + mOptionBindFuncReserveCount);
  bool result = true;
  for (const CSelectedFeatureOption& selected : GetSelectedOptions(permutation)) {
    result &= selected.GetFeatureInstancePtr()->AccumulateOptionBindVariablesFuncs(
        funcs, selected.GetOptionIndex(), values, variables);
  }
  return result;
}

CPermutationFeatureOptionRange
CFeatureSet::GetSelectedOptions(const CPermutation& permutation) const {
  return CPermutationFeatureOptionRange(*this, permutation);
}

CDynamicRuntimeIdFeatureOptionRange
CFeatureSet::GetSelectedDynamicRuntimeOptions(const CDynamicRuntimeId& id,
                                              uint implicitStaticFeatureMask) const {
  return CDynamicRuntimeIdFeatureOptionRange(*this, id, implicitStaticFeatureMask);
}

CPermutationRange CFeatureSet::GetAllPermutations() const {
  CPermutation first;
  while (!IsValidPermutation(first)) {
    if (!IncrementPermutation(first)) {
      return CPermutationRange();
    }
  }
  return CPermutationRange(*this, first);
}

bool CFeatureSet::IsValidPermutation(const CPermutation& permutation) const {
  if (!mFilter.IsValidFilterExpression()) {
    return true;
  }
  return mFilter.IsValidPermutation(*this, permutation);
}

CPermutation CFeatureSet::BuildPermutation(const TFeatureOptionValues& values) const {
  CPermutationBuilder builder;
  uint base = 0;
  for (const rstl::rc_ptr< IFeatureInstance >& instance : mInstances) {
    const uint count = instance->GetOptionCount();
    for (uint i = 0; i != count; ++i) {
      if (values[base + i]) {
        builder.AppendValue(i, instance->GetOptionIndexBitCount());
        break;
      }
    }
    base += count;
  }
  return builder.GetResult();
}

bool CFeatureSet::IncrementPermutation(CPermutation& permutation) const {
  CPermutationBuilder builder;
  bool incremented = false;
  for (const CSelectedFeatureOption& selected : GetSelectedOptions(permutation)) {
    const IFeatureInstance* instance = selected.GetFeatureInstancePtr();
    uint option = selected.GetOptionIndex();
    if (!incremented) {
      ++option;
      incremented = option < instance->GetOptionCount();
      if (!incremented) {
        option = 0;
      }
    }
    builder.AppendValue(option, instance->GetOptionIndexBitCount());
  }
  if (incremented) {
    permutation = builder.GetResult();
  }
  return incremented;
}

bool CFeatureSet::IncrementPermutation(CPermutation& permutation,
                                       const TFeatureOptionValues& fixed) const {
  if (fixed.size() != mTotalOptionCount) {
    return false;
  }
  CPermutationBuilder builder;
  bool incremented = false;
  uint base = 0;
  for (const CSelectedFeatureOption& selected : GetSelectedOptions(permutation)) {
    const IFeatureInstance* instance = selected.GetFeatureInstancePtr();
    uint option = selected.GetOptionIndex();
    const uint count = instance->GetOptionCount();
    bool isFixed = false;
    for (uint i = 0; i != count; ++i) {
      if (fixed[base + i]) {
        isFixed = true;
        break;
      }
    }
    if (!isFixed && !incremented) {
      ++option;
      incremented = option < count;
      if (!incremented) {
        option = 0;
      }
    }
    builder.AppendValue(option, instance->GetOptionIndexBitCount());
    base += count;
  }
  if (incremented) {
    permutation = builder.GetResult();
  }
  return incremented;
}

bool CFeatureSet::IncrementDynamicRuntimeId(CDynamicRuntimeId& id,
                                            uint implicitStaticFeatureMask) const {
  CDynamicRuntimeIdBuilder builder;
  bool incremented = false;
  for (const CSelectedFeatureOption& selected :
       GetSelectedDynamicRuntimeOptions(id, implicitStaticFeatureMask)) {
    const IFeatureInstance* instance = selected.GetFeatureInstancePtr();
    uint option = selected.GetOptionIndex();
    if (!incremented) {
      ++option;
      incremented = option < instance->GetOptionCount();
      if (!incremented) {
        option = 0;
      }
    }
    builder.AppendValue(option, instance->GetOptionIndexBitCount());
  }
  if (incremented) {
    id = builder.GetResult();
  }
  return incremented;
}

CPermutationRange::CPermutationRange() : mSet(nullptr) {}

CPermutationRange::CPermutationRange(const CFeatureSet& set, const CPermutation& first)
: mSet(&set), mFirst(first) {}

CPermutationRange::CPermutationRange(const CPermutationRange& other) = default;

CPermutationRange::~CPermutationRange() {}

CPermutationRange& CPermutationRange::operator=(const CPermutationRange& other) = default;

CPermutationRange::const_iterator CPermutationRange::begin() const {
  return mSet != nullptr ? const_iterator(this, mFirst) : const_iterator();
}

CPermutationRange::const_iterator CPermutationRange::end() const { return const_iterator(); }

bool CPermutationRange::IncrementPermutation(CPermutation& permutation) const {
  return mSet->IncrementPermutation(permutation);
}

CPermutationRange::const_iterator::const_iterator() : mRange(nullptr) {}

CPermutationRange::const_iterator::const_iterator(const CPermutationRange* range,
                                                  const CPermutation& permutation)
: mRange(range), mPermutation(permutation) {}

CPermutationRange::const_iterator& CPermutationRange::const_iterator::operator++() {
  do {
    if (!mRange->IncrementPermutation(mPermutation)) {
      mRange = nullptr;
      break;
    }
  } while (!mRange->mSet->IsValidPermutation(mPermutation));
  return *this;
}

CPermutation CPermutationRange::const_iterator::operator*() const { return mPermutation; }

bool operator==(const CPermutationRange::const_iterator& a,
                const CPermutationRange::const_iterator& b) {
  return a.IsEnd() && b.IsEnd();
}

bool operator!=(const CPermutationRange::const_iterator& a,
                const CPermutationRange::const_iterator& b) {
  return !(a == b);
}

CSelectedFeatureOption::CSelectedFeatureOption()
: mInstance(nullptr), mOption(IFeatureInstance::kNoOption) {}

CSelectedFeatureOption::CSelectedFeatureOption(const IFeatureInstance* instance, uint option)
: mInstance(instance), mOption(option) {}

CSelectedFeatureOption::CSelectedFeatureOption(const CSelectedFeatureOption& other) = default;

CSelectedFeatureOption::~CSelectedFeatureOption() {}

CSelectedFeatureOption&
CSelectedFeatureOption::operator=(const CSelectedFeatureOption& other) = default;

bool CSelectedFeatureOption::IsValidOption() const { return mOption < mInstance->GetOptionCount(); }

uint CSelectedFeatureOption::GetFeatureOptionCount() const { return mInstance->GetOptionCount(); }

const rstl::string& CSelectedFeatureOption::GetFeatureInstanceName() const {
  return mInstance->GetInstanceName();
}

const rstl::string& CSelectedFeatureOption::GetOptionName() const {
  return mInstance->GetOptionName(mOption);
}

const IFeatureInstance* CSelectedFeatureOption::GetFeatureInstancePtr() const { return mInstance; }

uint CSelectedFeatureOption::GetOptionIndex() const { return mOption; }

bool operator==(const CSelectedFeatureOption& a, const CSelectedFeatureOption& b) {
  return a.GetFeatureInstancePtr() == b.GetFeatureInstancePtr() &&
         a.GetOptionIndex() == b.GetOptionIndex();
}

bool operator!=(const CSelectedFeatureOption& a, const CSelectedFeatureOption& b) {
  return !(a == b);
}

CPermutationFeatureOptionRange::CPermutationFeatureOptionRange(const CFeatureSet& set,
                                                               const CPermutation& permutation)
: mSet(&set), mPermutation(permutation) {}

CPermutationFeatureOptionRange::CPermutationFeatureOptionRange(
    const CPermutationFeatureOptionRange& other) = default;

CPermutationFeatureOptionRange::~CPermutationFeatureOptionRange() {}

CPermutationFeatureOptionRange& CPermutationFeatureOptionRange::operator=(
    const CPermutationFeatureOptionRange& other) = default;

const CFeatureSet& CPermutationFeatureOptionRange::GetFeatureSet() const { return *mSet; }

const CPermutation& CPermutationFeatureOptionRange::GetPermutation() const { return mPermutation; }

CPermutationFeatureOptionRange::const_iterator CPermutationFeatureOptionRange::begin() const {
  return const_iterator(this, 0, 0);
}

CPermutationFeatureOptionRange::const_iterator CPermutationFeatureOptionRange::end() const {
  return const_iterator(this, mSet->GetTotalOptionCount(), mSet->GetTotalOptionIndexBitCount());
}

CPermutationFeatureOptionRange::const_iterator::const_iterator()
: mRange(nullptr), mIndex(0), mBitOffset(0) {}

CPermutationFeatureOptionRange::const_iterator::const_iterator(
    const CPermutationFeatureOptionRange* range, uint index, ushort bitOffset)
: mRange(range), mIndex(index), mBitOffset(bitOffset) {}

CPermutationFeatureOptionRange::const_iterator::const_iterator(const const_iterator& other) =
    default;

CPermutationFeatureOptionRange::const_iterator::~const_iterator() {}

CPermutationFeatureOptionRange::const_iterator&
CPermutationFeatureOptionRange::const_iterator::operator=(const const_iterator& other) = default;

const IFeatureInstance*
CPermutationFeatureOptionRange::const_iterator::GetFeatureInstancePtr() const {
  if (mRange == nullptr) {
    return nullptr;
  }
  const rstl::vector< rstl::rc_ptr< IFeatureInstance > >& instances =
      mRange->GetFeatureSet().GetFeatureInstancePtrs();
  return mIndex < uint(instances.size()) ? instances[mIndex].get() : nullptr;
}

CSelectedFeatureOption CPermutationFeatureOptionRange::const_iterator::GetSelectedOption() const {
  const IFeatureInstance* instance = GetFeatureInstancePtr();
  if (instance == nullptr) {
    return CSelectedFeatureOption();
  }
  return CSelectedFeatureOption(instance, mRange->GetPermutation().GetMaskedValue(
                                              instance->GetOptionIndexBitCount(), mBitOffset));
}

CSelectedFeatureOption CPermutationFeatureOptionRange::const_iterator::operator*() const {
  return GetSelectedOption();
}

CPermutationFeatureOptionRange::const_iterator&
CPermutationFeatureOptionRange::const_iterator::operator++() {
  if (const IFeatureInstance* instance = GetFeatureInstancePtr()) {
    ++mIndex;
    mBitOffset += instance->GetOptionIndexBitCount();
  }
  return *this;
}

bool operator==(const CPermutationFeatureOptionRange::const_iterator& a,
                const CPermutationFeatureOptionRange::const_iterator& b) {
  return a.GetSelectedOption() == b.GetSelectedOption();
}

bool operator!=(const CPermutationFeatureOptionRange::const_iterator& a,
                const CPermutationFeatureOptionRange::const_iterator& b) {
  return a.GetSelectedOption() != b.GetSelectedOption();
}

CDynamicRuntimeIdFeatureOptionRange::CDynamicRuntimeIdFeatureOptionRange(
    const CFeatureSet& set, const CDynamicRuntimeId& id, uint implicitStaticFeatureMask)
: mSet(&set), mId(id), mImplicitStaticFeatureMask(implicitStaticFeatureMask) {}

CDynamicRuntimeIdFeatureOptionRange::CDynamicRuntimeIdFeatureOptionRange(
    const CDynamicRuntimeIdFeatureOptionRange& other) = default;

CDynamicRuntimeIdFeatureOptionRange::~CDynamicRuntimeIdFeatureOptionRange() {}

CDynamicRuntimeIdFeatureOptionRange& CDynamicRuntimeIdFeatureOptionRange::operator=(
    const CDynamicRuntimeIdFeatureOptionRange& other) = default;

const CFeatureSet& CDynamicRuntimeIdFeatureOptionRange::GetFeatureSet() const { return *mSet; }

const CDynamicRuntimeId& CDynamicRuntimeIdFeatureOptionRange::GetDynamicRuntimeId() const {
  return mId;
}

uint CDynamicRuntimeIdFeatureOptionRange::GetImplicitStaticFeatureMask() const {
  return mImplicitStaticFeatureMask;
}

CDynamicRuntimeIdFeatureOptionRange::const_iterator
CDynamicRuntimeIdFeatureOptionRange::begin() const {
  return const_iterator(this, 0, 0);
}

CDynamicRuntimeIdFeatureOptionRange::const_iterator
CDynamicRuntimeIdFeatureOptionRange::end() const {
  return const_iterator(this, mSet->GetTotalOptionCount(), mSet->GetTotalOptionIndexBitCount());
}

uint CDynamicRuntimeIdFeatureOptionRange::const_iterator::FindValidFeatureInstanceIndex(
    uint index, uint implicitStaticFeatureMask) {
  while ((implicitStaticFeatureMask >> (index % 32) & 1) != 0) {
    ++index;
  }
  return index;
}

CDynamicRuntimeIdFeatureOptionRange::const_iterator::const_iterator()
: mRange(nullptr), mIndex(0), mBitOffset(0) {}

CDynamicRuntimeIdFeatureOptionRange::const_iterator::const_iterator(
    const CDynamicRuntimeIdFeatureOptionRange* range, uint index, ushort bitOffset)
: mRange(range)
, mIndex(FindValidFeatureInstanceIndex(
      index, range != nullptr ? range->GetImplicitStaticFeatureMask() : 0))
, mBitOffset(bitOffset) {}

CDynamicRuntimeIdFeatureOptionRange::const_iterator::const_iterator(const const_iterator& other) =
    default;

CDynamicRuntimeIdFeatureOptionRange::const_iterator::~const_iterator() {}

CDynamicRuntimeIdFeatureOptionRange::const_iterator&
CDynamicRuntimeIdFeatureOptionRange::const_iterator::operator=(const const_iterator& other) =
    default;

const IFeatureInstance*
CDynamicRuntimeIdFeatureOptionRange::const_iterator::GetFeatureInstancePtr() const {
  if (mRange == nullptr) {
    return nullptr;
  }
  const rstl::vector< const CSimpleFeatureInstance* >& instances =
      mRange->GetFeatureSet().GetDynamicRuntimeFeatureInstancePtrs();
  return mIndex < uint(instances.size()) ? instances[mIndex] : nullptr;
}

CSelectedFeatureOption
CDynamicRuntimeIdFeatureOptionRange::const_iterator::GetSelectedOption() const {
  const IFeatureInstance* instance = GetFeatureInstancePtr();
  if (instance == nullptr) {
    return CSelectedFeatureOption();
  }
  return CSelectedFeatureOption(instance, mRange->GetDynamicRuntimeId().GetMaskedValue(
                                              instance->GetOptionIndexBitCount(), mBitOffset));
}

CSelectedFeatureOption CDynamicRuntimeIdFeatureOptionRange::const_iterator::operator*() const {
  return GetSelectedOption();
}

CDynamicRuntimeIdFeatureOptionRange::const_iterator&
CDynamicRuntimeIdFeatureOptionRange::const_iterator::operator++() {
  if (const IFeatureInstance* instance = GetFeatureInstancePtr()) {
    mBitOffset += instance->GetOptionIndexBitCount();
    mIndex = FindValidFeatureInstanceIndex(mIndex + 1, mRange->GetImplicitStaticFeatureMask());
  }
  return *this;
}

bool operator==(const CDynamicRuntimeIdFeatureOptionRange::const_iterator& a,
                const CDynamicRuntimeIdFeatureOptionRange::const_iterator& b) {
  return a.GetSelectedOption() == b.GetSelectedOption();
}

bool operator!=(const CDynamicRuntimeIdFeatureOptionRange::const_iterator& a,
                const CDynamicRuntimeIdFeatureOptionRange::const_iterator& b) {
  return a.GetSelectedOption() != b.GetSelectedOption();
}

} // namespace NMaterialUtil
