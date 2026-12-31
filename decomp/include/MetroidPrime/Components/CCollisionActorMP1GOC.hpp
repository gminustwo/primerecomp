#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CTransform4f;

// Only made at run time: the shape is kept until Create() makes the entity.
class CCollisionActorMP1GOC : public IMP1EntityBaseGOC {
public:
  COMPONENT_CASTS(CCollisionActorMP1GOC);

  CCollisionActorMP1GOC(SGOComponentInfo& info);
  CCollisionActorMP1GOC(SGOComponentInfo& info, TAreaId area, TUniqueId owner, float mass);
  ~CCollisionActorMP1GOC() override;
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

  // A box that turns, a box that doesn't and a sphere.
  static TUniqueId CreateCollisionActorGameObject(bool active, CStateManager& mgr, const CTransform4f& xf,
                                                  TAreaId area, TUniqueId owner, const CVector3f& extent,
                                                  const CVector3f& center, float mass);
  static TUniqueId CreateCollisionActorGameObject(bool active, CStateManager& mgr, const CTransform4f& xf,
                                                  TAreaId area, TUniqueId owner, const CVector3f& boxSize, float mass);
  static TUniqueId CreateCollisionActorGameObject(bool active, CStateManager& mgr, const CTransform4f& xf,
                                                  TAreaId area, TUniqueId owner, float radius, float mass);

private:
  enum EShape { kS_None = -1, kS_Sphere, kS_AABox, kS_OBBox };

  static CCollisionActorMP1GOC* CreateCollisionActorMP1GOC(bool active, CStateManager& mgr, TAreaId area,
                                                           TUniqueId owner, float mass);

  rstl::optional_object< CCollisionActorMP1 > mEntity;
  TAreaId mEntityAreaId;
  TUniqueId mActorOwnerId;
  float mMass;
  EShape mShape;
  float mRadius;
  CVector3f mBoxSize;
  CVector3f mExtent;
  CVector3f mCenter;
};
CHECK_SIZEOF(CCollisionActorMP1GOC, 0x600);
