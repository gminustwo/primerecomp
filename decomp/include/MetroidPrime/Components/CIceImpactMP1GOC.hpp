#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CIceImpactMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CIceImpactMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CIceImpactMP1GOC);

  CIceImpactMP1GOC(SGOComponentInfo& info, const TLockedToken< CGenDescription >& ground,
                   const TLockedToken< CGenDescription >& wall, const TLockedToken< CGenDescription >& ceiling,
                   const CTransform4f& xf, uint flags, const CVector3f& scale, const CColor4f& color);
  ~CIceImpactMP1GOC() override;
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

  // A new entity with an impact. Nobody uses the name any more.
  static TUniqueId CreateIceImpactGameObject(CStateManager& mgr, const TLockedToken< CGenDescription >& ground,
                                             const TLockedToken< CGenDescription >& wall,
                                             const TLockedToken< CGenDescription >& ceiling, const rstl::string& name,
                                             const CTransform4f& xf, uint flags, const CVector3f& scale,
                                             const CColor4f& color);

private:
  rstl::optional_object< CIceImpactMP1 > mEntity;
  // What the entity is made from, once the component is.
  TLockedToken< CGenDescription > mGround;
  TLockedToken< CGenDescription > mWall;
  TLockedToken< CGenDescription > mCeiling;
  CTransform4f mTransform;
  uint mFlags;
  CVector3f mScale;
  CColor4f mColor;
};
CHECK_SIZEOF(CIceImpactMP1GOC, 0x940);
