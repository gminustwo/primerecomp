#pragma once

#include "Kyoto/Graphics/CWorldModelSceneNodeProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CRenderWorldGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRenderWorldGOC);

  CRenderWorldGOC(SGOComponentInfo& info);
  ~CRenderWorldGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateRenderState(const CStateManager& mgr);
  void RebuildRenderNode(CStateManager& mgr);

  void SetRenderListId(ushort id);

  bool ShouldRender() const;

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::ncrc_ptr< CWorldModelSceneNodeProxy > mSceneNode;
};
CHECK_SIZEOF(CRenderWorldGOC, 0xc0);
