#include "Kyoto/DataBag/CEulerValue.hpp"

#include "Kyoto/DataBag/CDataBagManager.hpp"
#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "Kyoto/DataBag/CEnumValueDescription.hpp"
#include "Kyoto/DataBag/CRotationEval.hpp"
#include "Kyoto/DataBag/CRotationOrderDescription.hpp"
#include "Kyoto/Math/CEulerAnglesD.hpp"
#include "rstl/new.hpp"

static const float skRadiansPerDegree = 0.017453292f;
static const double skRadiansPerDegreeD = 0.017453292519943295;

const CEvalDataDescription* CEulerValueDescription::sInstance;
const CGuid CEulerValueDescription::skDescrTypeId =
    CGuid(0xaa4cd316, 0x73fd, 0x4d4a, 0xa8, 0x45, 0x98, 0x00, 0xc1, 0x01, 0x52, 0xeb);
const CEvalDataDescription* CEulerdValueDescription::sInstance;
const CGuid CEulerdValueDescription::skDescrTypeId =
    CGuid(0x15266e51, 0x0830, 0x47db, 0x95, 0x73, 0xcf, 0x1b, 0x08, 0xc4, 0xa3, 0xe3);
CDataBag* CEulerValue::sDefault;
CDataBag* CEulerdValue::sDefault;

// An input that has a default of its own.
static inline CDataInputDescr* MakeInput(int index, const CStringHashedCase& name,
                                         const CDataDescr* descr) {
  return NEW CDataInputDescr(index, name, descr->GetClass(),
                             descr->GetDefault()->CreateInstance(&name), true, false);
}

static inline CQuaternion MakeRotation(const CDataBag* order, const CDataBag* angles) {
  const CVector3f& value = static_cast< const CVector3Value* >(angles)->GetValue();
  return CRotationEulerEval::FromEulerGeneric(
      ERotationOrder(static_cast< const CEnumDataValue* >(order)->GetValue()),
      value.GetX() * skRadiansPerDegree, value.GetY() * skRadiansPerDegree,
      value.GetZ() * skRadiansPerDegree);
}

static inline CQuaternionD MakeRotationD(const CDataBag* order, const CDataBag* angles) {
  const CVector3d& value = static_cast< const CVector3dValue* >(angles)->GetValue();
  return CEulerAnglesD(value.GetX() * skRadiansPerDegreeD, value.GetY() * skRadiansPerDegreeD,
                       value.GetZ() * skRadiansPerDegreeD,
                       EEulerRotOrder(static_cast< const CEnumDataValue* >(order)->GetValue()))
      .ToQuaternionD();
}

CEulerValueDescription::CEulerValueDescription()
: CEvalDataDescription(skDescrTypeId, CDataBagValues::sEulerStr, CQuaternionDataClass::sInstance) {
  mInputs.reserve(2);
  mInputs.push_back(
      MakeInput(0, CDataBagValues::sRotationOrderStr, CRotationOrderDescription::sInstance));
  mInputs.push_back(MakeInput(1, CDataBagValues::sAngleStr, CVector3ValueDescription::sInstance));
}

CEulerValueDescription::~CEulerValueDescription() {}

const CDataDescr* CEulerValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CEulerValueDescription;
  CEulerValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CEulerValueDescription::GetDefault() const { return CEulerValue::sDefault; }

CDataBag* CEulerValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return GetDefault()->CreateInstance(name ? name : &mName);
}

void CEulerValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CEulerValue::Uninitialize();
}

CEulerdValueDescription::CEulerdValueDescription()
: CEvalDataDescription(skDescrTypeId, CDataBagValues::sEulerdStr,
                       CQuaternionDataClass::sInstance) {
  mInputs.reserve(2);
  mInputs.push_back(
      MakeInput(0, CDataBagValues::sRotationOrderStr, CRotationOrderDescription::sInstance));
  mInputs.push_back(MakeInput(1, CDataBagValues::sAngleStr, CVector3dValueDescription::sInstance));
}

CEulerdValueDescription::~CEulerdValueDescription() {}

const CDataDescr* CEulerdValueDescription::Initialize(CDataBagManager* manager) {
  sInstance = NEW CEulerdValueDescription;
  CEulerdValue::Initialize();
  manager->AddDescription(sInstance);
  return sInstance;
}

CDataBag* CEulerdValueDescription::GetDefault() const { return CEulerdValue::sDefault; }

CDataBag* CEulerdValueDescription::CreateInstance(const CStringHashedCase* name, bool) const {
  return GetDefault()->CreateInstance(name ? name : &mName);
}

void CEulerdValueDescription::Uninitialize(CDataBagManager*) const {
  delete this;
  sInstance = nullptr;
  CEulerdValue::Uninitialize();
}

CEulerValue::CEulerValue(const CStringHashedCase& name, CEnumDataValue* order,
                         CVector3Value* angles)
: CEvalDataBag(name, CEulerValueDescription::sInstance) {
  CGroupDataBag::SetInput(0, order);
  CGroupDataBag::SetInput(1, angles);
  mRotation = MakeRotation(order, angles);
}

CEulerValue::~CEulerValue() {}

CDataBag* CEulerValue::Initialize() {
  CDataBag* order = CRotationOrderDescription::sInstance->CreateInstance(
      &CDataBagValues::sRotationOrderStr, true);
  CDataBag* angles = CVector3Value::sDefault->CreateInstance(&CDataBagValues::sAngleStr);
  sDefault = NEW CEulerValue(CDataBagValues::sDefaultStr, static_cast< CEnumDataValue* >(order),
                             static_cast< CVector3Value* >(angles));
  return sDefault;
}

void CEulerValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CEulerValue::CreateInstance(const CStringHashedCase* name) const {
  CDataBag* order = mInputs[0]->CreateInstance(nullptr);
  CDataBag* angles = mInputs[1]->CreateInstance(nullptr);
  return NEW CEulerValue(name ? *name : mName, static_cast< CEnumDataValue* >(order),
                         static_cast< CVector3Value* >(angles));
}

void CEulerValue::SetInput(int i, CDataBag* value) {
  CGroupDataBag::SetInput(i, value);
  mRotation = MakeRotation(mInputs[0], mInputs[1]);
}

bool CEulerValue::IsEquivalent(const CDataBag& other) const {
  if (mDescr != other.GetDescription()) {
    return false;
  }
  const CEulerValue& euler = static_cast< const CEulerValue& >(other);
  return static_cast< const CEnumDataValue* >(mInputs[0])->GetValue() ==
             static_cast< const CEnumDataValue* >(euler.mInputs[0])->GetValue() &&
         static_cast< const CVector3Value* >(mInputs[1])->GetValue() ==
             static_cast< const CVector3Value* >(euler.mInputs[1])->GetValue();
}

CEulerdValue::CEulerdValue(const CStringHashedCase& name, CEnumDataValue* order,
                           CVector3dValue* angles)
: CEvalDataBag(name, CEulerdValueDescription::sInstance) {
  CGroupDataBag::SetInput(0, order);
  CGroupDataBag::SetInput(1, angles);
  mRotation = MakeRotationD(order, angles);
}

CEulerdValue::~CEulerdValue() {}

CDataBag* CEulerdValue::Initialize() {
  CDataBag* order = CRotationOrderDescription::sInstance->CreateInstance(
      &CDataBagValues::sRotationOrderStr, true);
  CDataBag* angles = CVector3dValue::sDefault->CreateInstance(&CDataBagValues::sAngleStr);
  sDefault = NEW CEulerdValue(CDataBagValues::sDefaultStr, static_cast< CEnumDataValue* >(order),
                              static_cast< CVector3dValue* >(angles));
  return sDefault;
}

void CEulerdValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CEulerdValue::CreateInstance(const CStringHashedCase* name) const {
  CDataBag* order = mInputs[0]->CreateInstance(nullptr);
  CDataBag* angles = mInputs[1]->CreateInstance(nullptr);
  return NEW CEulerdValue(name ? *name : mName, static_cast< CEnumDataValue* >(order),
                          static_cast< CVector3dValue* >(angles));
}

void CEulerdValue::SetInput(int i, CDataBag* value) {
  CGroupDataBag::SetInput(i, value);
  mRotation = MakeRotationD(mInputs[0], mInputs[1]);
}

bool CEulerdValue::IsEquivalent(const CDataBag& other) const {
  if (mDescr != other.GetDescription()) {
    return false;
  }
  const CEulerdValue& euler = static_cast< const CEulerdValue& >(other);
  return static_cast< const CEnumDataValue* >(mInputs[0])->GetValue() ==
             static_cast< const CEnumDataValue* >(euler.mInputs[0])->GetValue() &&
         !(static_cast< const CVector3dValue* >(mInputs[1])->GetValue() !=
           static_cast< const CVector3dValue* >(euler.mInputs[1])->GetValue());
}
