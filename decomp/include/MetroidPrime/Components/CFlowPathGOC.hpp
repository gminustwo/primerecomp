#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

struct SLdrFlowPath;

class CFlowPathGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFlowPathGOC);

  CFlowPathGOC(SGOComponentInfo& info);
  ~CFlowPathGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  CGameObjectComponent* GetPathControlGOC(const CStateManager& mgr) const;
  CGameObjectComponent* GetBoostPadGOC(const CStateManager& mgr) const;

private:
  const SLdrFlowPath* mData; // the name is a guess

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CFlowPathGOC, 0, true > mLinkFlowPath;
};
CHECK_SIZEOF(CFlowPathGOC, 0x80);
