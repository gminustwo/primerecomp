#include "Kyoto/DataBag/CDataClass.hpp"

#include "Kyoto/DataBag/CDataBagManager.hpp"
#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "Kyoto/DataBag/CDataDescr.hpp"
#include "rstl/new.hpp"

const CDataClass* CBoolDataClass::sInstance;
const CDataClass* CInt32DataClass::sInstance;
const CDataClass* CReal32DataClass::sInstance;
const CDataClass* CReal64DataClass::sInstance;
const CDataClass* CGuidDataClass::sInstance;
const CDataClass* CDataEnumDataClass::sInstance;
const CDataClass* CStringDataClass::sInstance;
const CDataClass* CSplineDataClass::sInstance;
const CDataClass* CVector2DataClass::sInstance;
const CDataClass* CVector3DataClass::sInstance;
const CDataClass* CVector3dDataClass::sInstance;
const CDataClass* CQuaternionDataClass::sInstance;
const CDataClass* CQuaterniondDataClass::sInstance;
const CDataClass* CTransformDataClass::sInstance;
const CDataClass* CCoordsDataClass::sInstance;
const CDataClass* CAssetDataClass::sInstance;
const CDataClass* CResourceDataClass::sInstance;
const CDataClass* CDataListClass::sInstance;

const CGuid CBoolDataClass::skClassId =
    CGuid(0xaf5aacde, 0xcc4f, 0x4ac7, 0xaf, 0xe0, 0x97, 0x38, 0x96, 0x49, 0xbd, 0x35);
const CGuid CInt32DataClass::skClassId =
    CGuid(0x5fb5022b, 0x5b3b, 0x42c2, 0xb0, 0x81, 0xdc, 0x8e, 0x56, 0xda, 0xd7, 0x0e);
const CGuid CReal32DataClass::skClassId =
    CGuid(0x2379ecbd, 0x88a4, 0x4a4a, 0xb2, 0x19, 0xf8, 0x71, 0xa0, 0x16, 0xa9, 0x5c);
const CGuid CReal64DataClass::skClassId =
    CGuid(0xb0b38563, 0x2e06, 0x4cf8, 0x95, 0xd6, 0x09, 0x39, 0x24, 0x08, 0x00, 0x21);
const CGuid CGuidDataClass::skClassId =
    CGuid(0x4492c2ba, 0xd160, 0x4ad0, 0xbe, 0xd3, 0xd0, 0xd4, 0xb4, 0x79, 0xfd, 0x01);
const CGuid CDataEnumDataClass::skClassId =
    CGuid(0x71e0f307, 0x1d19, 0x4a43, 0xb1, 0x0f, 0xe3, 0x17, 0xac, 0x9e, 0xd8, 0x24);
const CGuid CStringDataClass::skClassId =
    CGuid(0xc90d2771, 0x4bc4, 0x46d4, 0x99, 0x0d, 0x26, 0x18, 0x7c, 0xc6, 0x5e, 0x70);
const CGuid CSplineDataClass::skClassId =
    CGuid(0x8cbb7935, 0x9bf8, 0x4f12, 0xb3, 0xab, 0x23, 0xc3, 0x4e, 0x28, 0x5a, 0x58);
const CGuid CVector2DataClass::skClassId =
    CGuid(0x945c3ae7, 0x0ec3, 0x48fd, 0x9e, 0x83, 0x25, 0x79, 0x1e, 0x0a, 0x39, 0x5f);
const CGuid CVector3DataClass::skClassId =
    CGuid(0xf3f38b2b, 0xae27, 0x459a, 0x9d, 0xea, 0x53, 0x09, 0x65, 0x32, 0xef, 0xbd);
const CGuid CVector3dDataClass::skClassId =
    CGuid(0x3d6889d1, 0xbc88, 0x45a6, 0xad, 0x13, 0xa2, 0xd3, 0x1c, 0x1b, 0xf0, 0xbf);
const CGuid CQuaternionDataClass::skClassId =
    CGuid(0xac17a072, 0xd150, 0x4e56, 0x87, 0xb0, 0x18, 0x37, 0x5e, 0xdc, 0x97, 0x7a);
const CGuid CQuaterniondDataClass::skClassId =
    CGuid(0x97706c53, 0x6847, 0x4839, 0x8e, 0x3b, 0x82, 0xde, 0xbf, 0x4f, 0x6f, 0xa3);
const CGuid CTransformDataClass::skClassId =
    CGuid(0x2ef10c7f, 0xdab4, 0x45d6, 0xac, 0x83, 0x5d, 0x90, 0x20, 0xc5, 0x97, 0x0d);
const CGuid CCoordsDataClass::skClassId =
    CGuid(0x4376c507, 0x054d, 0x444b, 0x95, 0x44, 0x3f, 0xcd, 0xd9, 0xb0, 0xb8, 0x76);
const CGuid CAssetDataClass::skClassId =
    CGuid(0x9beeccd4, 0x5f4a, 0x498d, 0xa4, 0x84, 0x07, 0x19, 0x8f, 0xdf, 0x79, 0x2d);
const CGuid CResourceDataClass::skClassId =
    CGuid(0x89633ebe, 0x1bb1, 0x48d3, 0xbe, 0x26, 0x9a, 0xa5, 0x19, 0x36, 0x7c, 0x1f);
const CGuid CDataListClass::skClassId =
    CGuid(0x3d8fafec, 0x86d5, 0x4d25, 0x95, 0x34, 0xe5, 0x6b, 0x1c, 0xd3, 0x17, 0x4d);

CDataClass::CDataClass(const CGuid& id, const CStringHashedCase& name)
: mName(name), mId(id), mParent(nullptr), mDefault(nullptr) {}

CDataClass::~CDataClass() {}

void CDataClass::SetDefaultDescription(const CDataDescr* descr) { mDefault = descr; }

void CDataClass::SetParentClass(const CDataClass* parent) { mParent = parent; }

const CDataClass* CDataClass::FindClass(const CGuid& id) const {
  for (const CDataClass* type = this; type; type = type->mParent) {
    if (type->mId == id) {
      return type;
    }
  }
  return nullptr;
}

CDataClassGeneric::CDataClassGeneric(const CGuid& id, const CStringHashedCase& name)
: CDataClass(id, name) {}

CDataClassGeneric::~CDataClassGeneric() {}

void CDataClassGeneric::Uninitialize(CDataBagManager*) const { delete this; }

CBoolDataClass::CBoolDataClass() : CDataClass(skClassId, CDataBagValues::sBoolTypeStr) {}

CBoolDataClass::~CBoolDataClass() {}

CDataClass* CBoolDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CBoolDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CBoolValueDescription::Initialize(manager));
  return type;
}

void CBoolDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CInt32DataClass::CInt32DataClass() : CDataClass(skClassId, CDataBagValues::sInt32TypeStr) {}

CInt32DataClass::~CInt32DataClass() {}

CDataClass* CInt32DataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CInt32DataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CInt32ValueDescription::Initialize(manager));
  return type;
}

void CInt32DataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CReal32DataClass::CReal32DataClass() : CDataClass(skClassId, CDataBagValues::sReal32TypeStr) {}

CReal32DataClass::~CReal32DataClass() {}

CDataClass* CReal32DataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CReal32DataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CReal32ValueDescription::Initialize(manager));
  return type;
}

void CReal32DataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CReal64DataClass::CReal64DataClass() : CDataClass(skClassId, CDataBagValues::sReal64TypeStr) {}

CReal64DataClass::~CReal64DataClass() {}

CDataClass* CReal64DataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CReal64DataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CReal64ValueDescription::Initialize(manager));
  return type;
}

void CReal64DataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CGuidDataClass::CGuidDataClass() : CDataClass(skClassId, CDataBagValues::sGuidTypeStr) {}

CGuidDataClass::~CGuidDataClass() {}

CDataClass* CGuidDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CGuidDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CGuidValueDescription::Initialize(manager));
  return type;
}

void CGuidDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CDataEnumDataClass::CDataEnumDataClass() : CDataClass(skClassId, CDataBagValues::sGuidTypeStr) {}

CDataEnumDataClass::~CDataEnumDataClass() {}

CDataClass* CDataEnumDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CDataEnumDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CDataEnumValueDescription::Initialize(manager));
  return type;
}

void CDataEnumDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CStringDataClass::CStringDataClass() : CDataClass(skClassId, CDataBagValues::sStringTypeStr) {}

CStringDataClass::~CStringDataClass() {}

CDataClass* CStringDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CStringDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CStringValueDescription::Initialize(manager));
  return type;
}

void CStringDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CSplineDataClass::CSplineDataClass(const CDataClass* parent) : CDataClass(skClassId, CDataBagValues::sSplineTypeStr) {
  SetParentClass(parent);
}

CSplineDataClass::~CSplineDataClass() {}

CDataClass* CSplineDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type =
      NEW CSplineDataClass(manager->GetClassPtrByName(CDataBagValues::sStringTypeStr));
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CSplineValueDescription::Initialize(manager));
  return type;
}

void CSplineDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CVector2DataClass::CVector2DataClass() : CDataClass(skClassId, CDataBagValues::sVector2fTypeStr) {}

CVector2DataClass::~CVector2DataClass() {}

CDataClass* CVector2DataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CVector2DataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CVector2ValueDescription::Initialize(manager));
  return type;
}

void CVector2DataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CVector3DataClass::CVector3DataClass() : CDataClass(skClassId, CDataBagValues::sVector3fTypeStr) {}

CVector3DataClass::~CVector3DataClass() {}

CDataClass* CVector3DataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CVector3DataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CVector3ValueDescription::Initialize(manager));
  return type;
}

void CVector3DataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CVector3dDataClass::CVector3dDataClass() : CDataClass(skClassId, CDataBagValues::sVector3dTypeStr) {}

CVector3dDataClass::~CVector3dDataClass() {}

CDataClass* CVector3dDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CVector3dDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CVector3dValueDescription::Initialize(manager));
  return type;
}

void CVector3dDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CQuaternionDataClass::CQuaternionDataClass() : CDataClass(skClassId, CDataBagValues::sQuaternionfTypeStr) {}

CQuaternionDataClass::~CQuaternionDataClass() {}

CDataClass* CQuaternionDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CQuaternionDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CQuaternionValueDescription::Initialize(manager));
  return type;
}

void CQuaternionDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CQuaterniondDataClass::CQuaterniondDataClass() : CDataClass(skClassId, CDataBagValues::sQuaterniondTypeStr) {}

CQuaterniondDataClass::~CQuaterniondDataClass() {}

CDataClass* CQuaterniondDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CQuaterniondDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CQuaterniondValueDescription::Initialize(manager));
  return type;
}

void CQuaterniondDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CTransformDataClass::CTransformDataClass() : CDataClass(skClassId, CDataBagValues::sTransform4fTypeStr) {}

CTransformDataClass::~CTransformDataClass() {}

CDataClass* CTransformDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CTransformDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CTransformValueDescription::Initialize(manager));
  return type;
}

void CTransformDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CCoordsDataClass::CCoordsDataClass() : CDataClass(skClassId, CDataBagValues::sCoordsTypeStr) {}

CCoordsDataClass::~CCoordsDataClass() {}

CDataClass* CCoordsDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CCoordsDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CCoordsValueDescription::Initialize(manager));
  return type;
}

void CCoordsDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CAssetDataClass::CAssetDataClass() : CDataClass(skClassId, CDataBagValues::sAssetTypeStr) {}

CAssetDataClass::~CAssetDataClass() {}

CDataClass* CAssetDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CAssetDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CAssetValueDescription::Initialize(manager));
  return type;
}

void CAssetDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CResourceDataClass::CResourceDataClass() : CDataClass(skClassId, CDataBagValues::sResourceTypeStr) {}

CResourceDataClass::~CResourceDataClass() {}

CDataClass* CResourceDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CResourceDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CResourceValueDescription::Initialize(manager));
  CResourceSetEvalDescription::Initialize(manager);
  return type;
}

void CResourceDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CDataListClass::CDataListClass() : CDataClass(skClassId, CDataBagValues::sListTypeStr) {}

CDataListClass::~CDataListClass() {}

CDataClass* CDataListClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CDataListClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  type->SetDefaultDescription(CDataListDescription::Initialize(manager));
  return type;
}

void CDataListClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}
