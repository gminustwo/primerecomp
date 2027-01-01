#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/CExplosionMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CColor4f;
class CElectricDescription;
class CGenDescription;
class CTransform4f;
class CVector3f;
template < typename T >
class TLockedToken;

class CExplosionMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CExplosionMP1GOC);

  CExplosionMP1GOC(SGOComponentInfo& info);
  ~CExplosionMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void* TypesMatch(int type) const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NScriptMsg::EScriptAction TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const override;
  EScriptObjectMessage TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const override;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state) const override;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const override;
  bool CanTranslateScriptStateToEvent(EScriptObjectState state) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  const rstl::optional_object< CExplosionMP1 >& GetOptExplosionMP1() const;

  // A new entity with an explosion. Nobody uses the name any more.
  static TUniqueId CreateExplosionGameObject(CStateManager& mgr, const TLockedToken< CGenDescription >& particle,
                                             CGameArea& area, const rstl::string& name, const CTransform4f& xf,
                                             uint flags, const CVector3f& scale, const CColor4f& color);
  static TUniqueId CreateExplosionGameObject(CStateManager& mgr, const TLockedToken< CElectricDescription >& electric,
                                             CGameArea& area, const rstl::string& name, const CTransform4f& xf,
                                             uint flags, const CVector3f& scale, const CColor4f& color);

private:
  rstl::optional_object< CExplosionMP1 > mEntity;
};
CHECK_SIZEOF(CExplosionMP1GOC, 0x3c0);
