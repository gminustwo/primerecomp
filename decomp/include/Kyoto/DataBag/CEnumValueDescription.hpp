#pragma once

#include "Kyoto/DataBag/CDataBag.hpp"

class CEnumDataValue;

class CEnumValueEntry {
public:
  CEnumValueEntry(const CGuid& id, const CStringHashedCase& name, int value);

private:
  CGuid mId;
  CStringHashedCase mName;
  int mValue;
};
CHECK_SIZEOF(CEnumValueEntry, 0x38);

// An enum with the names and ids of its values.
class CEnumValueDescription : public CDataDescr {
public:
  CEnumValueDescription(const CDataClass* type, bool open);
  ~CEnumValueDescription() override;
  static CEnumValueDescription* LoadDefinition(const CGuid& id, const CStringHashedCase& name,
                                               CDataStream& in);
  CDataBag* GetDefault() const override;
  CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const override;
  CDataBag* LoadInstance(const CStringHashedCase* name, CDataStream& in) const override;
  void Uninitialize(CDataBagManager* manager) const override;

protected:
  int mDefaultIndex;
  rstl::vector< CStringHashedCase > mNames;
  rstl::vector< CGuid > mIds;
  CEnumDataValue* mDefault;
  bool mIsOpen; // without a list of values; a guess
};
CHECK_SIZEOF(CEnumValueDescription, 0x78);

class CEnumDataValue : public CDataBag {
public:
  CEnumDataValue(const CStringHashedCase& name, const CEnumValueDescription* descr, int value,
                 const CGuid& id);
  ~CEnumDataValue() override;
  CDataBag* CreateInstance(const CStringHashedCase* name) const override;
  bool IsEquivalent(const CDataBag& other) const override;

  inline int GetValue() const { return mValue; }
  inline const CGuid& GetValueId() const { return mValueId; }

private:
  int mValue;
  CGuid mValueId;
};
CHECK_SIZEOF(CEnumDataValue, 0x58);
