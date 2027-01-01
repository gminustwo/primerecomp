#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IProxyGOC.hpp"
#include "types.h"

class CProxyRegisteredEntityGOC : public IProxyGOC {
public:
  COMPONENT_CASTS(CProxyRegisteredEntityGOC);

  CProxyRegisteredEntityGOC(SGOComponentInfo& info);
  ~CProxyRegisteredEntityGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  const CEntityGOC* GetRepresentativeEntity(const CStateManager& mgr) const override;
  CEntityGOC* RepresentativeEntity(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CProxyRegisteredEntityGOC, 0x40);
