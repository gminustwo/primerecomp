#include "Kyoto/Materials/IFeatureInstance.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NMaterialUtil {

SFeatureOptionBindVariablesFunc::SFeatureOptionBindVariablesFunc()
: mFunc(nullptr), mDefinition(nullptr), mOption(0), mDataIds(nullptr), mBindingFlags(0) {}

static inline uchar get_option_index_bit_count(uint optionCount) {
  return uchar(CMath::LogBase2(optionCount - 1) + 1);
}

IFeatureInstance::IFeatureInstance(const rstl::string& name, EFeatureDataOrigin origin,
                                   uint optionCount)
: mName(name)
, mOrigin(origin)
, mOptionCount(optionCount)
, x28_(0)
, mOptionIndexBitCount(get_option_index_bit_count(mOptionCount)) {}

IFeatureInstance::IFeatureInstance(CInputStream& in)
: mName(in)
, mOrigin(EFeatureDataOrigin(in.ReadInt32()))
, mOptionCount(in.ReadUint32())
, x28_(0)
, mOptionIndexBitCount(get_option_index_bit_count(mOptionCount)) {}

IFeatureInstance::~IFeatureInstance() {}

void IFeatureInstance::PutTo(COutputStream& out) const {
  mName.PutTo(out);
  out.WriteInt32(mOrigin);
  out.WriteUint32(mOptionCount);
}

const rstl::string& IFeatureInstance::GetInstanceName() const { return mName; }

} // namespace NMaterialUtil
