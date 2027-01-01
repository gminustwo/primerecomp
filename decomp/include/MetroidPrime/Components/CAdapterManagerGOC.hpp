#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CAdapterManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAdapterManagerGOC);

  CAdapterManagerGOC(SGOComponentInfo& info);
  ~CAdapterManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  struct SUnknown; // nothing sets these in this class, so what they are isn't known
  rstl::rc_ptr< SUnknown > x40_;
  rstl::rc_ptr< SUnknown > x50_;
  rstl::rc_ptr< SUnknown > x60_;
};
CHECK_SIZEOF(CAdapterManagerGOC, 0x80);
