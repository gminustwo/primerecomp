#include "Kyoto/Materials/CCompositeFeatureInstance.hpp"
#include "Kyoto/Materials/CFeatureSet.hpp"
#include "Kyoto/Materials/CSimpleFeatureInstance.hpp"
#include "Kyoto/Materials/IFeatureInstance.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NMaterialUtil {

uint find_option_index_from_option_name(const IFeatureInstance& instance,
                                        const rstl::string& name) {
  const uint count = instance.GetOptionCount();
  for (uint i = 0; i != count; ++i) {
    if (name == instance.GetOptionName(i)) {
      return i;
    }
  }
  return IFeatureInstance::kNoOption;
}

uint calculate_total_option_count(
    const rstl::vector< rstl::rc_ptr< IFeatureInstance > >& instances) {
  uint result = 0;
  for (const rstl::rc_ptr< IFeatureInstance >& instance : instances) {
    result += instance->GetOptionCount();
  }
  return result;
}

uint calculate_total_option_index_bit_count(
    const rstl::vector< rstl::rc_ptr< IFeatureInstance > >& instances) {
  uint result = 0;
  for (const rstl::rc_ptr< IFeatureInstance >& instance : instances) {
    result += instance->GetOptionIndexBitCount();
  }
  return result;
}

void append_feature_set_option_value(TFeatureOptionValues& values, uint optionCount, uint option) {
  const ulong first = values.size();
  values.insert(values.end(), optionCount, false);
  values.set(first + option, true);
}

void append_feature_set_option_value(TFeatureOptionAvailability& values, uint optionCount,
                                     uint option) {
  const int first = values.size();
  for (uint i = 0; i != optionCount; ++i) {
    values.push_back(false);
  }
  values.data()[long(first) + option] = true;
}

template < typename It >
void accumulate_feature_set_option_values(TFeatureOptionValues& values, const CFeatureSet& set,
                                          const It& first, const It&) {
  uint base = uint(values.size());
  values.insert(values.end(), set.GetTotalOptionCount(), false);
  It it(first);
  for (const rstl::rc_ptr< IFeatureInstance >& instance : set.GetFeatureInstancePtrs()) {
    values.set(base + (*it).GetOptionIndex(), true);
    base += instance->GetOptionCount();
    ++it;
  }
}

template void accumulate_feature_set_option_values(
    TFeatureOptionValues& values, const CFeatureSet& set,
    const CPermutationFeatureOptionRange::const_iterator& first,
    const CPermutationFeatureOptionRange::const_iterator& last);

void accumulate_feature_set_option_values(TFeatureOptionValues& values, const CFeatureSet& set,
                                          const CPermutation& permutation) {
  const CPermutationFeatureOptionRange options = set.GetSelectedOptions(permutation);
  accumulate_feature_set_option_values(values, set, options.begin(), options.end());
}

void accumulate_feature_set_option_values(TFeatureOptionValues& values, const CFeatureSet& set,
                                          const rstl::vector< CSelectedFeatureOption >& options) {
  accumulate_feature_set_option_values(values, set, options.begin(), options.end());
}

void coutput_stream_helper(const rstl::rc_ptr< IFeatureInstance >& instance, COutputStream& out) {
  out.WriteInt32(instance->GetType());
  instance->PutTo(out);
}

rstl::rc_ptr< IFeatureInstance >
cinput_stream_helper(const TType< rstl::rc_ptr< IFeatureInstance > >&, CInputStream& in) {
  switch (in.ReadInt32()) {
  case kFIT_Simple:
    return rstl::make_ncrc_ptr< CSimpleFeatureInstance >(in);
  case kFIT_Composite:
    return rstl::make_ncrc_ptr< CCompositeFeatureInstance >(in);
  case kFIT_ExplicitComposite:
    return rstl::make_ncrc_ptr< CExplicitCompositeFeatureInstance >(in);
  default:
    return rstl::rc_ptr< IFeatureInstance >();
  }
}

} // namespace NMaterialUtil

template class rstl::bit_vector< rstl::reserved_vector< uint, 64 > >;
