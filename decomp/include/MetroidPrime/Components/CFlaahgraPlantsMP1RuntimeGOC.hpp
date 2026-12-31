#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CFlaahgraPlantsMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGenDescription;
class CTransform4f;

class CFlaahgraPlantsMP1RuntimeGOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CFlaahgraPlantsMP1RuntimeGOC);

  CFlaahgraPlantsMP1RuntimeGOC(SGOComponentInfo& info);
  ~CFlaahgraPlantsMP1RuntimeGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static TUniqueId CreateFlaahgraPlantsMP1GameObject(bool active, CStateManager& mgr, TToken< CGenDescription > desc,
                                                     const CActorParametersMP1& actor, TUniqueId owner, TAreaId areaId,
                                                     const CTransform4f& xf, const CDamageInfoMP1& damage,
                                                     const CVector3f& extents);

private:
  rstl::optional_object< CFlaahgraPlantsMP1 > mEntity;
  TToken< CGenDescription > mDesc; // from here on: what the entity is made with
  CActorParametersMP1 mActorParameters;
  TUniqueId mOwnerId;
  CDamageInfoMP1 mDamage;
  CVector3f mExtents;
};
CHECK_SIZEOF(CFlaahgraPlantsMP1RuntimeGOC, 0x540);
