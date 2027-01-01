#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Weapons/CShockWaveInfoMP1.hpp"
#include "MetroidPrime/Weapons/CShockWaveMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CShockWaveMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CShockWaveMP1GOC);

  CShockWaveMP1GOC(SGOComponentInfo& info);
  ~CShockWaveMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateShockWaveGameObject(bool active, CStateManager& mgr, TAreaId areaId,
                                             const rstl::string& name, const CTransform4f& xf,
                                             TUniqueId parentId, const CShockWaveInfoMP1& info,
                                             float minActiveTime, float knockBack, CObjectId id1,
                                             CObjectId id2);

private:
  rstl::optional_object< CShockWaveMP1 > mEntity;
  TUniqueId mParentId; // from here on: what the entity is made with
  CShockWaveInfoMP1 mInfo;
  float mMinActiveTime;
  float mKnockBack;
  CObjectId x1504_;
  CObjectId x1514_;
  char x1524_[0x1c];

};
CHECK_SIZEOF(CShockWaveMP1GOC, 0x1540);
