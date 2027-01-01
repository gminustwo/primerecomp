#pragma once

#include "Kyoto/DataBag/CGroupDataBag.hpp"

class CEnumDataValue;

class CEulerValueDescription : public CEvalDataDescription {
public:
  CEulerValueDescription();
  ~CEulerValueDescription() override;
  static const CDataDescr* Initialize(CDataBagManager* manager);
  CDataBag* GetDefault() const override;
  CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const override;
  void Uninitialize(CDataBagManager* manager) const override;

  static const CEvalDataDescription* sInstance;
  static const CGuid skDescrTypeId;
};

// A rotation, given as an order and three angles in degrees.
class CEulerValue : public CEvalDataBag {
public:
  CEulerValue(const CStringHashedCase& name, CEnumDataValue* order, CVector3Value* angles);
  ~CEulerValue() override;
  static CDataBag* Initialize();
  static void Uninitialize();
  CDataBag* CreateInstance(const CStringHashedCase* name) const override;
  bool IsEquivalent(const CDataBag& other) const override;
  void SetInput(int i, CDataBag* value) override;

  inline const CQuaternion& GetRotation() const { return mRotation; }

  static CDataBag* sDefault;

private:
  CQuaternion mRotation;
};
CHECK_SIZEOF(CEulerValue, 0x88);

class CEulerdValueDescription : public CEvalDataDescription {
public:
  CEulerdValueDescription();
  ~CEulerdValueDescription() override;
  static const CDataDescr* Initialize(CDataBagManager* manager);
  CDataBag* GetDefault() const override;
  CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const override;
  void Uninitialize(CDataBagManager* manager) const override;

  static const CEvalDataDescription* sInstance;
  static const CGuid skDescrTypeId;
};

class CEulerdValue : public CEvalDataBag {
public:
  CEulerdValue(const CStringHashedCase& name, CEnumDataValue* order, CVector3dValue* angles);
  ~CEulerdValue() override;
  static CDataBag* Initialize();
  static void Uninitialize();
  CDataBag* CreateInstance(const CStringHashedCase* name) const override;
  bool IsEquivalent(const CDataBag& other) const override;
  void SetInput(int i, CDataBag* value) override;

  static CDataBag* sDefault;

private:
  CQuaternionD mRotation;
};
CHECK_SIZEOF(CEulerdValue, 0x98);
