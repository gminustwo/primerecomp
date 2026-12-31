#include "Kyoto/DataBag/CCharFilterSet.hpp"

#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/new.hpp"

CCharFilterSet::CCharFilterSet(EFilterType type) : mType(type) {}

CCharFilterSet::~CCharFilterSet() {}

CCharFilterSet* CCharFilterSet::Load(CDataStream& in) {
  const EFilterType type = EFilterType(in.ReadInt32());
  CCharFilterSet* set = NEW CCharFilterSet(type);
  const int count = in.ReadInt32();
  set->mIds.reserve_back(ulong(count));
  for (int i = 0; i < count; ++i) {
    set->mIds.push_back(in.ReadGuid());
  }
  return set;
}

CCharFilterSet* CCharFilterSet::Clone() {
  CCharFilterSet* set = NEW CCharFilterSet(mType);
  set->mIds = mIds;
  return set;
}

inline bool CCharFilterSet::operator==(const CCharFilterSet& other) const {
  if (mType != other.mType || mIds.size() != other.mIds.size()) {
    return false;
  }
  for (int i = 0; i < mIds.size(); ++i) {
    if (mIds[i] != other.mIds[i]) {
      return false;
    }
  }
  return true;
}

CCharFilterEvalDescr::CCharFilterEvalDescr(const CGuid& id, const CStringHashedCase&)
: CEvalDataDescription(id, GetStaticName(), CBoolDataClass::sInstance) {}

CCharFilterEvalDescr::~CCharFilterEvalDescr() {}

CDataBag* CCharFilterEvalDescr::GetDefault() const { return nullptr; }

CDataBag* CCharFilterEvalDescr::CreateInstance(const CStringHashedCase* name, bool) const {
  CCharFilterSet* set = NEW CCharFilterSet(CCharFilterSet::kFT_0);
  return NEW CCharFilterEval(name ? *name : mName, this, set);
}

CDataBag* CCharFilterEvalDescr::LoadInstance(const CStringHashedCase* name,
                                             CDataStream& in) const {
  const CStringHashedCase ownName(in.ReadString());
  in.ReadGuidOptional();
  CCharFilterSet* set = CCharFilterSet::Load(in);
  return NEW CCharFilterEval(name ? *name : ownName, this, set);
}

CCharFilterEvalDescr* CCharFilterEvalDescr::LoadDefinition(const CGuid& id,
                                                           const CStringHashedCase& name,
                                                           CDataStream&) {
  return NEW CCharFilterEvalDescr(id, name);
}

void CCharFilterEvalDescr::Uninitialize(CDataBagManager*) const { delete this; }

const CStringHashedCase& CCharFilterEvalDescr::GetStaticName() {
  return CDataBagValues::sCharFilterEvalTypeStr;
}

CCharFilterEval::CCharFilterEval(const CStringHashedCase& name, const CCharFilterEvalDescr* descr,
                                 CCharFilterSet* set)
: CEvalDataBag(name, descr), mSet(set) {}

CCharFilterEval::~CCharFilterEval() {
  if (CCharFilterSet* set = mSet) {
    mSet = nullptr;
    delete set;
  }
}

CDataBag* CCharFilterEval::CreateInstance(const CStringHashedCase* name) const {
  CCharFilterSet* set = mSet->Clone();
  return NEW CCharFilterEval(name ? *name : mDescr->GetName(),
                             static_cast< const CCharFilterEvalDescr* >(mDescr), set);
}

bool CCharFilterEval::IsEquivalent(const CDataBag& other) const {
  if (this == &other) {
    return true;
  }
  return other.GetDescription() == mDescr &&
         *static_cast< const CCharFilterEval& >(other).mSet == *mSet;
}
