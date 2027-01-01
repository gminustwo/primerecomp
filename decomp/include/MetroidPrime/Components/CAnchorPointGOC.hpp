#pragma once

#include "Collision/COBBox.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CAnchorPointGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnchorPointGOC);

  CAnchorPointGOC(SGOComponentInfo& info);
  ~CAnchorPointGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  COBBox GetOBBox() const;

};
CHECK_SIZEOF(CAnchorPointGOC, 0x40);
