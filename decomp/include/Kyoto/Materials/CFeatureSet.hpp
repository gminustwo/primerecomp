#pragma once

#include "Kyoto/Materials/CBoolExpressionEvaluator.hpp"
#include "Kyoto/Materials/CPermutation.hpp"
#include "Kyoto/Materials/IFeatureInstance.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NMaterialUtil {

class CFeatureSet;

// Says which permutations a set has shaders for.
class CPermutationExportFilter {
public:
  CPermutationExportFilter(CBoolExpressionEvaluator&& condition);
  CPermutationExportFilter(CInputStream& in);
  ~CPermutationExportFilter();

  void PutTo(COutputStream& out) const;

  bool IsValidFilterExpression() const;
  const CBoolExpressionEvaluator& GetCondition() const;
  bool IsValidPermutation(const CFeatureSet& set, const CPermutation& permutation) const;

private:
  CBoolExpressionEvaluator mCondition;
};

class CSelectedFeatureOption {
public:
  CSelectedFeatureOption();
  CSelectedFeatureOption(const IFeatureInstance* instance, uint option);
  CSelectedFeatureOption(const CSelectedFeatureOption& other);
  ~CSelectedFeatureOption();
  CSelectedFeatureOption& operator=(const CSelectedFeatureOption& other);

  bool IsValidOption() const;
  uint GetFeatureOptionCount() const;
  const rstl::string& GetFeatureInstanceName() const;
  const rstl::string& GetOptionName() const;
  const IFeatureInstance* GetFeatureInstancePtr() const;
  uint GetOptionIndex() const;

private:
  const IFeatureInstance* mInstance;
  uint mOption;
};
CHECK_SIZEOF(CSelectedFeatureOption, 0x10);

bool operator==(const CSelectedFeatureOption& a, const CSelectedFeatureOption& b);
bool operator!=(const CSelectedFeatureOption& a, const CSelectedFeatureOption& b);

// The options a permutation stands for.
class CPermutationFeatureOptionRange {
public:
  class const_iterator {
  public:
    const_iterator();
    const_iterator(const CPermutationFeatureOptionRange* range, uint index, ushort bitOffset);
    const_iterator(const const_iterator& other);
    ~const_iterator();
    const_iterator& operator=(const const_iterator& other);

    const IFeatureInstance* GetFeatureInstancePtr() const;
    NMaterialUtil::CSelectedFeatureOption GetSelectedOption() const;
    NMaterialUtil::CSelectedFeatureOption operator*() const;
    const_iterator& operator++();

  private:
    const CPermutationFeatureOptionRange* mRange;
    uint mIndex;
    ushort mBitOffset;
  };

  CPermutationFeatureOptionRange(const CFeatureSet& set, const CPermutation& permutation);
  CPermutationFeatureOptionRange(const CPermutationFeatureOptionRange& other);
  ~CPermutationFeatureOptionRange();
  CPermutationFeatureOptionRange& operator=(const CPermutationFeatureOptionRange& other);

  const CFeatureSet& GetFeatureSet() const;
  const CPermutation& GetPermutation() const;

  const_iterator begin() const;
  const_iterator end() const;

private:
  const CFeatureSet* mSet;
  CPermutation mPermutation;
};
CHECK_SIZEOF(CPermutationFeatureOptionRange, 0x18);

bool operator==(const CPermutationFeatureOptionRange::const_iterator& a,
                const CPermutationFeatureOptionRange::const_iterator& b);
bool operator!=(const CPermutationFeatureOptionRange::const_iterator& a,
                const CPermutationFeatureOptionRange::const_iterator& b);

// The options a dynamic runtime id stands for. The features in the mask aren't in it.
class CDynamicRuntimeIdFeatureOptionRange {
public:
  class const_iterator {
  public:
    const_iterator();
    const_iterator(const CDynamicRuntimeIdFeatureOptionRange* range, uint index, ushort bitOffset);
    const_iterator(const const_iterator& other);
    ~const_iterator();
    const_iterator& operator=(const const_iterator& other);

    const IFeatureInstance* GetFeatureInstancePtr() const;
    NMaterialUtil::CSelectedFeatureOption GetSelectedOption() const;
    NMaterialUtil::CSelectedFeatureOption operator*() const;
    const_iterator& operator++();

    static uint FindValidFeatureInstanceIndex(uint index, uint implicitStaticFeatureMask);

  private:
    const CDynamicRuntimeIdFeatureOptionRange* mRange;
    uint mIndex;
    ushort mBitOffset;
  };

  CDynamicRuntimeIdFeatureOptionRange(const CFeatureSet& set, const CDynamicRuntimeId& id,
                                      uint implicitStaticFeatureMask);
  CDynamicRuntimeIdFeatureOptionRange(const CDynamicRuntimeIdFeatureOptionRange& other);
  ~CDynamicRuntimeIdFeatureOptionRange();
  CDynamicRuntimeIdFeatureOptionRange&
  operator=(const CDynamicRuntimeIdFeatureOptionRange& other);

  const CFeatureSet& GetFeatureSet() const;
  const CDynamicRuntimeId& GetDynamicRuntimeId() const;
  uint GetImplicitStaticFeatureMask() const;

  const_iterator begin() const;
  const_iterator end() const;

private:
  const CFeatureSet* mSet;
  CDynamicRuntimeId mId;
  uint mImplicitStaticFeatureMask;
};
CHECK_SIZEOF(CDynamicRuntimeIdFeatureOptionRange, 0x18);

bool operator==(const CDynamicRuntimeIdFeatureOptionRange::const_iterator& a,
                const CDynamicRuntimeIdFeatureOptionRange::const_iterator& b);
bool operator!=(const CDynamicRuntimeIdFeatureOptionRange::const_iterator& a,
                const CDynamicRuntimeIdFeatureOptionRange::const_iterator& b);

// All permutations of a set that its filter lets through.
class CPermutationRange {
public:
  class const_iterator {
  public:
    const_iterator();
    const_iterator(const CPermutationRange* range, const CPermutation& permutation);

    CPermutation operator*() const;
    const_iterator& operator++();
    // Only the end is equal to another: that one has no range.
    inline bool IsEnd() const { return mRange == nullptr; }

  private:
    const CPermutationRange* mRange;
    CPermutation mPermutation;
  };

  CPermutationRange();
  CPermutationRange(const CFeatureSet& set, const CPermutation& first);
  CPermutationRange(const CPermutationRange& other);
  ~CPermutationRange();
  CPermutationRange& operator=(const CPermutationRange& other);

  bool IncrementPermutation(CPermutation& permutation) const;

  const_iterator begin() const;
  const_iterator end() const;

private:
  const CFeatureSet* mSet;
  CPermutation mFirst;
};
CHECK_SIZEOF(CPermutationRange, 0x18);

bool operator==(const CPermutationRange::const_iterator& a,
                const CPermutationRange::const_iterator& b);
bool operator!=(const CPermutationRange::const_iterator& a,
                const CPermutationRange::const_iterator& b);

// The features of one kind of material.
class CFeatureSet {
public:
  CFeatureSet(rstl::vector< rstl::rc_ptr< IFeatureInstance > >&& instances,
              CBoolExpressionEvaluator&& filter);
  CFeatureSet(CInputStream& in);
  ~CFeatureSet();

  void PutTo(COutputStream& out) const;

  const rstl::vector< rstl::rc_ptr< IFeatureInstance > >& GetFeatureInstancePtrs() const;
  const CPermutationExportFilter& GetPermutationFilter() const;
  const rstl::vector< const CSimpleFeatureInstance* >& GetDynamicRuntimeFeatureInstancePtrs() const;
  uint GetTotalOptionCount() const;
  ushort GetTotalOptionIndexBitCount() const;
  uint GetOptionBindFuncReserveCount() const;
  ulong GetUnfilteredPermutationCount() const;

  // Nothing when a feature has no option for the material.
  rstl::optional_object< CPermutation > SelectPermutation(const CMaterialInstance& material) const;
  rstl::optional_object< CPermutation > SelectPermutation(TFeatureOptionValues& values,
                                                          const CMaterialInstance& material) const;
  rstl::optional_object< CPermutation >
  SelectPermutationIgnoreRequirements(const CMaterialInstance& material) const;
  rstl::optional_object< CDynamicRuntimeId >
  SelectDynamicRuntimeId(const CMaterialInstance& material, uint implicitStaticFeatureMask) const;

  bool AccumulateOptionBindVariablesFuncs(rstl::vector< SFeatureOptionBindVariablesFunc >& funcs,
                                          const CPermutation& permutation,
                                          const rstl::vector< CShaderVariable >& variables) const;
  bool AccumulateOptionBindVariablesFuncs(
      rstl::vector< SFeatureOptionBindVariablesFunc >& funcs, TFeatureOptionValues& values,
      const CPermutation& permutation,
      rstl::memory_array< const CShaderVariable >& variables) const;

  CPermutationFeatureOptionRange GetSelectedOptions(const CPermutation& permutation) const;
  CDynamicRuntimeIdFeatureOptionRange
  GetSelectedDynamicRuntimeOptions(const CDynamicRuntimeId& id,
                                   uint implicitStaticFeatureMask) const;
  CPermutationRange GetAllPermutations() const;
  bool IsValidPermutation(const CPermutation& permutation) const;
  CPermutation BuildPermutation(const TFeatureOptionValues& values) const;

  // On to the next one: false after the last. Features with a bit in fixed keep their option.
  bool IncrementPermutation(CPermutation& permutation) const;
  bool IncrementPermutation(CPermutation& permutation, const TFeatureOptionValues& fixed) const;
  bool IncrementDynamicRuntimeId(CDynamicRuntimeId& id, uint implicitStaticFeatureMask) const;

private:
  inline void FindDynamicRuntimeInstances();

  rstl::vector< rstl::rc_ptr< IFeatureInstance > > mInstances;
  ulong mUnfilteredPermutationCount;
  uint mTotalOptionCount;
  ushort mTotalOptionIndexBitCount;
  uint mOptionBindFuncReserveCount;
  CPermutationExportFilter mFilter;
  rstl::vector< const CSimpleFeatureInstance* > mDynamicRuntimeInstances;
};
CHECK_SIZEOF(CFeatureSet, 0x48);

// Sets the values for a permutation's options.
void accumulate_feature_set_option_values(TFeatureOptionValues& values, const CFeatureSet& set,
                                          const CPermutation& permutation);
void accumulate_feature_set_option_values(TFeatureOptionValues& values, const CFeatureSet& set,
                                          const rstl::vector< CSelectedFeatureOption >& options);
template < typename It >
void accumulate_feature_set_option_values(TFeatureOptionValues& values, const CFeatureSet& set,
                                          const It& first, const It& last);

} // namespace NMaterialUtil
