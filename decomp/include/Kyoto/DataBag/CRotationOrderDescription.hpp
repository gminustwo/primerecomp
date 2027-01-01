#pragma once

#include "Kyoto/DataBag/CEnumValueDescription.hpp"

// In which order the three angles turn.
class CRotationOrderDataClass : public CDataClass {
public:
  CRotationOrderDataClass();
  ~CRotationOrderDataClass() override;
  static CDataClass* Initialize(CDataBagManager* manager);
  void Uninitialize(CDataBagManager* manager) const override;

  static const CDataClass* sInstance;
  static const CGuid skDescrTypeId;
};

class CRotationOrderDescription : public CEnumValueDescription {
public:
  CRotationOrderDescription();
  ~CRotationOrderDescription() override;
  static const CDataDescr* Initialize(CDataBagManager* manager);
  void Uninitialize(CDataBagManager* manager) const override;

  static const CDataDescr* sInstance;
};
