#pragma once

#include "Kyoto/DataBag/CDataBag.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"

class CGroupDataBag;

// One place in a group: what goes there, and what is there when nothing is given.
class CDataInputDescr {
public:
  CDataInputDescr(int index, const CStringHashedCase& name, const CDataClass* type,
                  CDataBag* defaultValue, bool optional, bool leaveEmpty);
  ~CDataInputDescr();
  CDataBag* LoadInstance(CDataStream& in) const;
  CDataBag* CreateInstance() const;
  const CDataBag* GetEffectiveDefault() const;
  bool GetDefaultBoolValue() const;
  const rstl::string& GetDefaultStringValue() const;

  inline int GetIndex() const { return mIndex; }
  inline const CDataClass* GetClass() const { return mClass; }
  inline const CDataBag* GetDefault() const { return mDefault; }
  inline bool IsOptional() const { return mIsOptional; }
  inline bool IsLeftEmpty() const { return mIsLeftEmpty; }

private:
  const CDataClass* mClass;
  CDataBag* mDefault;
  short mIndex;
  bool mIsOptional;
  bool mIsLeftEmpty; // a guess
  CStringHashedCase mName;
};
CHECK_SIZEOF(CDataInputDescr, 0x38);

class CGroupDataDescr : public CDataDescr {
public:
  CGroupDataDescr(const CGuid& id, const CStringHashedCase& name, const CDataClass* type);
  ~CGroupDataDescr() override;
  CDataBag* LoadInstance(const CStringHashedCase* name, CDataStream& in) const override;
  void Uninitialize(CDataBagManager* manager) const override;

  bool AddInput(CDataInputDescr* input); // takes it
  bool LoadIntoDefinition(CDataStream& in, CDataStream& data);
  bool ConstructElements(CGroupDataBag& bag) const;

  inline int GetInputCount() const { return mInputs.size(); }
  inline const CDataInputDescr* GetInput(int i) const { return mInputs[i]; }

protected:
  rstl::vector< CDataInputDescr* > mInputs;
};
CHECK_SIZEOF(CGroupDataDescr, 0x58);

// Data made of others. What it doesn't have comes from its parent, or from the description.
class CGroupDataBag : public CDataBag {
public:
  CGroupDataBag(const CStringHashedCase& name, const CGroupDataDescr* descr);
  ~CGroupDataBag() override;
  const CDataBag* GetInheritance() const override;
  bool IsEquivalent(const CDataBag& other) const override;
  bool IsEffectivelyEquivalent(const CDataBag& other) const override;
  virtual void SetInput(int i, CDataBag* value); // takes it

  void ClearInput(int i);
  void SetParent(const rstl::rc_ptr< CGroupDataBag >& parent);
  const CDataBag* GetParentClassData() const;

  bool GetBoolValue(int i) const;
  rstl::optional_object< bool > GetBoolOptionalValue(int i) const;
  const rstl::string& GetStringValue(int i) const;
  rstl::optional_object< CObjectTag > GetResourceValue(int i) const;
  int GetEnumValue(int i) const;
  const CGuid& GetEnumValueId(int i) const;
  float GetReal32(int i) const;
  const CVector2f& GetVector2f(int i) const;
  const CVector3f& GetVector3f(int i) const;
  const CQuaternion& GetEulerRotation(int i) const;
  const CGuid& GetGuid(int i) const;
  const CDataListBag* GetOptionalList(int i) const;
  const CDataBag* GetElement(int i) const;
  const CDataBag* GetEffectiveElement(int i) const;

protected:
  inline const CGroupDataDescr* GetGroupDescription() const {
    return static_cast< const CGroupDataDescr* >(mDescr);
  }
  // Without the defaults of the type.
  inline const CDataBag* FindElement(int i) const {
    const CGroupDataBag* bag = this;
    while (true) {
      if (const CDataBag* value = bag->mInputs[i]) {
        return value;
      }
      if (!bag->mParent.get()) {
        return bag->GetGroupDescription()->GetInput(i)->GetDefault();
      }
      bag = bag->mParent.get();
    }
  }

  rstl::vector< CDataBag* > mInputs;
  rstl::vector< bool > mIsSet;
  rstl::rc_ptr< CGroupDataBag > mParent;
};
CHECK_SIZEOF(CGroupDataBag, 0x78);

class CEvalDataDescription : public CGroupDataDescr {
public:
  CEvalDataDescription(const CGuid& id, const CStringHashedCase& name, const CDataClass* type);
  ~CEvalDataDescription() override;
  static CEvalDataDescription* LoadDefinition(const CGuid& id, const CStringHashedCase& name,
                                              CDataStream& in, CDataStream& data);
  CDataBag* GetDefault() const override;
  CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const override;

private:
  mutable CDataBag* mDefault;
};
CHECK_SIZEOF(CEvalDataDescription, 0x60);

class CEvalDataBag : public CGroupDataBag {
public:
  CEvalDataBag(const CStringHashedCase& name, const CEvalDataDescription* descr);
  ~CEvalDataBag() override;
  CDataBag* CreateInstance(const CStringHashedCase* name) const override;
};

class CSystemDataDescription : public CGroupDataDescr {
public:
  CSystemDataDescription(const CGuid& id, const CStringHashedCase& name, const CDataClass* type);
  ~CSystemDataDescription() override;
  static CSystemDataDescription* LoadDefinition(const CGuid& id, const CStringHashedCase& name,
                                                CDataStream& in, CDataStream& data);
  CDataBag* GetDefault() const override;
  CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const override;

private:
  mutable CDataBag* mDefault;
};
CHECK_SIZEOF(CSystemDataDescription, 0x60);

class CSystemDataBag : public CGroupDataBag {
public:
  CSystemDataBag(const CStringHashedCase& name, const CSystemDataDescription* descr);
  ~CSystemDataBag() override;
  CDataBag* CreateInstance(const CStringHashedCase* name) const override;
};
