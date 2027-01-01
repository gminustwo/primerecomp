#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// // Makes an object known to its area under a name, so that others find it.
class CRegisterEntityGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRegisterEntityGOC);

  CRegisterEntityGOC(SGOComponentInfo& info);
  ~CRegisterEntityGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void RegisterEntities(CStateManager& mgr);

  void DeregisterEntities();

private:
  CDataEnumValue mName;
  TUniqueId mRegisteredId;
};
CHECK_SIZEOF(CRegisterEntityGOC, 0x80);
