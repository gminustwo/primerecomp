#pragma once

#include "Kyoto/Basics/CFilePath.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/DataBag/CDataDescr.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CQuaternionD.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/SResTag.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

class CBoolValue;
class CDataBagEnumValue;
class CDataListBag;
class CEnumDataValue;
class CEulerValue;
class CGuidValue;
class CInt32Value;
class CReal32Value;
class CResourceSetEval;
class CResourceValue;
class CStringValue;
class CVector2Value;
class CVector3Value;

// A piece of data with a name, made as its description says.
class CDataBag {
public:
  CDataBag(const CStringHashedCase& name, const CDataDescr* descr);
  CDataBag(const CDataDescr* descr);
  virtual ~CDataBag();
  virtual CDataBag* CreateInstance(const CStringHashedCase* name) const = 0; // a copy
  virtual const CDataBag* GetInheritance() const;
  virtual bool IsEquivalent(const CDataBag& other) const = 0;
  virtual bool IsEffectivelyEquivalent(const CDataBag& other) const; // with what it inherits

  // Most of these don't look whether it is one.
  const CBoolValue* AsBoolValue() const;
  const CStringValue* AsStringValue() const;
  const CResourceValue* AsResourceValue() const;
  const CResourceSetEval* AsResourceSetEval() const;
  const CEnumDataValue* AsEnumValue() const;
  const CEnumDataValue* ReqEnumValue() const;
  const CDataBagEnumValue* AsDataEnumValue() const;
  const CDataBagEnumValue* ReqDataEnumValue() const;
  const CInt32Value* AsInt32Value() const;
  const CInt32Value* ReqInt32Value() const;
  const CReal32Value* AsReal32Value() const;
  const CVector2Value* AsVector2fValue() const;
  const CVector3Value* AsVector3fValue() const;
  const CEulerValue* AsEulerValue() const;
  const CGuidValue* AsGuidValue() const;
  const CDataListBag* AsList() const;
  const CDataListBag* ReqAsList() const;

  inline const CDataDescr* GetDescription() const { return mDescr; }
  inline const CStringHashedCase& GetName() const { return mName; }
  inline const rstl::optional_object< CGuid >& GetId() const { return mId; }
  inline void SetId(const CGuid& id) { mId = id; }

protected:
  const CDataDescr* mDescr;
  CStringHashedCase mName;
  rstl::optional_object< CGuid > mId;
};
CHECK_SIZEOF(CDataBag, 0x48);

#define DATA_VALUE_MEMBERS(name)                                                                   \
  ~name() override;                                                                                \
  static CDataBag* Initialize();                                                                   \
  static void Uninitialize();                                                                      \
  CDataBag* CreateInstance(const CStringHashedCase* name) const override;                          \
  bool IsEquivalent(const CDataBag& other) const override;                                         \
                                                                                                   \
  static CDataBag* sDefault

// One value, by value or by reference.
#define DATA_VALUE(name, type, param)                                                              \
  class name : public CDataBag {                                                                   \
  public:                                                                                          \
    name(const CStringHashedCase& name, param value);                                              \
    name(param value);                                                                             \
    DATA_VALUE_MEMBERS(name);                                                                      \
                                                                                                   \
    inline param GetValue() const { return mValue; }                                               \
                                                                                                   \
  private:                                                                                         \
    type mValue;                                                                                   \
  }

DATA_VALUE(CBoolValue, bool, bool);
DATA_VALUE(CInt32Value, int, int);
DATA_VALUE(CReal32Value, float, float);
DATA_VALUE(CReal64Value, double, double);
DATA_VALUE(CGuidValue, CGuid, const CGuid&);
DATA_VALUE(CVector2Value, CVector2f, const CVector2f&);
DATA_VALUE(CVector3Value, CVector3f, const CVector3f&);
DATA_VALUE(CVector3dValue, CVector3d, const CVector3d&);
DATA_VALUE(CQuaternionValue, CQuaternion, const CQuaternion&);
DATA_VALUE(CQuaternionDValue, CQuaternionD, const CQuaternionD&);
DATA_VALUE(CTransformValue, CTransform4f, const CTransform4f&);
DATA_VALUE(CCoordsValue, CCoords, const CCoords&);

class CStringValue : public CDataBag {
public:
  CStringValue(const CStringHashedCase& name, const rstl::string& value, const CDataDescr* descr);
  CStringValue(const CStringHashedCase& name, const rstl::string& value);
  CStringValue(const rstl::string& value);
  DATA_VALUE_MEMBERS(CStringValue);

  inline const rstl::string& GetValue() const { return mValue; }

protected:
  rstl::string mValue;
};
CHECK_SIZEOF(CStringValue, 0x60);

class CSplineValue : public CStringValue {
public:
  CSplineValue(const CStringHashedCase& name, const rstl::string& value);
  DATA_VALUE_MEMBERS(CSplineValue);
};

// A value of an enum that the data describes. The names of the two ids are guesses.
class CDataBagEnumValue : public CDataBag {
public:
  CDataBagEnumValue(const CStringHashedCase& name, CDataStream& in);
  CDataBagEnumValue(const CStringHashedCase& name, const CGuid& value, rstl::string text,
                    const CObjectId& type);
  CDataBagEnumValue(const CGuid& value, rstl::string text, const CObjectId& type);
  DATA_VALUE_MEMBERS(CDataBagEnumValue);

private:
  CGuid mValue;
  rstl::string mText;
  CObjectId mType;
};
CHECK_SIZEOF(CDataBagEnumValue, 0x80);

class CAssetValue : public CDataBag {
public:
  CAssetValue(const CStringHashedCase& name);
  CAssetValue(const CStringHashedCase& name, const CGuid& id, const CFilePath& path);
  DATA_VALUE_MEMBERS(CAssetValue);

private:
  CGuid mAsset;
  CFilePath mPath;
  bool mIsSet;
};
CHECK_SIZEOF(CAssetValue, 0x80);

class CResourceValue : public CDataBag {
public:
  CResourceValue(const CStringHashedCase& name, const CGuid& id, uint type);
  CResourceValue(const CStringHashedCase& name);
  DATA_VALUE_MEMBERS(CResourceValue);

  rstl::optional_object< SResTag > GetResTag() const;
  rstl::optional_object< CObjectTag > GetObjectTag() const;

private:
  CObjectId mResource;
  uint mType;
  bool mIsSet;
};
CHECK_SIZEOF(CResourceValue, 0x60);

class CResourceSetEval : public CDataBag {
public:
  CResourceSetEval(const CStringHashedCase& name, const CGuid& set);
  DATA_VALUE_MEMBERS(CResourceSetEval);

  inline const CGuid& GetSet() const { return mSet; }

private:
  CGuid mSet;
};

// Several of one type.
class CDataListBag : public CDataBag {
public:
  CDataListBag(const CStringHashedCase& name, const CDataClass* type);
  ~CDataListBag() override;
  CDataBag* CreateInstance(const CStringHashedCase* name) const override; // room for as many
  bool IsEquivalent(const CDataBag& other) const override;

  void Add(CDataBag* item); // takes it
  const rstl::vector< CDataBag* >& GetElements() const;
  inline void Reserve(int count) { mItems.reserve(count); }

private:
  const CDataClass* mType;
  rstl::vector< CDataBag* > mItems;
};
CHECK_SIZEOF(CDataListBag, 0x60);
