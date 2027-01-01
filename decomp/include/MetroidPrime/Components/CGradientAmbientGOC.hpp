#pragma once

#include "Kyoto/Graphics/CGradientAmbientContextSceneNodeProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGradientAmbientGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CGradientAmbientGOC);

  CGradientAmbientGOC(SGOComponentInfo& info);
  ~CGradientAmbientGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateRenderState(const CStateManager& mgr);
  void RebuildNode(CStateManager& mgr);

  void SetExternalIntensity(float intensity);

  static void Interpolate(CGradientAmbientGOC& result, const CGradientAmbientGOC& from, const CGradientAmbientGOC& to,
                          float t);

private:
  void UpdateNodeStatus();
  inline void UpdateNodeActive() const {
    if (mNode.get() != nullptr) {
      const bool active = IsReallyActive();
      mNode->SetActive(active & !mNode->GetData().IsBlack());
    }
  }

  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::single_ptr< CGradientAmbientContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mNode;
  float mExternalIntensity;
};
CHECK_SIZEOF(CGradientAmbientGOC, 0xc0);
