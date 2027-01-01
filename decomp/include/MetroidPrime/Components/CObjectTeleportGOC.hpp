#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Puts the objects it is linked to where it is itself, or whoever asks for it.
class CObjectTeleportGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CObjectTeleportGOC);

  CObjectTeleportGOC(SGOComponentInfo& info);
  ~CObjectTeleportGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_TeleportToOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_TeleportToThisObject(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void TeleportToTransform(CStateManager& mgr, const CTransform4f& xf);
  void MoveFollower(CStateManager& mgr, const TUniqueId& follower, const CTransform4f& xf);

private:
  CTransform4f mInverseAreaTransform;
};
CHECK_SIZEOF(CObjectTeleportGOC, 0x80);
