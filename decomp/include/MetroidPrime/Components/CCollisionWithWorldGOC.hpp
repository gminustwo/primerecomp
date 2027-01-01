#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CCollisionWithWorldGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCollisionWithWorldGOC);

  CCollisionWithWorldGOC(SGOComponentInfo& info);
  ~CCollisionWithWorldGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterPhysics(CStateManager& mgr, float dt);
  void Initialize();

private:
  TFrameSignal::slot mAfterPhysicsSlot;
  bool mColliding;
  rstl::rc_ptr< ICollisionFilter > mFilter;
};
CHECK_SIZEOF(CCollisionWithWorldGOC, 0xc0);
