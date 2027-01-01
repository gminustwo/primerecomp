#include "MetroidPrime/CRuleSet.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

CRuleSetRule::CRuleSetRule(CInputStream& in) {
  const int conditions = in.ReadInt16();
  mConditions.reserve(ulong(long(conditions)));
  for (int i = 0; i < conditions; ++i) {
    mConditions.push_back(CRuleCondition(in));
  }
  const int actions = in.ReadInt16();
  mActions.reserve(ulong(long(actions)));
  for (int i = 0; i < actions; ++i) {
    mActions.push_back(CRuleAction(in));
  }
}

CRuleSet::CRuleSet(CInputStream& in) : x10_(gkInvalidAssetId) {
  const int count = in.ReadInt16();
  mRules.reserve(ulong(long(count)));
  for (int i = 0; i < count; ++i) {
    mRules.push_back(CRuleSetRule(in));
  }
  in.SkipAhead(ulong(long(in.ReadInt32())));
}

uint CRuleSet::ResType() { return 'RSTC'; }

const CFactoryFnReturn FRuleFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                      IObjectStore* store) {
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  CRuleSet* const object = NEW CRuleSet(in);
  object->SetId(tag.GetId());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CRuleSet >(object));
}

extern const SFactoryDefinition FRuleFactoryDef;
const SFactoryDefinition FRuleFactoryDef = {&FRuleFactory, 0, 'RSTC'};
