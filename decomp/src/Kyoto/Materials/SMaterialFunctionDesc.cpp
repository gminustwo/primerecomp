#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"

SMaterialFunctionDesc::SMaterialFunctionDesc(const CGuid& typeId, ushort version, bool permutationsMayGo,
                                             TBuildFunction build)
: mTypeId(typeId), mVersion(version), mPermutationsMayGo(permutationsMayGo), mBuild(build) {}

bool SMaterialFunctionDescCompareTypeId::operator()(const CGuid& a, const SMaterialFunctionDesc& b) const {
  return a < b.mTypeId;
}

bool SMaterialFunctionDescCompareTypeId::operator()(const SMaterialFunctionDesc& a, const CGuid& b) const {
  return a.mTypeId < b;
}

bool SMaterialFunctionDescCompareTypeId::operator()(const SMaterialFunctionDesc& a,
                                                    const SMaterialFunctionDesc& b) const {
  return a.mTypeId < b.mTypeId;
}
