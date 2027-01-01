#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptObjects/CControlledPlatformMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class COBBoxCollisionTree;

class CControlledPlatformMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CControlledPlatformMP1RuntimeGOC);

  CControlledPlatformMP1RuntimeGOC(SGOComponentInfo& info);
  ~CControlledPlatformMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId
  CreateControlledPlatformGameObject(bool active, CStateManager& mgr, TUniqueId owner, TAreaId area,
                                     const CTransform4f& xf, const CAABox& box,
                                     const rstl::optional_object< TLockedToken< COBBoxCollisionTree > >& collision);

private:
  rstl::optional_object< CControlledPlatformMP1 > mEntity;
  TUniqueId mOwnerId; // the creature
  CAABox mBox;
  rstl::optional_object< TLockedToken< COBBoxCollisionTree > > mCollision;
};
CHECK_SIZEOF(CControlledPlatformMP1RuntimeGOC, 0x640);
