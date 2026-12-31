#include "MetroidPrime/CRuleAction.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

CRuleAction::CRuleAction(CInputStream& in) : mName(in) {
  const int count = static_cast< signed char >(in.ReadUint8());
  mParameters.reserve(ulong(long(count)));
  for (int i = 0; i < count; ++i) {
    mParameters.push_back(CRuleValue(CRuleValue::kT_None, in));
  }
}
