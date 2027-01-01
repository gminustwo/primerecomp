#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrUnitVectorPayload;

class CCollisionInfoList;
class CDynamicActorCollisionGOC;

class CDynamicActorControlGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDynamicActorControlGOC);

  CDynamicActorControlGOC(SGOComponentInfo& info);
  ~CDynamicActorControlGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_StopAgainstNormal(CStateManager& mgr, const CScriptMsg& msg, const SLdrUnitVectorPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopAlongNormal(CStateManager& mgr, const CScriptMsg& msg, const SLdrUnitVectorPayload& payload);

  void LoadFilter(CStateManager& mgr);
  void OnMovementTypeChanged(CStateManager& mgr, CDynamicActorCollisionGOC& collision);
  void CollidedWith(CStateManager& mgr, CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list);

private:
  rstl::single_ptr< ISlot > mMovementTypeChangedConnection;
  rstl::single_ptr< ISlot > mCollidedWithConnection;
};
CHECK_SIZEOF(CDynamicActorControlGOC, 0x80);
