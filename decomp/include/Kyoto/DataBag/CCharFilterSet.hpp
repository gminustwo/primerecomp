#pragma once

#include "Kyoto/DataBag/CGroupDataBag.hpp"

// Characters by their ids. What the kinds mean isn't known yet.
class CCharFilterSet {
public:
  enum EFilterType { kFT_0 };

  CCharFilterSet(EFilterType type);
  ~CCharFilterSet();
  static CCharFilterSet* Load(CDataStream& in);
  CCharFilterSet* Clone();

  bool operator==(const CCharFilterSet& other) const;

private:
  EFilterType mType;
  rstl::vector< CGuid > mIds;
};
CHECK_SIZEOF(CCharFilterSet, 0x18);

class CCharFilterEvalDescr : public CEvalDataDescription {
public:
  CCharFilterEvalDescr(const CGuid& id, const CStringHashedCase& name);
  ~CCharFilterEvalDescr() override;
  static CCharFilterEvalDescr* LoadDefinition(const CGuid& id, const CStringHashedCase& name,
                                              CDataStream& in);
  static const CStringHashedCase& GetStaticName();
  CDataBag* GetDefault() const override;
  CDataBag* CreateInstance(const CStringHashedCase* name, bool construct) const override;
  CDataBag* LoadInstance(const CStringHashedCase* name, CDataStream& in) const override;
  void Uninitialize(CDataBagManager* manager) const override;
};

class CCharFilterEval : public CEvalDataBag {
public:
  CCharFilterEval(const CStringHashedCase& name, const CCharFilterEvalDescr* descr,
                  CCharFilterSet* set); // takes the set
  ~CCharFilterEval() override;
  CDataBag* CreateInstance(const CStringHashedCase* name) const override;
  bool IsEquivalent(const CDataBag& other) const override;

private:
  CCharFilterSet* mSet;
};
CHECK_SIZEOF(CCharFilterEval, 0x80);
