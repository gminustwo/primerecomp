#pragma once

#include "Kyoto/DataBag/CDataDescr.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "rstl/vector.hpp"

class CGroupDataDescr;

// All types of data and all descriptions.
class CDataBagManager {
public:
  CDataBagManager();
  ~CDataBagManager();

  bool AddClass(const CDataClass* type);
  bool AddDescription(const CDataDescr* descr);
  void LoadDescriptionStream(CDataStream& in, CDataStream& data);

  // null: none
  const CDataClass* GetClassPtrById(const CGuid& id) const;
  const CDataClass* GetClassPtrByName(const CStringHashedCase& name) const;
  const CDataDescr* GetDescriptionPtrById(const CGuid& id) const;
  const CDataDescr* GetDescriptionPtrByName(const CStringHashedCase& name) const;
  const CDataDescr* GetDescriptionPtrByHash(uint hash) const;
  const CGroupDataDescr* GetGroupDescriptionPtrById(const CGuid& id) const;
  const CGroupDataDescr* GetGroupDescriptionPtrByName(const CStringHashedCase& name) const;

private:
  bool AddClass_Locked(const CDataClass* type);
  bool AddDescription_Locked(const CDataDescr* descr);
  bool UpdateClass_Locked(const CDataClass* type);
  bool UpdateDescription_Locked(const CDataDescr* descr); // takes the place of the old one
  const CDataClass* GetClassPtrById_Locked(const CGuid& id) const;
  const CDataDescr* GetDescriptionPtrById_Locked(const CGuid& id) const;

  const CDataDescr* LoadEvalDescription(const CGuid& id, const CStringHashedCase& name,
                                        CDataStream& in, CDataStream& data);
  const CDataDescr* LoadSystemDescription(const CGuid& id, const CStringHashedCase& name,
                                          CDataStream& in, CDataStream& data);
  const CDataDescr* LoadEnumDescription(const CGuid& id, const CStringHashedCase& name,
                                        CDataStream& in);
  const CDataDescr* LoadCharFilterEvalDescription(const CGuid& id, const CStringHashedCase& name,
                                                  CDataStream& in);
  const CDataDescr* LoadDescription_Locked(CDataStream& in, CDataStream& data);

  inline const CDataDescr* AddOrUpdate(const CDataDescr* descr) {
    for (const CDataDescr* old : mDescriptions) {
      if (old->GetId() == descr->GetId()) {
        UpdateDescription_Locked(descr);
        return descr;
      }
    }
    AddDescription_Locked(descr);
    return descr;
  }

  int x0_;
  rstl::vector< const CDataClass* > mClasses;
  rstl::vector< const CDataDescr* > mDescriptions;
  rstl::vector< const CDataClass* > mOldClasses; // a guess
  rstl::vector< const CDataDescr* > mOldDescriptions;
  mutable CMutex mMutex;
};
CHECK_SIZEOF(CDataBagManager, 0x68);
