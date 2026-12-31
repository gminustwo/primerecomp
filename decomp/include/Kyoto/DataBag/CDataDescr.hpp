#pragma once

#include "Kyoto/DataBag/CDataClass.hpp"

class CDataBag;
class CDataStream;

// What a piece of data looks like: it makes them, and reads them.
class CDataDescr {
public:
  CDataDescr(const CGuid& id, const CDataClass* type); // named like the type
  CDataDescr(const CGuid& id, const CStringHashedCase& name, const CDataClass* type);
  virtual ~CDataDescr();
  virtual CDataBag* GetDefault() const = 0;
  // Without a name they get the description's.
  virtual CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const = 0;
  virtual CDataBag* LoadInstance(const CStringHashedCase* name, CDataStream& in) const = 0;
  virtual void Uninitialize(CDataBagManager* manager) const = 0; // the end of it

  inline const CDataClass* GetClass() const { return mClass; }
  inline const CStringHashedCase& GetName() const { return mName; }
  inline const CGuid& GetId() const { return mId; }
  inline bool IsGroup() const { return mIsGroup; }
  inline bool IsEnum() const { return mIsEnum; }

protected:
  const CDataClass* mClass;
  CStringHashedCase mName;
  bool mIsGroup;
  bool mIsEnum;
  CGuid mId;
};
CHECK_SIZEOF(CDataDescr, 0x48);

// The ones the program knows. There is one object of each.
#define DATA_DESCRIPTION(name)                                                                     \
  class name : public CDataDescr {                                                                 \
  public:                                                                                          \
    name();                                                                                        \
    ~name() override;                                                                              \
    static const CDataDescr* Initialize(CDataBagManager* manager);                                 \
    CDataBag* GetDefault() const override;                                                         \
    CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const override;        \
    CDataBag* LoadInstance(const CStringHashedCase* name, CDataStream& in) const override;         \
    void Uninitialize(CDataBagManager* manager) const override;                                    \
                                                                                                   \
    static const CDataDescr* sInstance;                                                            \
    static const CGuid skDescrTypeId;                                                              \
  }

DATA_DESCRIPTION(CBoolValueDescription);
DATA_DESCRIPTION(CInt32ValueDescription);
DATA_DESCRIPTION(CReal32ValueDescription);
DATA_DESCRIPTION(CReal64ValueDescription);
DATA_DESCRIPTION(CGuidValueDescription);
DATA_DESCRIPTION(CDataEnumValueDescription);
DATA_DESCRIPTION(CStringValueDescription);
DATA_DESCRIPTION(CSplineValueDescription);
DATA_DESCRIPTION(CVector2ValueDescription);
DATA_DESCRIPTION(CVector3ValueDescription);
DATA_DESCRIPTION(CVector3dValueDescription);
DATA_DESCRIPTION(CQuaternionValueDescription);
DATA_DESCRIPTION(CQuaterniondValueDescription);
DATA_DESCRIPTION(CTransformValueDescription);
DATA_DESCRIPTION(CCoordsValueDescription);
DATA_DESCRIPTION(CAssetValueDescription);
DATA_DESCRIPTION(CResourceValueDescription);
DATA_DESCRIPTION(CDataListDescription);

class CResourceSetEvalDescription : public CDataDescr {
public:
  CResourceSetEvalDescription();
  ~CResourceSetEvalDescription() override;
  static const CDataDescr* Initialize(CDataBagManager* manager);
  CDataBag* GetDefault() const override;
  CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const override;
  CDataBag* LoadInstance(const CStringHashedCase* name, CDataStream& in) const override;
  void Uninitialize(CDataBagManager* manager) const override;

  static const CDataDescr* sInstance;
  static const CStringHashedCase skDescrName;
  static const CGuid skDescrTypeId;
};
