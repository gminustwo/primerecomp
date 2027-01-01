#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Enemies/CDroneLaserMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDroneLaserMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CDroneLaserMP1RuntimeGOC);

  CDroneLaserMP1RuntimeGOC(SGOComponentInfo& info);
  ~CDroneLaserMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateDroneLaserGameObject(bool active, CStateManager& mgr, TAreaId area, const CTransform4f& xf,
                                              CObjectId particle);

private:
  rstl::optional_object< CDroneLaserMP1 > mEntity;
  CObjectId mParticleId;
};
CHECK_SIZEOF(CDroneLaserMP1RuntimeGOC, 0x3c0);
