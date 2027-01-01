#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "types.h"

class CDataBagManager;
class CDataDescr;

// A type of data: its name, its id, and what it is based on.
class CDataClass {
public:
  CDataClass(const CGuid& id, const CStringHashedCase& name);
  virtual ~CDataClass();
  virtual void Uninitialize(CDataBagManager* manager) const = 0; // the end of it

  void SetDefaultDescription(const CDataDescr* descr);
  void SetParentClass(const CDataClass* parent);
  const CDataClass* FindClass(const CGuid& id) const; // itself or one that it is based on

  inline const CStringHashedCase& GetName() const { return mName; }
  inline const CGuid& GetId() const { return mId; }
  inline const CDataDescr* GetDefaultDescription() const { return mDefault; }

protected:
  CStringHashedCase mName;
  CGuid mId;
  const CDataClass* mParent;
  const CDataDescr* mDefault;
};
CHECK_SIZEOF(CDataClass, 0x48);

// One that the data itself brings along.
class CDataClassGeneric : public CDataClass {
public:
  CDataClassGeneric(const CGuid& id, const CStringHashedCase& name);
  ~CDataClassGeneric() override;
  void Uninitialize(CDataBagManager* manager) const override;
};

// The ones the program knows. There is one object of each.
#define DATA_CLASS(name)                                                                           \
  class name : public CDataClass {                                                                 \
  public:                                                                                          \
    name();                                                                                        \
    ~name() override;                                                                              \
    static CDataClass* Initialize(CDataBagManager* manager);                                       \
    void Uninitialize(CDataBagManager* manager) const override;                                    \
                                                                                                   \
    static const CDataClass* sInstance;                                                            \
    static const CGuid skClassId;                                                                  \
  }

DATA_CLASS(CBoolDataClass);
DATA_CLASS(CInt32DataClass);
DATA_CLASS(CReal32DataClass);
DATA_CLASS(CReal64DataClass);
DATA_CLASS(CGuidDataClass);
DATA_CLASS(CDataEnumDataClass);
DATA_CLASS(CStringDataClass);
DATA_CLASS(CVector2DataClass);
DATA_CLASS(CVector3DataClass);
DATA_CLASS(CVector3dDataClass);
DATA_CLASS(CQuaternionDataClass);
DATA_CLASS(CQuaterniondDataClass);
DATA_CLASS(CTransformDataClass);
DATA_CLASS(CCoordsDataClass);
DATA_CLASS(CAssetDataClass);
DATA_CLASS(CResourceDataClass);
DATA_CLASS(CDataListClass);

// A string that names a curve.
class CSplineDataClass : public CDataClass {
public:
  CSplineDataClass(const CDataClass* parent);
  ~CSplineDataClass() override;
  static CDataClass* Initialize(CDataBagManager* manager);
  void Uninitialize(CDataBagManager* manager) const override;

  static const CDataClass* sInstance;
  static const CGuid skClassId;
};
