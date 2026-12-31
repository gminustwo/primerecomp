#include "Kyoto/DataBag/CEnumValueDescription.hpp"

#include "Kyoto/DataBag/CDataBagManager.hpp"
#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/new.hpp"

CEnumValueEntry::CEnumValueEntry(const CGuid& id, const CStringHashedCase& name, int value)
: mId(id), mName(name), mValue(value) {}

CEnumValueDescription::CEnumValueDescription(const CDataClass* type, bool open)
: CDataDescr(type->GetId(), type->GetName(), type)
, mDefaultIndex(0)
, mDefault(nullptr)
, mIsOpen(open) {
  mIsEnum = true;
}

CEnumValueDescription::~CEnumValueDescription() {
  delete __atomic_exchange_n(&mDefault, nullptr, __ATOMIC_ACQ_REL);
}

CDataBag* CEnumValueDescription::GetDefault() const { return mDefault; }

CDataBag* CEnumValueDescription::LoadInstance(const CStringHashedCase* name,
                                              CDataStream& in) const {
  const CStringHashedCase ownName(in.ReadString());
  const rstl::optional_object< CGuid > id = in.ReadGuidOptional();
  int index = in.ReadInt32();
  const CGuid valueId = in.ReadGuid();
  if (index < 0 || index >= mIds.size() || !(mIds[index] == valueId)) {
    // The list has changed since.
    index = -1;
    for (int i = 0; i < mIds.size(); ++i) {
      if (mIds[i] == valueId) {
        index = i;
      }
    }
  }
  CEnumDataValue* value = NEW CEnumDataValue(name ? *name : ownName, this, index, valueId);
  if (id.valid()) {
    value->SetId(*id);
  }
  return value;
}

CDataBag* CEnumValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CEnumDataValue(name ? *name : mName, this, mDefaultIndex, mIds[mDefaultIndex]);
}

void CEnumValueDescription::Uninitialize(CDataBagManager*) const { delete this; }

CEnumValueDescription* CEnumValueDescription::LoadDefinition(const CGuid& id,
                                                             const CStringHashedCase&,
                                                             CDataStream& in) {
  const CDataClass* type = in.ResolveManagerPtr()->GetClassPtrById(id);
  const bool hasValues = in.ReadBool();
  CEnumValueDescription* descr = NEW CEnumValueDescription(type, !hasValues);
  if (!hasValues) {
    return descr;
  }
  const int count = in.ReadInt32();
  const int defaultValue = in.ReadInt32();
  descr->mNames.reserve_back(ulong(count));
  descr->mIds.reserve_back(ulong(count));
  for (int i = 0; i < count; ++i) {
    const CStringHashedCase name(in.ReadString());
    const CGuid valueId = in.ReadGuid();
    descr->mNames.push_back(name);
    descr->mIds.push_back(valueId);
  }
  descr->mDefault = NEW CEnumDataValue(CDataBagValues::sDefaultStr, descr, defaultValue,
                                       descr->mIds[defaultValue]);
  return descr;
}

CEnumDataValue::CEnumDataValue(const CStringHashedCase& name, const CEnumValueDescription* descr,
                               int value, const CGuid& id)
: CDataBag(name, descr), mValue(value), mValueId(id) {}

CEnumDataValue::~CEnumDataValue() {}

CDataBag* CEnumDataValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CEnumDataValue(name ? *name : mName,
                            static_cast< const CEnumValueDescription* >(mDescr), mValue, mValueId);
}

bool CEnumDataValue::IsEquivalent(const CDataBag& other) const {
  if (mDescr != other.GetDescription()) {
    return false;
  }
  const CEnumDataValue& value = static_cast< const CEnumDataValue& >(other);
  return mValue == value.mValue && mValueId == value.mValueId;
}
