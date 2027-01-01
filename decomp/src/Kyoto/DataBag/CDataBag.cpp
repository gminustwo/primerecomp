#include "Kyoto/DataBag/CDataBag.hpp"

#include "Kyoto/DataBag/CDataBagValues.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/new.hpp"

CDataBag* CInt32Value::sDefault;
CDataBag* CBoolValue::sDefault;
CDataBag* CGuidValue::sDefault;
CDataBag* CCoordsValue::sDefault;
CDataBag* CReal32Value::sDefault;
CDataBag* CReal64Value::sDefault;
CDataBag* CVector2Value::sDefault;
CDataBag* CVector3Value::sDefault;
CDataBag* CVector3dValue::sDefault;
CDataBag* CTransformValue::sDefault;
CDataBag* CQuaternionValue::sDefault;
CDataBag* CQuaternionDValue::sDefault;
CDataBag* CStringValue::sDefault;
CDataBag* CSplineValue::sDefault;
CDataBag* CDataBagEnumValue::sDefault;
CDataBag* CAssetValue::sDefault;
CDataBag* CResourceValue::sDefault;
CDataBag* CResourceSetEval::sDefault;

CDataBag::CDataBag(const CStringHashedCase& name, const CDataDescr* descr)
: mDescr(descr), mName(name) {}

CDataBag::CDataBag(const CDataDescr* descr) : mDescr(descr) {}

CDataBag::~CDataBag() {}

const CDataBag* CDataBag::GetInheritance() const { return nullptr; }

bool CDataBag::IsEffectivelyEquivalent(const CDataBag& other) const { return IsEquivalent(other); }

const CBoolValue* CDataBag::AsBoolValue() const {
  return reinterpret_cast< const CBoolValue* >(this);
}

const CStringValue* CDataBag::AsStringValue() const {
  return mDescr == CSplineValueDescription::sInstance ||
                 mDescr == CStringValueDescription::sInstance
             ? reinterpret_cast< const CStringValue* >(this)
             : nullptr;
}

const CResourceValue* CDataBag::AsResourceValue() const {
  return reinterpret_cast< const CResourceValue* >(this);
}

const CResourceSetEval* CDataBag::AsResourceSetEval() const {
  return reinterpret_cast< const CResourceSetEval* >(this);
}

const CEnumDataValue* CDataBag::AsEnumValue() const {
  return mDescr->IsEnum()
             ? reinterpret_cast< const CEnumDataValue* >(this)
             : nullptr;
}

const CEnumDataValue* CDataBag::ReqEnumValue() const {
  return mDescr->IsEnum()
             ? reinterpret_cast< const CEnumDataValue* >(this)
             : nullptr;
}

const CDataBagEnumValue* CDataBag::AsDataEnumValue() const {
  return mDescr == CDataEnumValueDescription::sInstance
             ? reinterpret_cast< const CDataBagEnumValue* >(this)
             : nullptr;
}

const CDataBagEnumValue* CDataBag::ReqDataEnumValue() const {
  return mDescr == CDataEnumValueDescription::sInstance
             ? reinterpret_cast< const CDataBagEnumValue* >(this)
             : nullptr;
}

const CInt32Value* CDataBag::AsInt32Value() const {
  return mDescr == CInt32ValueDescription::sInstance
             ? reinterpret_cast< const CInt32Value* >(this)
             : nullptr;
}

const CInt32Value* CDataBag::ReqInt32Value() const {
  return mDescr == CInt32ValueDescription::sInstance
             ? reinterpret_cast< const CInt32Value* >(this)
             : nullptr;
}

const CReal32Value* CDataBag::AsReal32Value() const {
  return reinterpret_cast< const CReal32Value* >(this);
}

const CVector2Value* CDataBag::AsVector2fValue() const {
  return reinterpret_cast< const CVector2Value* >(this);
}

const CVector3Value* CDataBag::AsVector3fValue() const {
  return reinterpret_cast< const CVector3Value* >(this);
}

const CEulerValue* CDataBag::AsEulerValue() const {
  return reinterpret_cast< const CEulerValue* >(this);
}

const CGuidValue* CDataBag::AsGuidValue() const {
  return reinterpret_cast< const CGuidValue* >(this);
}

const CDataListBag* CDataBag::AsList() const {
  return mDescr == CDataListDescription::sInstance
             ? reinterpret_cast< const CDataListBag* >(this)
             : nullptr;
}

const CDataListBag* CDataBag::ReqAsList() const {
  return reinterpret_cast< const CDataListBag* >(this);
}

CInt32Value::CInt32Value(const CStringHashedCase& name, int value)
: CDataBag(name, CInt32ValueDescription::sInstance), mValue(value) {}

CInt32Value::CInt32Value(int value) : CDataBag(CInt32ValueDescription::sInstance), mValue(value) {}

CInt32Value::~CInt32Value() {}

CDataBag* CInt32Value::Initialize() {
  sDefault = NEW CInt32Value(0);
  return sDefault;
}

void CInt32Value::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CInt32Value::CreateInstance(const CStringHashedCase* name) const {
  return NEW CInt32Value(name ? *name : mDescr->GetName(), mValue);
}

bool CInt32Value::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CInt32Value& >(other).mValue;
}

CBoolValue::CBoolValue(const CStringHashedCase& name, bool value)
: CDataBag(name, CBoolValueDescription::sInstance), mValue(value) {}

CBoolValue::CBoolValue(bool value) : CDataBag(CBoolValueDescription::sInstance), mValue(value) {}

CBoolValue::~CBoolValue() {}

CDataBag* CBoolValue::Initialize() {
  sDefault = NEW CBoolValue(false);
  return sDefault;
}

void CBoolValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CBoolValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CBoolValue(name ? *name : mDescr->GetName(), mValue);
}

bool CBoolValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CBoolValue& >(other).mValue;
}

CGuidValue::CGuidValue(const CStringHashedCase& name, const CGuid& value)
: CDataBag(name, CGuidValueDescription::sInstance), mValue(value) {}

CGuidValue::CGuidValue(const CGuid& value) : CDataBag(CGuidValueDescription::sInstance), mValue(value) {}

CGuidValue::~CGuidValue() {}

CDataBag* CGuidValue::Initialize() {
  sDefault = NEW CGuidValue(CGuid());
  return sDefault;
}

void CGuidValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CGuidValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CGuidValue(name ? *name : mDescr->GetName(), mValue);
}

bool CGuidValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CGuidValue& >(other).mValue;
}

CCoordsValue::CCoordsValue(const CStringHashedCase& name, const CCoords& value)
: CDataBag(name, CCoordsValueDescription::sInstance), mValue(value) {}

CCoordsValue::CCoordsValue(const CCoords& value) : CDataBag(CCoordsValueDescription::sInstance), mValue(value) {}

CCoordsValue::~CCoordsValue() {}

CDataBag* CCoordsValue::Initialize() {
  sDefault = NEW CCoordsValue(CCoords::sIdentity);
  return sDefault;
}

void CCoordsValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CCoordsValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CCoordsValue(name ? *name : mName, mValue);
}

bool CCoordsValue::IsEquivalent(const CDataBag& other) const {
  if (mDescr != other.GetDescription()) {
    return false;
  }
  const CCoords& value = static_cast< const CCoordsValue& >(other).mValue;
  return mValue.mRotation == value.mRotation && mValue.mTranslation == value.mTranslation &&
         mValue.mScale == value.mScale;
}

CReal32Value::CReal32Value(const CStringHashedCase& name, float value)
: CDataBag(name, CReal32ValueDescription::sInstance), mValue(value) {}

CReal32Value::CReal32Value(float value) : CDataBag(CReal32ValueDescription::sInstance), mValue(value) {}

CReal32Value::~CReal32Value() {}

CDataBag* CReal32Value::Initialize() {
  sDefault = NEW CReal32Value(0.0f);
  return sDefault;
}

void CReal32Value::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CReal32Value::CreateInstance(const CStringHashedCase* name) const {
  return NEW CReal32Value(name ? *name : mDescr->GetName(), mValue);
}

bool CReal32Value::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CReal32Value& >(other).mValue;
}

CReal64Value::CReal64Value(const CStringHashedCase& name, double value)
: CDataBag(name, CReal64ValueDescription::sInstance), mValue(value) {}

CReal64Value::CReal64Value(double value) : CDataBag(CReal64ValueDescription::sInstance), mValue(value) {}

CReal64Value::~CReal64Value() {}

CDataBag* CReal64Value::Initialize() {
  sDefault = NEW CReal64Value(0.0);
  return sDefault;
}

void CReal64Value::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CReal64Value::CreateInstance(const CStringHashedCase* name) const {
  return NEW CReal64Value(name ? *name : mDescr->GetName(), mValue);
}

bool CReal64Value::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CReal64Value& >(other).mValue;
}

CVector2Value::CVector2Value(const CStringHashedCase& name, const CVector2f& value)
: CDataBag(name, CVector2ValueDescription::sInstance), mValue(value) {}

CVector2Value::CVector2Value(const CVector2f& value) : CDataBag(CVector2ValueDescription::sInstance), mValue(value) {}

CVector2Value::~CVector2Value() {}

CDataBag* CVector2Value::Initialize() {
  sDefault = NEW CVector2Value(CVector2f(0.0f, 0.0f));
  return sDefault;
}

void CVector2Value::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CVector2Value::CreateInstance(const CStringHashedCase* name) const {
  return NEW CVector2Value(name ? *name : mName, mValue);
}

bool CVector2Value::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CVector2Value& >(other).mValue;
}

CVector3Value::CVector3Value(const CStringHashedCase& name, const CVector3f& value)
: CDataBag(name, CVector3ValueDescription::sInstance), mValue(value) {}

CVector3Value::CVector3Value(const CVector3f& value) : CDataBag(CVector3ValueDescription::sInstance), mValue(value) {}

CVector3Value::~CVector3Value() {}

CDataBag* CVector3Value::Initialize() {
  sDefault = NEW CVector3Value(CVector3f(0.0f, 0.0f, 0.0f));
  return sDefault;
}

void CVector3Value::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CVector3Value::CreateInstance(const CStringHashedCase* name) const {
  return NEW CVector3Value(name ? *name : mName, mValue);
}

bool CVector3Value::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CVector3Value& >(other).mValue;
}

CVector3dValue::CVector3dValue(const CStringHashedCase& name, const CVector3d& value)
: CDataBag(name, CVector3dValueDescription::sInstance), mValue(value) {}

CVector3dValue::CVector3dValue(const CVector3d& value) : CDataBag(CVector3dValueDescription::sInstance), mValue(value) {}

CVector3dValue::~CVector3dValue() {}

CDataBag* CVector3dValue::Initialize() {
  sDefault = NEW CVector3dValue(CVector3d(0.0, 0.0, 0.0));
  return sDefault;
}

void CVector3dValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CVector3dValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CVector3dValue(name ? *name : mName, mValue);
}

bool CVector3dValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         !(mValue != static_cast< const CVector3dValue& >(other).mValue);
}

CTransformValue::CTransformValue(const CStringHashedCase& name, const CTransform4f& value)
: CDataBag(name, CTransformValueDescription::sInstance), mValue(value) {}

CTransformValue::CTransformValue(const CTransform4f& value) : CDataBag(CTransformValueDescription::sInstance), mValue(value) {}

CTransformValue::~CTransformValue() {}

CDataBag* CTransformValue::Initialize() {
  sDefault = NEW CTransformValue(CTransform4f(1.0f, 0.0f, 0.0f, 0.0f, //
                                          0.0f, 1.0f, 0.0f, 0.0f, //
                                          0.0f, 0.0f, 1.0f, 0.0f));
  return sDefault;
}

void CTransformValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CTransformValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CTransformValue(name ? *name : mName, mValue);
}

bool CTransformValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CTransformValue& >(other).mValue;
}

CQuaternionValue::CQuaternionValue(const CStringHashedCase& name, const CQuaternion& value)
: CDataBag(name, CQuaternionValueDescription::sInstance), mValue(value) {}

CQuaternionValue::CQuaternionValue(const CQuaternion& value) : CDataBag(CQuaternionValueDescription::sInstance), mValue(value) {}

CQuaternionValue::~CQuaternionValue() {}

CDataBag* CQuaternionValue::Initialize() {
  sDefault = NEW CQuaternionValue(CQuaternion(1.0f, 0.0f, 0.0f, 0.0f));
  return sDefault;
}

void CQuaternionValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CQuaternionValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CQuaternionValue(name ? *name : mName, mValue);
}

bool CQuaternionValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CQuaternionValue& >(other).mValue;
}

CQuaternionDValue::CQuaternionDValue(const CStringHashedCase& name, const CQuaternionD& value)
: CDataBag(name, CQuaterniondValueDescription::sInstance), mValue(value) {}

CQuaternionDValue::CQuaternionDValue(const CQuaternionD& value) : CDataBag(CQuaterniondValueDescription::sInstance), mValue(value) {}

CQuaternionDValue::~CQuaternionDValue() {}

CDataBag* CQuaternionDValue::Initialize() {
  sDefault = NEW CQuaternionDValue(CQuaternionD::NoRotation());
  return sDefault;
}

void CQuaternionDValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CQuaternionDValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CQuaternionDValue(name ? *name : mName, mValue);
}

bool CQuaternionDValue::IsEquivalent(const CDataBag& other) const {
  if (mDescr != other.GetDescription()) {
    return false;
  }
  const CQuaternionD& value = static_cast< const CQuaternionDValue& >(other).mValue;
  return mValue.GetScalar() == value.GetScalar() &&
         !(mValue.GetVector() != value.GetVector());
}

CStringValue::CStringValue(const CStringHashedCase& name, const rstl::string& value,
                           const CDataDescr* descr)
: CDataBag(name, descr), mValue(value) {}

CStringValue::CStringValue(const CStringHashedCase& name, const rstl::string& value)
: CDataBag(name, CStringValueDescription::sInstance), mValue(value) {}

CStringValue::CStringValue(const rstl::string& value)
: CDataBag(CStringValueDescription::sInstance), mValue(value) {}

CStringValue::~CStringValue() {}

CDataBag* CStringValue::Initialize() {
  sDefault = NEW CStringValue(rstl::string_l(""));
  return sDefault;
}

void CStringValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CStringValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CStringValue(name ? *name : mDescr->GetName(), mValue);
}

bool CStringValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CStringValue& >(other).mValue;
}

CSplineValue::CSplineValue(const CStringHashedCase& name, const rstl::string& value)
: CStringValue(name, value, CSplineValueDescription::sInstance) {}

CSplineValue::~CSplineValue() {}

CDataBag* CSplineValue::Initialize() {
  sDefault = NEW CSplineValue(CDataBagValues::sDefaultStr, rstl::string_l(""));
  return sDefault;
}

void CSplineValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CSplineValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CSplineValue(name ? *name : mDescr->GetName(), mValue);
}

bool CSplineValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mValue == static_cast< const CSplineValue& >(other).mValue;
}

CDataBagEnumValue::CDataBagEnumValue(const CStringHashedCase& name, CDataStream& in)
: CDataBagEnumValue(name, in.ReadGuid(), in.ReadString(), CObjectId(in.ReadGuid())) {}

CDataBagEnumValue::CDataBagEnumValue(const CStringHashedCase& name, const CGuid& value,
                                     rstl::string text, const CObjectId& type)
: CDataBag(name, CDataEnumValueDescription::sInstance)
, mValue(value)
, mText(text)
, mType(type) {}

CDataBagEnumValue::CDataBagEnumValue(const CGuid& value, rstl::string text, const CObjectId& type)
: CDataBag(CDataEnumValueDescription::sInstance), mValue(value), mText(text), mType(type) {}

CDataBagEnumValue::~CDataBagEnumValue() {}

CDataBag* CDataBagEnumValue::Initialize() {
  sDefault = NEW CDataBagEnumValue(CGuid(), rstl::string_l(""), CObjectId::Invalid());
  return sDefault;
}

void CDataBagEnumValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CDataBagEnumValue::CreateInstance(const CStringHashedCase* name) const {
  return NEW CDataBagEnumValue(name ? *name : mDescr->GetName(), mValue, mText, mType);
}

bool CDataBagEnumValue::IsEquivalent(const CDataBag& other) const {
  if (mDescr != other.GetDescription()) {
    return false;
  }
  const CDataBagEnumValue& value = static_cast< const CDataBagEnumValue& >(other);
  return mValue == value.mValue && mType == value.mType;
}

CAssetValue::CAssetValue(const CStringHashedCase& name)
: CDataBag(name, CAssetValueDescription::sInstance)
, mAsset()
, mPath(CFilePath::kPF_None)
, mIsSet(false) {}

CAssetValue::CAssetValue(const CStringHashedCase& name, const CGuid& id, const CFilePath& path)
: CDataBag(name, CAssetValueDescription::sInstance), mAsset(id), mPath(path), mIsSet(true) {}

CAssetValue::~CAssetValue() {}

CDataBag* CAssetValue::Initialize() {
  sDefault = NEW CAssetValue(CDataBagValues::sDefaultStr);
  return sDefault;
}

void CAssetValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CAssetValue::CreateInstance(const CStringHashedCase* name) const {
  const CStringHashedCase& used = name ? *name : mDescr->GetName();
  return mIsSet ? NEW CAssetValue(used, mAsset, mPath) : NEW CAssetValue(used);
}

bool CAssetValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mAsset == static_cast< const CAssetValue& >(other).mAsset;
}

CResourceValue::CResourceValue(const CStringHashedCase& name, const CGuid& id, uint type)
: CDataBag(name, CResourceValueDescription::sInstance), mResource(id), mType(type), mIsSet(true) {
  if (mResource == CGuid()) {
    mIsSet = false;
  }
}

CResourceValue::CResourceValue(const CStringHashedCase& name)
: CDataBag(name, CResourceValueDescription::sInstance)
, mResource(CGuid())
, mType('----')
, mIsSet(true) {}

CResourceValue::~CResourceValue() {}

CDataBag* CResourceValue::Initialize() {
  sDefault = NEW CResourceValue(CDataBagValues::sDefaultStr);
  return sDefault;
}

void CResourceValue::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CResourceValue::CreateInstance(const CStringHashedCase* name) const {
  const CStringHashedCase& used = name ? *name : mDescr->GetName();
  return mIsSet ? NEW CResourceValue(used, mResource, mType) : NEW CResourceValue(used);
}

rstl::optional_object< SResTag > CResourceValue::GetResTag() const {
  if (!mIsSet) {
    return rstl::optional_object< SResTag >();
  }
  SResTag tag;
  tag.mType = mType;
  tag.mId = mResource;
  return tag;
}

rstl::optional_object< CObjectTag > CResourceValue::GetObjectTag() const {
  if (!mIsSet) {
    return rstl::optional_object< CObjectTag >();
  }
  return CObjectTag(mType, mResource, CObjectId::Invalid(), nullptr);
}

bool CResourceValue::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mResource == static_cast< const CResourceValue& >(other).mResource;
}

CResourceSetEval::CResourceSetEval(const CStringHashedCase& name, const CGuid& set)
: CDataBag(name, CResourceSetEvalDescription::sInstance), mSet(set) {}

CResourceSetEval::~CResourceSetEval() {}

CDataBag* CResourceSetEval::Initialize() {
  sDefault = NEW CResourceSetEval(CDataBagValues::sDefaultStr, CGuid());
  return sDefault;
}

void CResourceSetEval::Uninitialize() {
  delete sDefault;
  sDefault = nullptr;
}

CDataBag* CResourceSetEval::CreateInstance(const CStringHashedCase* name) const {
  return NEW CResourceSetEval(name ? *name : mDescr->GetName(), mSet);
}

bool CResourceSetEval::IsEquivalent(const CDataBag& other) const {
  return mDescr == other.GetDescription() &&
         mSet == static_cast< const CResourceSetEval& >(other).mSet;
}

CDataListBag::CDataListBag(const CStringHashedCase& name, const CDataClass* type)
: CDataBag(name, CDataListDescription::sInstance), mType(type) {}

CDataListBag::~CDataListBag() {
  for (int i = 0; i < mItems.size(); ++i) {
    if (CDataBag* item = mItems[i]) {
      mItems[i] = nullptr;
      delete item;
    }
  }
}

CDataBag* CDataListBag::CreateInstance(const CStringHashedCase* name) const {
  CDataListBag* list = NEW CDataListBag(name ? *name : mDescr->GetName(), mType);
  list->Reserve(mItems.size());
  for (const CDataBag* item : mItems) {
    list->Add(item ? item->CreateInstance(nullptr) : nullptr);
  }
  return list;
}

bool CDataListBag::IsEquivalent(const CDataBag& other) const {
  if (other.GetDescription() != mDescr) {
    return false;
  }
  const CDataListBag& list = static_cast< const CDataListBag& >(other);
  if (list.mType != mType) {
    return false;
  }
  for (int i = 0; i < mItems.size(); ++i) {
    const CDataBag* a = mItems[i];
    const CDataBag* b = list.mItems[i];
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

void CDataListBag::Add(CDataBag* item) { mItems.push_back(item); }

const rstl::vector< CDataBag* >& CDataListBag::GetElements() const { return mItems; }
