// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CRenderClipPlaneGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRenderClipPlaneGOC);

  CRenderClipPlaneGOC(SGOComponentInfo& info);
  ~CRenderClipPlaneGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CRenderClipPlaneGOC, 0x40);
