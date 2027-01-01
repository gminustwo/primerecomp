#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IProxyGOC.hpp"
#include "types.h"

class CCameraTargetProxyGOC : public IProxyGOC {
public:
  COMPONENT_CASTS(CCameraTargetProxyGOC);

  CCameraTargetProxyGOC(SGOComponentInfo& info);
  ~CCameraTargetProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  const CEntityGOC* GetRepresentativeEntity(const CStateManager& mgr) const override;
  CEntityGOC* RepresentativeEntity(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CCameraTargetProxyGOC, 0x40);
