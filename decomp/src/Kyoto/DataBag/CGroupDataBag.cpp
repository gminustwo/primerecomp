#include "Kyoto/DataBag/CGroupDataBag.hpp"

#include "Kyoto/DataBag/CDataBagLoadContext.hpp"
#include "Kyoto/DataBag/CDataBagManager.hpp"
#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "Kyoto/DataBag/CEnumValueDescription.hpp"
#include "Kyoto/DataBag/CEulerValue.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/new.hpp"

CGroupDataBag::CGroupDataBag(const CStringHashedCase& name, const CGroupDataDescr* descr)
: CDataBag(name, descr) {
  const int count = descr->GetInputCount();
  mInputs.resize_uninitialized(count);
  mIsSet.resize_uninitialized(count);
  for (int i = 0; i < count; ++i) {
    mInputs[i] = nullptr;
  }
}

CGroupDataBag::~CGroupDataBag() {
  for (int i = 0; i < mInputs.size(); ++i) {
    if (CDataBag* input = mInputs[i]) {
      mInputs[i] = nullptr;
      delete input;
    }
  }
}

const CDataBag* CGroupDataBag::GetInheritance() const { return mParent.get(); }

const CDataBag* CGroupDataBag::GetParentClassData() const { return FindElement(0); }

void CGroupDataBag::SetParent(const rstl::rc_ptr< CGroupDataBag >& parent) { mParent = parent; }

void CGroupDataBag::ClearInput(int i) {
  delete mInputs[i];
  mInputs[i] = nullptr;
  mIsSet[i] = false;
}

void CGroupDataBag::SetInput(int i, CDataBag* value) {
  if (CDataBag* old = mInputs[i]) {
    if (old == value) {
      return;
    }
    delete old;
  }
  mInputs[i] = value;
  mIsSet[i] = true;
}

bool CGroupDataBag::GetBoolValue(int i) const {
  return GetEffectiveElement(i)->AsBoolValue()->GetValue();
}

rstl::optional_object< bool > CGroupDataBag::GetBoolOptionalValue(int i) const {
  const CDataBag* value;
  if (mIsSet[i]) {
    value = mInputs[i];
    if (!value) {
      return rstl::optional_object< bool >();
    }
  } else {
    if (mParent.get()) {
      return mParent->GetBoolOptionalValue(i);
    }
    const CDataInputDescr* input = GetGroupDescription()->GetInput(i);
    value = input->GetDefault();
    if (!value) {
      if (input->IsOptional()) {
        return rstl::optional_object< bool >();
      }
      value = input->GetClass()->GetDefaultDescription()->GetDefault();
    }
  }
  return value->AsBoolValue()->GetValue();
}

const rstl::string& CGroupDataBag::GetStringValue(int i) const {
  return GetEffectiveElement(i)->AsStringValue()->GetValue();
}

rstl::optional_object< CObjectTag > CGroupDataBag::GetResourceValue(int i) const {
  for (const CGroupDataBag* bag = this; bag; bag = bag->mParent.get()) {
    if (const CDataBag* value = bag->mInputs[i]) {
      return value->AsResourceValue()->GetObjectTag();
    }
  }
  return rstl::optional_object< CObjectTag >();
}

int CGroupDataBag::GetEnumValue(int i) const { return FindElement(i)->ReqEnumValue()->GetValue(); }

const CGuid& CGroupDataBag::GetEnumValueId(int i) const {
  return FindElement(i)->ReqEnumValue()->GetValueId();
}

float CGroupDataBag::GetReal32(int i) const { return FindElement(i)->AsReal32Value()->GetValue(); }

const CVector2f& CGroupDataBag::GetVector2f(int i) const {
  return FindElement(i)->AsVector2fValue()->GetValue();
}

const CVector3f& CGroupDataBag::GetVector3f(int i) const {
  return FindElement(i)->AsVector3fValue()->GetValue();
}

const CQuaternion& CGroupDataBag::GetEulerRotation(int i) const {
  return FindElement(i)->AsEulerValue()->GetRotation();
}

const CGuid& CGroupDataBag::GetGuid(int i) const {
  return FindElement(i)->AsGuidValue()->GetValue();
}

const CDataListBag* CGroupDataBag::GetOptionalList(int i) const {
  for (const CGroupDataBag* bag = this; bag; bag = bag->mParent.get()) {
    if (const CDataBag* value = bag->mInputs[i]) {
      return static_cast< const CDataListBag* >(value);
    }
  }
  return nullptr;
}

const CDataBag* CGroupDataBag::GetElement(int i) const { return mInputs[i]; }

const CDataBag* CGroupDataBag::GetEffectiveElement(int i) const {
  const CGroupDataBag* bag = this;
  while (true) {
    if (const CDataBag* value = bag->mInputs[i]) {
      return value;
    }
    if (!bag->mParent.get()) {
      return bag->GetGroupDescription()->GetInput(i)->GetEffectiveDefault();
    }
    bag = bag->mParent.get();
  }
}

bool CGroupDataBag::IsEquivalent(const CDataBag& other) const {
  if (other.GetDescription() != mDescr) {
    return false;
  }
  const CGroupDataBag& group = static_cast< const CGroupDataBag& >(other);
  for (int i = 0; i < mInputs.size(); ++i) {
    const CDataBag* a = mInputs[i];
    const CDataBag* b = group.mInputs[i];
    if (a) {
      if (!b || !a->IsEquivalent(*b)) {
        return false;
      }
    } else if (b) {
      return false;
    }
  }
  return true;
}

bool CGroupDataBag::IsEffectivelyEquivalent(const CDataBag& other) const {
  if (other.GetDescription() != mDescr) {
    return false;
  }
  const CGroupDataBag& group = static_cast< const CGroupDataBag& >(other);
  for (int i = 0; i < mInputs.size(); ++i) {
    const CDataBag* a = GetEffectiveElement(i);
    const CDataBag* b = group.GetEffectiveElement(i);
    if (a) {
      if (!b || !a->IsEffectivelyEquivalent(*b)) {
        return false;
      }
    } else if (b) {
      return false;
    }
  }
  return true;
}

CEvalDataBag::CEvalDataBag(const CStringHashedCase& name, const CEvalDataDescription* descr)
: CGroupDataBag(name, descr) {}

CEvalDataBag::~CEvalDataBag() {}

CDataBag* CEvalDataBag::CreateInstance(const CStringHashedCase* name) const {
  return NEW CEvalDataBag(name ? *name : mDescr->GetName(),
                          static_cast< const CEvalDataDescription* >(mDescr));
}

CSystemDataBag::CSystemDataBag(const CStringHashedCase& name, const CSystemDataDescription* descr)
: CGroupDataBag(name, descr) {}

CSystemDataBag::~CSystemDataBag() {}

CDataBag* CSystemDataBag::CreateInstance(const CStringHashedCase* name) const {
  return NEW CSystemDataBag(name ? *name : mDescr->GetName(),
                            static_cast< const CSystemDataDescription* >(mDescr));
}

CDataInputDescr::CDataInputDescr(int index, const CStringHashedCase& name, const CDataClass* type,
                                 CDataBag* defaultValue, bool optional, bool leaveEmpty)
: mClass(type)
, mDefault(defaultValue)
, mIndex(short(index))
, mIsOptional(optional)
, mIsLeftEmpty(leaveEmpty)
, mName(name) {}

CDataBag* CDataInputDescr::LoadInstance(CDataStream& in) const {
  const CGuid id = in.ReadGuid();
  if (id == CGuid()) {
    return nullptr;
  }
  const CStringHashedCase name(in.ReadString()); // isn't used
  return in.ResolveManagerPtr()->GetDescriptionPtrById(id)->LoadInstance(&mName, in);
}

CDataBag* CDataInputDescr::CreateInstance() const {
  if (mDefault) {
    return mDefault->CreateInstance(&mName);
  }
  return mClass->GetDefaultDescription()->CreateInstance(&mName, true);
}

CDataInputDescr::~CDataInputDescr() {
  if (mDefault) {
    delete mDefault;
    mDefault = nullptr;
  }
}

bool CDataInputDescr::GetDefaultBoolValue() const { return GetEffectiveDefault()->AsBoolValue()->GetValue(); }

const rstl::string& CDataInputDescr::GetDefaultStringValue() const {
  return GetEffectiveDefault()->AsStringValue()->GetValue();
}

const CDataBag* CDataInputDescr::GetEffectiveDefault() const {
  return mDefault ? mDefault : mClass->GetDefaultDescription()->GetDefault();
}

CGroupDataDescr::CGroupDataDescr(const CGuid& id, const CStringHashedCase& name,
                                 const CDataClass* type)
: CDataDescr(id, name, type) {
  mIsGroup = true;
}

CGroupDataDescr::~CGroupDataDescr() {
  for (int i = 0; i < mInputs.size(); ++i) {
    delete __atomic_exchange_n(&mInputs[i], nullptr, __ATOMIC_ACQ_REL);
  }
}

CDataBag* CGroupDataDescr::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const CStringHashedCase ownName(in.ReadString());
  const rstl::optional_object< CGuid > id = in.ReadGuidOptional();
  const rstl::optional_object< CGuid > parentId = in.ReadGuidOptional();
  const ushort count = in.ReadUInt16();
  CGroupDataBag* bag =
      static_cast< CGroupDataBag* >(CreateInstance(name ? name : &ownName, false));
  if (parentId.valid()) {
    if (CDataStreamContext* context =
            in.GetContextById(CDataStreamDataBagContext::skDataContextId)) {
      CDataBagLoadContext& loaded =
          static_cast< CDataStreamDataBagContext* >(context)->GetContext();
      if (const rstl::ncrc_ptr< CGroupDataBag >* parent = loaded.GetDataById(*parentId)) {
        bag->SetParent(*parent);
      } else {
        loaded.AddFix(*id, *parentId);
      }
    }
  }
  for (int i = count; i != 0; --i) {
    if (in.ReadBool()) {
      const ushort index = in.ReadUInt16();
      bag->SetInput(index, mInputs[index]->LoadInstance(in));
    }
  }
  if (id.valid()) {
    bag->SetId(*id);
  }
  return bag;
}

bool CGroupDataDescr::AddInput(CDataInputDescr* input) {
  const int index = input->GetIndex();
  if (mInputs.size() <= index) {
    mInputs.resize(ulong(index) + 1);
  }
  mInputs[index] = input;
  return true;
}

bool CGroupDataDescr::LoadIntoDefinition(CDataStream& in, CDataStream& data) {
  const int count = in.ReadInt32();
  mInputs.reserve(count);
  for (int i = 0; i < count; ++i) {
    const int index = in.ReadInt32();
    in.ReadInt32();
    const CStringHashedCase name(in.ReadString());
    const CDataClass* type = in.ReadClass();
    const bool leaveEmpty = in.ReadBool();
    in.ReadBool();
    const bool optional = in.ReadBool();
    CDataBag* value = nullptr;
    if (optional && in.ReadBool()) {
      in.ReadInt32();
      data.SetPosition(in.ReadInt32());
      value = data.ReadDescr()->LoadInstance(&name, data);
    }
    AddInput(NEW CDataInputDescr(index, name, type, value, optional, leaveEmpty));
  }
  return true;
}

bool CGroupDataDescr::ConstructElements(CGroupDataBag& bag) const {
  for (int i = 0; i < mInputs.size(); ++i) {
    const CDataInputDescr* input = mInputs[i];
    bag.SetInput(i, input->IsLeftEmpty() ? nullptr : input->CreateInstance());
  }
  return true;
}

void CGroupDataDescr::Uninitialize(CDataBagManager*) const { delete this; }

CEvalDataDescription::CEvalDataDescription(const CGuid& id, const CStringHashedCase& name,
                                           const CDataClass* type)
: CGroupDataDescr(id, name, type), mDefault(nullptr) {}

CEvalDataDescription::~CEvalDataDescription() {
  delete __atomic_exchange_n(&mDefault, nullptr, __ATOMIC_ACQ_REL);
}

CEvalDataDescription* CEvalDataDescription::LoadDefinition(const CGuid& id,
                                                           const CStringHashedCase& name,
                                                           CDataStream& in, CDataStream& data) {
  const CDataClass* type = in.ReadClass();
  CEvalDataDescription* descr = NEW CEvalDataDescription(id, name, type);
  descr->LoadIntoDefinition(in, data);
  return descr;
}

CDataBag* CEvalDataDescription::GetDefault() const {
  if (!mDefault) {
    mDefault = CreateInstance(&CDataBagValues::sDefaultStr, true);
  }
  return mDefault;
}

CDataBag* CEvalDataDescription::CreateInstance(const CStringHashedCase* name,
                                               bool construct) const {
  CEvalDataBag* bag = NEW CEvalDataBag(name ? *name : mName, this);
  if (construct) {
    ConstructElements(*bag);
  }
  return bag;
}

CSystemDataDescription::CSystemDataDescription(const CGuid& id, const CStringHashedCase& name,
                                               const CDataClass* type)
: CGroupDataDescr(id, name, type), mDefault(nullptr) {}

CSystemDataDescription::~CSystemDataDescription() {
  delete __atomic_exchange_n(&mDefault, nullptr, __ATOMIC_ACQ_REL);
}

CSystemDataDescription* CSystemDataDescription::LoadDefinition(const CGuid& id,
                                                               const CStringHashedCase& name,
                                                               CDataStream& in,
                                                               CDataStream& data) {
  const CDataClass* type = in.ReadClass();
  CSystemDataDescription* descr = NEW CSystemDataDescription(id, name, type);
  descr->LoadIntoDefinition(in, data);
  return descr;
}

CDataBag* CSystemDataDescription::GetDefault() const {
  if (!mDefault) {
    mDefault = CreateInstance(&CDataBagValues::sDefaultStr, true);
  }
  return mDefault;
}

CDataBag* CSystemDataDescription::CreateInstance(const CStringHashedCase* name,
                                                 bool construct) const {
  CSystemDataBag* bag = NEW CSystemDataBag(name ? *name : mName, this);
  if (construct) {
    ConstructElements(*bag);
  }
  return bag;
}
