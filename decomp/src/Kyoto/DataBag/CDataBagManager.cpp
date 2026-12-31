#include "Kyoto/DataBag/CDataBagManager.hpp"

#include "Kyoto/DataBag/CCharFilterSet.hpp"
#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "Kyoto/DataBag/CEnumValueDescription.hpp"
#include "Kyoto/DataBag/CEulerValue.hpp"
#include "Kyoto/DataBag/CGroupDataBag.hpp"
#include "Kyoto/DataBag/CRotationOrderDescription.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/new.hpp"

static const CStringHashedCase skEnumStr = string_hashed_case_l("Enum");
static const CStringHashedCase skEvalStr = string_hashed_case_l("Eval");
static const CStringHashedCase skSystemStr = string_hashed_case_l("System");
static const CStringHashedCase skNativeStr = string_hashed_case_l("Native");
static const CStringHashedCase skCharacterFilterStr = string_hashed_case_l("CharacterFilter");

// Room for one more, by a quarter or 16 at a time.
template < typename T >
static inline void MakeRoom(rstl::vector< T >& items) {
  if (uint(items.capacity()) < uint(items.size() + 1)) {
    const int quarter = items.size() >> 2;
    items.reserve(ulong(long(items.capacity())) + ulong(uint(quarter > 16 ? quarter : 16)));
  }
}

CDataBagManager::CDataBagManager() : x0_(0), mMutex(CMutex::kR_Yes) {
  CBoolDataClass::Initialize(this);
  CInt32DataClass::Initialize(this);
  CReal32DataClass::Initialize(this);
  CReal64DataClass::Initialize(this);
  CGuidDataClass::Initialize(this);
  CDataEnumDataClass::Initialize(this);
  CVector2DataClass::Initialize(this);
  CVector3DataClass::Initialize(this);
  CVector3dDataClass::Initialize(this);
  CRotationOrderDescription::Initialize(this);
  CQuaternionDataClass::Initialize(this);
  CQuaterniondDataClass::Initialize(this);
  CEulerValueDescription::Initialize(this);
  CEulerdValueDescription::Initialize(this);
  CTransformDataClass::Initialize(this);
  CCoordsDataClass::Initialize(this);
  CStringDataClass::Initialize(this);
  CSplineDataClass::Initialize(this);
  CAssetDataClass::Initialize(this);
  CResourceDataClass::Initialize(this);
  CDataListClass::Initialize(this);
}

CDataBagManager::~CDataBagManager() {
  mMutex.Lock();
  for (int i = 0; i < mClasses.size(); ++i) {
    mClasses[i]->Uninitialize(this);
    mClasses[i] = nullptr;
  }
  for (int i = 0; i < mDescriptions.size(); ++i) {
    mDescriptions[i]->Uninitialize(this);
    mDescriptions[i] = nullptr;
  }
  mMutex.Unlock();
}

bool CDataBagManager::AddClass(const CDataClass* type) {
  mMutex.Lock();
  AddClass_Locked(type);
  mMutex.Unlock();
  return true;
}

bool CDataBagManager::AddClass_Locked(const CDataClass* type) {
  MakeRoom(mClasses);
  mClasses.push_back(type);
  return true;
}

bool CDataBagManager::AddDescription(const CDataDescr* descr) {
  mMutex.Lock();
  AddDescription_Locked(descr);
  mMutex.Unlock();
  return true;
}

bool CDataBagManager::AddDescription_Locked(const CDataDescr* descr) {
  MakeRoom(mDescriptions);
  mDescriptions.push_back(descr);
  return true;
}

const CDataClass* CDataBagManager::GetClassPtrById(const CGuid& id) const {
  mMutex.Lock();
  const CDataClass* type = GetClassPtrById_Locked(id);
  mMutex.Unlock();
  return type;
}

const CDataClass* CDataBagManager::GetClassPtrById_Locked(const CGuid& id) const {
  for (int i = 0; i < mClasses.size(); ++i) {
    if (mClasses[i]->GetId() == id) {
      return mClasses[i];
    }
  }
  return nullptr;
}

const CDataClass* CDataBagManager::GetClassPtrByName(const CStringHashedCase& name) const {
  mMutex.Lock();
  const CDataClass* type = nullptr;
  for (int i = 0; i < mClasses.size(); ++i) {
    if (mClasses[i]->GetName().GetHash() == name.GetHash()) {
      type = mClasses[i];
      break;
    }
  }
  mMutex.Unlock();
  return type;
}

const CDataDescr* CDataBagManager::GetDescriptionPtrByName(const CStringHashedCase& name) const {
  return GetDescriptionPtrByHash(name.GetHash());
}

const CDataDescr* CDataBagManager::GetDescriptionPtrByHash(uint hash) const {
  mMutex.Lock();
  const CDataDescr* descr = nullptr;
  for (int i = 0; i < mDescriptions.size(); ++i) {
    if (mDescriptions[i]->GetName().GetHash() == hash) {
      descr = mDescriptions[i];
      break;
    }
  }
  mMutex.Unlock();
  return descr;
}

const CDataDescr* CDataBagManager::GetDescriptionPtrById(const CGuid& id) const {
  mMutex.Lock();
  const CDataDescr* descr = GetDescriptionPtrById_Locked(id);
  mMutex.Unlock();
  return descr;
}

const CDataDescr* CDataBagManager::GetDescriptionPtrById_Locked(const CGuid& id) const {
  for (int i = 0; i < mDescriptions.size(); ++i) {
    if (mDescriptions[i]->GetId() == id) {
      return mDescriptions[i];
    }
  }
  return nullptr;
}

const CGroupDataDescr* CDataBagManager::GetGroupDescriptionPtrById(const CGuid& id) const {
  const CDataDescr* descr = GetDescriptionPtrById(id);
  return descr->IsGroup() ? static_cast< const CGroupDataDescr* >(descr) : nullptr;
}

const CGroupDataDescr*
CDataBagManager::GetGroupDescriptionPtrByName(const CStringHashedCase& name) const {
  const CDataDescr* descr = GetDescriptionPtrByName(name);
  return descr->IsGroup() ? static_cast< const CGroupDataDescr* >(descr) : nullptr;
}

bool CDataBagManager::UpdateClass_Locked(const CDataClass*) { return false; }

bool CDataBagManager::UpdateDescription_Locked(const CDataDescr* descr) {
  mMutex.Lock();
  bool updated = false;
  for (int i = 0; i < mDescriptions.size(); ++i) {
    const CDataDescr* old = mDescriptions[i];
    if (old->GetId() == descr->GetId()) {
      mDescriptions[i] = descr;
      MakeRoom(mOldDescriptions);
      mOldDescriptions.push_back(old);
      updated = true;
      break;
    }
  }
  if (!updated) {
    AddDescription_Locked(descr);
  }
  mMutex.Unlock();
  return updated;
}

const CDataDescr* CDataBagManager::LoadEvalDescription(const CGuid& id,
                                                       const CStringHashedCase& name,
                                                       CDataStream& in, CDataStream& data) {
  return AddOrUpdate(CEvalDataDescription::LoadDefinition(id, name, in, data));
}

const CDataDescr* CDataBagManager::LoadSystemDescription(const CGuid& id,
                                                         const CStringHashedCase& name,
                                                         CDataStream& in, CDataStream& data) {
  return AddOrUpdate(CSystemDataDescription::LoadDefinition(id, name, in, data));
}

const CDataDescr* CDataBagManager::LoadEnumDescription(const CGuid& id,
                                                       const CStringHashedCase& name,
                                                       CDataStream& in) {
  return AddOrUpdate(CEnumValueDescription::LoadDefinition(id, name, in));
}

const CDataDescr* CDataBagManager::LoadCharFilterEvalDescription(const CGuid& id,
                                                                 const CStringHashedCase& name,
                                                                 CDataStream& in) {
  return AddOrUpdate(CCharFilterEvalDescr::LoadDefinition(id, name, in));
}

const CDataDescr* CDataBagManager::LoadDescription_Locked(CDataStream& in, CDataStream& data) {
  const CGuid id = in.ReadGuid();
  const CStringHashedCase name(in.ReadString());
  const CStringHashedCase kind(in.ReadString());
  if (kind.GetHash() == skNativeStr.GetHash()) {
    return nullptr;
  }
  if (kind.GetHash() == skEnumStr.GetHash()) {
    return LoadEnumDescription(id, name, in);
  }
  if (kind.GetHash() == skEvalStr.GetHash()) {
    return LoadEvalDescription(id, name, in, data);
  }
  if (kind.GetHash() == skSystemStr.GetHash()) {
    return LoadSystemDescription(id, name, in, data);
  }
  if (kind.GetHash() == skCharacterFilterStr.GetHash()) {
    return LoadCharFilterEvalDescription(id, name, in);
  }
  return nullptr;
}

void CDataBagManager::LoadDescriptionStream(CDataStream& in, CDataStream& data) {
  mMutex.Lock();
  const int count = in.ReadInt32();
  CDataClass** added =
      static_cast< CDataClass** >(__builtin_alloca(ulong(count) * sizeof(CDataClass*)));
  CGuid* parents = static_cast< CGuid* >(__builtin_alloca(ulong(count) * sizeof(CGuid)));
  CGuid* defaults = static_cast< CGuid* >(__builtin_alloca(ulong(count) * sizeof(CGuid)));
  for (int i = 0; i < count; ++i) {
    added[i] = nullptr;
    const CGuid id = in.ReadGuid();
    const CStringHashedCase name(in.ReadString());

    CGuid parent = CGuid::skInvalidGuidBase;
    CStringHashedCase parentName; // isn't used
    if (in.ReadBool()) {
      parent = in.ReadGuid();
      parentName = CStringHashedCase(in.ReadString());
    }
    parents[i] = parent;

    CGuid descr = CGuid::skInvalidGuidBase;
    CStringHashedCase descrName; // isn't used
    const bool hasDefault = in.ReadBool();
    if (hasDefault) {
      descr = in.ReadGuid();
      descrName = CStringHashedCase(in.ReadString());
    }
    if (!GetClassPtrById_Locked(id)) {
      CDataClass* type = NEW CDataClassGeneric(id, name);
      AddClass_Locked(type);
      if (hasDefault) {
        added[i] = type;
      }
    }
    defaults[i] = descr;
  }

  for (int i = 0; i < count; ++i) {
    if (added[i] && !(parents[i] == CGuid())) {
      added[i]->SetParentClass(GetClassPtrById_Locked(parents[i]));
    }
  }
  for (int i = in.ReadInt32(); i > 0; --i) {
    LoadDescription_Locked(in, data);
  }
  for (int i = 0; i < count; ++i) {
    if (added[i] && !(defaults[i] == CGuid())) {
      added[i]->SetDefaultDescription(GetDescriptionPtrById_Locked(defaults[i]));
    }
  }
  mMutex.Unlock();
}
