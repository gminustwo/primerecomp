#include "Kyoto/DataBag/CDataDescr.hpp"

#include "Kyoto/DataBag/CDataBag.hpp"
#include "Kyoto/DataBag/CDataBagManager.hpp"
#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/new.hpp"

const CDataDescr* CDataListDescription::sInstance;
const CDataDescr* CInt32ValueDescription::sInstance;
const CDataDescr* CSplineValueDescription::sInstance;
const CDataDescr* CStringValueDescription::sInstance;
const CDataDescr* CDataEnumValueDescription::sInstance;
const CDataDescr* CBoolValueDescription::sInstance;
const CDataDescr* CGuidValueDescription::sInstance;
const CDataDescr* CAssetValueDescription::sInstance;
const CDataDescr* CCoordsValueDescription::sInstance;
const CDataDescr* CReal32ValueDescription::sInstance;
const CDataDescr* CReal64ValueDescription::sInstance;
const CDataDescr* CVector2ValueDescription::sInstance;
const CDataDescr* CVector3ValueDescription::sInstance;
const CDataDescr* CVector3dValueDescription::sInstance;
const CDataDescr* CResourceValueDescription::sInstance;
const CDataDescr* CResourceSetEvalDescription::sInstance;
const CDataDescr* CTransformValueDescription::sInstance;
const CDataDescr* CQuaternionValueDescription::sInstance;
const CDataDescr* CQuaterniondValueDescription::sInstance;

const CGuid CDataListDescription::skDescrTypeId =
    CGuid(0x99191dd6, 0x2a3d, 0x49f9, 0x8a, 0x9a, 0x77, 0x41, 0x13, 0x24, 0xd4, 0x20);
const CGuid CInt32ValueDescription::skDescrTypeId =
    CGuid(0x05a955e6, 0xa69f, 0x46c1, 0x9f, 0x75, 0xd9, 0xb1, 0xe6, 0x2b, 0x7e, 0xd6);
const CGuid CSplineValueDescription::skDescrTypeId =
    CGuid(0xfde6493a, 0x8cc4, 0x48e6, 0x8d, 0x69, 0x15, 0xfe, 0x85, 0x74, 0xf6, 0xeb);
const CGuid CStringValueDescription::skDescrTypeId =
    CGuid(0x699d46d9, 0xea48, 0x46a4, 0xb3, 0xde, 0x5c, 0x78, 0x8a, 0x70, 0x94, 0xe7);
const CGuid CDataEnumValueDescription::skDescrTypeId =
    CGuid(0x71e0f307, 0x1d19, 0x4a43, 0xb1, 0x0f, 0xe3, 0x17, 0xac, 0x9e, 0xd8, 0x24);
const CGuid CBoolValueDescription::skDescrTypeId =
    CGuid(0x157bd431, 0x6494, 0x48f3, 0xa0, 0xf5, 0x37, 0xdc, 0x08, 0xdc, 0x0e, 0xd5);
const CGuid CGuidValueDescription::skDescrTypeId =
    CGuid(0xa1c91e78, 0xbf14, 0x41af, 0xa8, 0x12, 0x12, 0x5e, 0x07, 0xda, 0x45, 0x75);
const CGuid CAssetValueDescription::skDescrTypeId =
    CGuid(0x62c6c801, 0x2373, 0x4b3b, 0x99, 0x51, 0x12, 0x06, 0x40, 0x70, 0x36, 0xb9);
const CGuid CCoordsValueDescription::skDescrTypeId =
    CGuid(0xc850e230, 0xb6ee, 0x45eb, 0xb0, 0xdd, 0x7a, 0xfc, 0xf3, 0x99, 0x34, 0x0c);
const CGuid CReal32ValueDescription::skDescrTypeId =
    CGuid(0xdb17e592, 0xc415, 0x4bb7, 0x96, 0xf7, 0x25, 0xb2, 0x23, 0x1b, 0x25, 0x89);
const CGuid CReal64ValueDescription::skDescrTypeId =
    CGuid(0x1295ebbb, 0x059d, 0x4166, 0x82, 0x76, 0x6a, 0xf9, 0xaf, 0x6b, 0x1c, 0x1b);
const CGuid CVector2ValueDescription::skDescrTypeId =
    CGuid(0x1a459dc6, 0x121d, 0x4146, 0x95, 0x48, 0x31, 0x56, 0xd7, 0x85, 0xf6, 0xb9);
const CGuid CVector3ValueDescription::skDescrTypeId =
    CGuid(0x23ae4317, 0x93b6, 0x4066, 0xa8, 0x45, 0x1e, 0x07, 0x83, 0xe8, 0x39, 0xf6);
const CGuid CVector3dValueDescription::skDescrTypeId =
    CGuid(0x5a7230c8, 0xd702, 0x4852, 0xa3, 0x6b, 0x65, 0x29, 0x8a, 0x32, 0x84, 0x2d);
const CGuid CResourceValueDescription::skDescrTypeId =
    CGuid(0x14e7e936, 0x0ff6, 0x4822, 0xb4, 0x2c, 0xf2, 0xef, 0x81, 0xc7, 0x34, 0x76);
const CGuid CResourceSetEvalDescription::skDescrTypeId =
    CGuid(0x23e6f0a5, 0x20d9, 0x49e8, 0x8a, 0x45, 0xa2, 0x9d, 0xc6, 0x73, 0xe6, 0xea);
const CGuid CTransformValueDescription::skDescrTypeId =
    CGuid(0x96b6cdb3, 0x377e, 0x48f4, 0x8a, 0xd0, 0xba, 0x54, 0x6a, 0x04, 0x7d, 0x1a);
const CGuid CQuaternionValueDescription::skDescrTypeId =
    CGuid(0xeb842210, 0x7162, 0x4fe8, 0x9b, 0x41, 0x2c, 0x72, 0x3e, 0x40, 0x7a, 0xf1);
const CGuid CQuaterniondValueDescription::skDescrTypeId =
    CGuid(0x4dbf3a9e, 0x57b5, 0x49cc, 0xa0, 0xac, 0x79, 0x8b, 0x9a, 0x34, 0x0f, 0x19);
const CStringHashedCase CResourceSetEvalDescription::skDescrName =
    string_hashed_case_l("ResourceSetEval");

CDataDescr::CDataDescr(const CGuid& id, const CDataClass* type)
: mClass(type), mName(type->GetName()), mIsGroup(false), mIsEnum(false), mId(id) {}

CDataDescr::CDataDescr(const CGuid& id, const CStringHashedCase& name, const CDataClass* type)
: mClass(type), mName(name), mIsGroup(false), mIsEnum(false), mId(id) {}

CDataDescr::~CDataDescr() {}

// What every piece of data starts with. The names are guesses.
struct SInstanceHeader {
  inline SInstanceHeader(CDataStream& in) : mName(in.ReadString()), mId(in.ReadGuidOptional()) {}
  inline CDataBag* Finish(CDataBag* bag) const {
    if (mId.valid()) {
      bag->SetId(*mId);
    }
    return bag;
  }

  CStringHashedCase mName;
  rstl::optional_object< CGuid > mId;
};

CDataListDescription::CDataListDescription() : CDataDescr(skDescrTypeId, CDataListClass::sInstance) {}

CDataListDescription::~CDataListDescription() {}

const CDataDescr* CDataListDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CDataListDescription;
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CDataListDescription::GetDefault() const { return nullptr; }

CDataBag* CDataListDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const CGuid typeId = in.ReadGuid();
  const CDataClass* type = in.ResolveManagerPtr()->GetClassPtrById(typeId);
  const SInstanceHeader header(in);
  const int count = in.ReadInt32();
  CDataListBag* list = NEW CDataListBag(name ? *name : header.mName, type);
  header.Finish(list);
  list->Reserve(count);
  for (int i = 0; i < count; ++i) {
    list->Add(in.ReadBool() ? in.ReadDataBag(nullptr) : nullptr);
  }
  return list;
}

CDataBag* CDataListDescription::CreateInstance(const CStringHashedCase*, bool) const { return nullptr; }

void CDataListDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
}

CInt32ValueDescription::CInt32ValueDescription() : CDataDescr(skDescrTypeId, CInt32DataClass::sInstance) {}

CInt32ValueDescription::~CInt32ValueDescription() {}

const CDataDescr* CInt32ValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CInt32ValueDescription;
  CInt32Value::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CInt32ValueDescription::GetDefault() const { return CInt32Value::sDefault; }

CDataBag* CInt32ValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CInt32Value(name ? *name : header.mName, in.ReadInt32()));
}

CDataBag* CInt32ValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CInt32Value(name ? *name : mName, 0);
}

void CInt32ValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CInt32Value::Uninitialize();
}

CSplineValueDescription::CSplineValueDescription() : CDataDescr(skDescrTypeId, CSplineDataClass::sInstance) {}

CSplineValueDescription::~CSplineValueDescription() {}

const CDataDescr* CSplineValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CSplineValueDescription;
  CSplineValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CSplineValueDescription::GetDefault() const { return CSplineValue::sDefault; }

CDataBag* CSplineValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CSplineValue(name ? *name : header.mName, in.ReadString()));
}

CDataBag* CSplineValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CSplineValue(name ? *name : mName, rstl::string());
}

void CSplineValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CSplineValue::Uninitialize();
}

CStringValueDescription::CStringValueDescription() : CDataDescr(skDescrTypeId, CStringDataClass::sInstance) {}

CStringValueDescription::~CStringValueDescription() {}

const CDataDescr* CStringValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CStringValueDescription;
  CStringValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CStringValueDescription::GetDefault() const { return CStringValue::sDefault; }

CDataBag* CStringValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CStringValue(name ? *name : header.mName, in.ReadString()));
}

CDataBag* CStringValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CStringValue(name ? *name : mName, rstl::string());
}

void CStringValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CStringValue::Uninitialize();
}

CDataEnumValueDescription::CDataEnumValueDescription() : CDataDescr(skDescrTypeId, CDataEnumDataClass::sInstance) {}

CDataEnumValueDescription::~CDataEnumValueDescription() {}

const CDataDescr* CDataEnumValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CDataEnumValueDescription;
  CDataBagEnumValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CDataEnumValueDescription::GetDefault() const { return CDataBagEnumValue::sDefault; }

CDataBag* CDataEnumValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  const CObjectId type(in.ReadGuid());
  const CGuid value = in.ReadGuid();
  const rstl::string text = in.ReadString();
  return header.Finish(
      NEW CDataBagEnumValue(name ? *name : header.mName, value, text, type));
}

CDataBag* CDataEnumValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return CDataBagEnumValue::sDefault->CreateInstance(name ? name : &mName);
}

void CDataEnumValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CDataBagEnumValue::Uninitialize();
}

CBoolValueDescription::CBoolValueDescription() : CDataDescr(skDescrTypeId, CBoolDataClass::sInstance) {}

CBoolValueDescription::~CBoolValueDescription() {}

const CDataDescr* CBoolValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CBoolValueDescription;
  CBoolValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CBoolValueDescription::GetDefault() const { return CBoolValue::sDefault; }

CDataBag* CBoolValueDescription::LoadInstance(const CStringHashedCase*, CDataStream& in) const {
  // The name isn't passed on.
  const SInstanceHeader header(in);
  return header.Finish(NEW CBoolValue(in.ReadBool()));
}

CDataBag* CBoolValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CBoolValue(name ? *name : mName, false);
}

void CBoolValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CBoolValue::Uninitialize();
}

CGuidValueDescription::CGuidValueDescription() : CDataDescr(skDescrTypeId, CGuidDataClass::sInstance) {}

CGuidValueDescription::~CGuidValueDescription() {}

const CDataDescr* CGuidValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CGuidValueDescription;
  CGuidValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CGuidValueDescription::GetDefault() const { return CGuidValue::sDefault; }

CDataBag* CGuidValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CGuidValue(name ? *name : header.mName, in.ReadGuid()));
}

CDataBag* CGuidValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CGuidValue(name ? *name : mName, CGuid());
}

void CGuidValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CGuidValue::Uninitialize();
}

CAssetValueDescription::CAssetValueDescription() : CDataDescr(skDescrTypeId, CAssetDataClass::sInstance) {}

CAssetValueDescription::~CAssetValueDescription() {}

const CDataDescr* CAssetValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CAssetValueDescription;
  CAssetValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CAssetValueDescription::GetDefault() const { return CAssetValue::sDefault; }

CDataBag* CAssetValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  const CStringHashedCase& used = name ? *name : header.mName;
  CDataBag* bag;
  if (in.ReadBool()) {
    const CGuid id = in.ReadGuid();
    const CFilePath path = in.ReadFilePath();
    bag = NEW CAssetValue(used, id, path);
  } else {
    bag = NEW CAssetValue(used);
  }
  return header.Finish(bag);
}

CDataBag* CAssetValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CAssetValue(name ? *name : mName);
}

void CAssetValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CAssetValue::Uninitialize();
}

CCoordsValueDescription::CCoordsValueDescription() : CDataDescr(skDescrTypeId, CCoordsDataClass::sInstance) {}

CCoordsValueDescription::~CCoordsValueDescription() {}

const CDataDescr* CCoordsValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CCoordsValueDescription;
  CCoordsValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CCoordsValueDescription::GetDefault() const { return CCoordsValue::sDefault; }

CDataBag* CCoordsValueDescription::LoadInstance(const CStringHashedCase*, CDataStream& in) const {
  // The name isn't passed on.
  const SInstanceHeader header(in);
  return header.Finish(NEW CCoordsValue(in.ReadCoords()));
}

CDataBag* CCoordsValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return CCoordsValue::sDefault->CreateInstance(name ? name : &mName);
}

void CCoordsValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CCoordsValue::Uninitialize();
}

CReal32ValueDescription::CReal32ValueDescription() : CDataDescr(skDescrTypeId, CReal32DataClass::sInstance) {}

CReal32ValueDescription::~CReal32ValueDescription() {}

const CDataDescr* CReal32ValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CReal32ValueDescription;
  CReal32Value::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CReal32ValueDescription::GetDefault() const { return CReal32Value::sDefault; }

CDataBag* CReal32ValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CReal32Value(name ? *name : header.mName, in.ReadReal32()));
}

CDataBag* CReal32ValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CReal32Value(name ? *name : mName, 0.0f);
}

void CReal32ValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CReal32Value::Uninitialize();
}

CReal64ValueDescription::CReal64ValueDescription() : CDataDescr(skDescrTypeId, CReal64DataClass::sInstance) {}

CReal64ValueDescription::~CReal64ValueDescription() {}

const CDataDescr* CReal64ValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CReal64ValueDescription;
  CReal64Value::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CReal64ValueDescription::GetDefault() const { return CReal64Value::sDefault; }

CDataBag* CReal64ValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CReal64Value(name ? *name : header.mName, in.ReadReal64()));
}

CDataBag* CReal64ValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CReal64Value(name ? *name : mName, 0.0);
}

void CReal64ValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CReal64Value::Uninitialize();
}

CVector2ValueDescription::CVector2ValueDescription() : CDataDescr(skDescrTypeId, CVector2DataClass::sInstance) {}

CVector2ValueDescription::~CVector2ValueDescription() {}

const CDataDescr* CVector2ValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CVector2ValueDescription;
  CVector2Value::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CVector2ValueDescription::GetDefault() const { return CVector2Value::sDefault; }

CDataBag* CVector2ValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CVector2Value(name ? *name : header.mName, in.ReadVector2f()));
}

CDataBag* CVector2ValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CVector2Value(name ? *name : mName, CVector2f(0.0f, 0.0f));
}

void CVector2ValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CVector2Value::Uninitialize();
}

CVector3ValueDescription::CVector3ValueDescription() : CDataDescr(skDescrTypeId, CVector3DataClass::sInstance) {}

CVector3ValueDescription::~CVector3ValueDescription() {}

const CDataDescr* CVector3ValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CVector3ValueDescription;
  CVector3Value::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CVector3ValueDescription::GetDefault() const { return CVector3Value::sDefault; }

CDataBag* CVector3ValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CVector3Value(name ? *name : header.mName, in.ReadVector3f()));
}

CDataBag* CVector3ValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CVector3Value(name ? *name : mName, CVector3f(0.0f, 0.0f, 0.0f));
}

void CVector3ValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CVector3Value::Uninitialize();
}

CVector3dValueDescription::CVector3dValueDescription() : CDataDescr(skDescrTypeId, CVector3dDataClass::sInstance) {}

CVector3dValueDescription::~CVector3dValueDescription() {}

const CDataDescr* CVector3dValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CVector3dValueDescription;
  CVector3dValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CVector3dValueDescription::GetDefault() const { return CVector3dValue::sDefault; }

CDataBag* CVector3dValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CVector3dValue(name ? *name : header.mName, in.ReadVector3d()));
}

CDataBag* CVector3dValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CVector3dValue(name ? *name : mName, CVector3d(0.0, 0.0, 0.0));
}

void CVector3dValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CVector3dValue::Uninitialize();
}

CResourceValueDescription::CResourceValueDescription() : CDataDescr(skDescrTypeId, CResourceDataClass::sInstance) {}

CResourceValueDescription::~CResourceValueDescription() {}

const CDataDescr* CResourceValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CResourceValueDescription;
  CResourceValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CResourceValueDescription::GetDefault() const { return CResourceValue::sDefault; }

CDataBag* CResourceValueDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  const CStringHashedCase& used = name ? *name : header.mName;
  CDataBag* bag;
  if (in.ReadBool()) {
    const CGuid id = in.ReadGuid();
    const uint type = in.ReadUint32();
    bag = NEW CResourceValue(used, id, type);
  } else {
    bag = NEW CResourceValue(used);
  }
  return header.Finish(bag);
}

CDataBag* CResourceValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CResourceValue(name ? *name : mName);
}

void CResourceValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CResourceValue::Uninitialize();
}

CResourceSetEvalDescription::CResourceSetEvalDescription() : CDataDescr(skDescrTypeId, skDescrName, CResourceDataClass::sInstance) {}

CResourceSetEvalDescription::~CResourceSetEvalDescription() {}

const CDataDescr* CResourceSetEvalDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CResourceSetEvalDescription;
  CResourceSetEval::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CResourceSetEvalDescription::GetDefault() const { return CResourceSetEval::sDefault; }

CDataBag* CResourceSetEvalDescription::LoadInstance(const CStringHashedCase* name, CDataStream& in) const {
  const SInstanceHeader header(in);
  return header.Finish(NEW CResourceSetEval(name ? *name : header.mName, in.ReadGuid()));
}

CDataBag* CResourceSetEvalDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CResourceSetEval(name ? *name : mName, CGuid());
}

void CResourceSetEvalDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CResourceSetEval::Uninitialize();
}

CTransformValueDescription::CTransformValueDescription() : CDataDescr(skDescrTypeId, CTransformDataClass::sInstance) {}

CTransformValueDescription::~CTransformValueDescription() {}

const CDataDescr* CTransformValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CTransformValueDescription;
  CTransformValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CTransformValueDescription::GetDefault() const { return CTransformValue::sDefault; }

CDataBag* CTransformValueDescription::LoadInstance(const CStringHashedCase*, CDataStream& in) const {
  // The name isn't passed on.
  const SInstanceHeader header(in);
  return header.Finish(NEW CTransformValue(in.ReadTransform4f()));
}

CDataBag* CTransformValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return CTransformValue::sDefault->CreateInstance(name ? name : &mName);
}

void CTransformValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CTransformValue::Uninitialize();
}

CQuaternionValueDescription::CQuaternionValueDescription() : CDataDescr(skDescrTypeId, CQuaternionDataClass::sInstance) {}

CQuaternionValueDescription::~CQuaternionValueDescription() {}

const CDataDescr* CQuaternionValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CQuaternionValueDescription;
  CQuaternionValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CQuaternionValueDescription::GetDefault() const { return CQuaternionValue::sDefault; }

CDataBag* CQuaternionValueDescription::LoadInstance(const CStringHashedCase*, CDataStream& in) const {
  // The name isn't passed on.
  const SInstanceHeader header(in);
  return header.Finish(NEW CQuaternionValue(in.ReadQuaternion()));
}

CDataBag* CQuaternionValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CQuaternionValue(name ? *name : mName, CQuaternion(1.0f, 0.0f, 0.0f, 0.0f));
}

void CQuaternionValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CQuaternionValue::Uninitialize();
}

CQuaterniondValueDescription::CQuaterniondValueDescription() : CDataDescr(skDescrTypeId, CQuaterniondDataClass::sInstance) {}

CQuaterniondValueDescription::~CQuaterniondValueDescription() {}

const CDataDescr* CQuaterniondValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CQuaterniondValueDescription;
  CQuaternionDValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CQuaterniondValueDescription::GetDefault() const { return CQuaternionDValue::sDefault; }

CDataBag* CQuaterniondValueDescription::LoadInstance(const CStringHashedCase*, CDataStream& in) const {
  // The name isn't passed on.
  const SInstanceHeader header(in);
  return header.Finish(NEW CQuaternionDValue(in.ReadQuaternionD()));
}

CDataBag* CQuaterniondValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return NEW CQuaternionDValue(name ? *name : mName, CQuaternionD::NoRotation());
}

void CQuaterniondValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CQuaternionDValue::Uninitialize();
}
