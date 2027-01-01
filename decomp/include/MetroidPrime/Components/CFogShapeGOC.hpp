#pragma once

#include "Kyoto/Graphics/CFogShapeSceneNodeProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CFogShapeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFogShapeGOC);

  CFogShapeGOC(SGOComponentInfo& info);
  ~CFogShapeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateRenderState(const CStateManager& mgr);
  void RebuildSceneNode();

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::single_ptr< CFogShapeSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
};
CHECK_SIZEOF(CFogShapeGOC, 0xc0);
