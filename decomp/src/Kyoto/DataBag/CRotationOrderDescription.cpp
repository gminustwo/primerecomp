#define MPR_GUID_TEXT
#include "Kyoto/DataBag/CRotationOrderDescription.hpp"

#include "Kyoto/DataBag/CDataBagManager.hpp"
#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "rstl/new.hpp"

const CDataClass* CRotationOrderDataClass::sInstance;
const CGuid CRotationOrderDataClass::skDescrTypeId =
    CGuid(0xe1c5af39, 0x3e8d, 0x4019, 0xae, 0x52, 0x0f, 0x8b, 0x72, 0x0d, 0x80, 0x0a);
const CDataDescr* CRotationOrderDescription::sInstance;

CRotationOrderDataClass::CRotationOrderDataClass()
: CDataClass(skDescrTypeId, CDataBagValues::sRotationOrderStr) {}

CRotationOrderDataClass::~CRotationOrderDataClass() {}

CDataClass* CRotationOrderDataClass::Initialize(CDataBagManager* manager) {
  CDataClass* type = NEW CRotationOrderDataClass;
  sInstance = type;
  if (manager) {
    manager->AddClass(type);
  }
  return type;
}

void CRotationOrderDataClass::Uninitialize(CDataBagManager*) const {
  sInstance = nullptr;
  delete this;
}

CRotationOrderDescription::CRotationOrderDescription()
: CEnumValueDescription(CRotationOrderDataClass::sInstance, false) {
  mNames.reserve(6);
  mIds.reserve(6);
  mNames.push_back(CDataBagValues::skRotOrder_ZYX_Str);
  mIds.push_back(CGuid::FromString(rstl::string_l("81D24126-77A5-45DE-BECF-37EEB5F2AE01")));
  mNames.push_back(CDataBagValues::skRotOrder_XYZ_Str);
  mIds.push_back(CGuid::FromString(rstl::string_l("4FB888AC-4B6A-423E-B64A-6CABD073CF38")));
  mNames.push_back(CDataBagValues::skRotOrder_XZY_Str);
  mIds.push_back(CGuid::FromString(rstl::string_l("ECD7542B-B1FE-4CE6-8BE0-D4ADEC67DDFE")));
  mNames.push_back(CDataBagValues::skRotOrder_YXZ_Str);
  mIds.push_back(CGuid::FromString(rstl::string_l("E250460F-B6E7-4A31-8183-6156A2EA0608")));
  mNames.push_back(CDataBagValues::skRotOrder_YZX_Str);
  mIds.push_back(CGuid::FromString(rstl::string_l("059DAD5B-4427-4F8F-8049-16FFFD602D84")));
  mNames.push_back(CDataBagValues::skRotOrder_ZXY_Str);
  mIds.push_back(CGuid::FromString(rstl::string_l("FA302CC8-D54F-4A69-AA0E-393D113D32EF")));
  mDefault = NEW CEnumDataValue(CDataBagValues::sDefaultStr, this, 0, mIds[0]);
}

CRotationOrderDescription::~CRotationOrderDescription() {}

const CDataDescr* CRotationOrderDescription::Initialize(CDataBagManager* manager) {
  CDataClass* type = CRotationOrderDataClass::Initialize(manager);
  sInstance = NEW CRotationOrderDescription;
  type->SetDefaultDescription(sInstance);
  if (manager) {
    manager->AddDescription(sInstance);
  }
  return sInstance;
}

void CRotationOrderDescription::Uninitialize(CDataBagManager*) const { delete this; }
