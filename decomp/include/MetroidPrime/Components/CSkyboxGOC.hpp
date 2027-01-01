#pragma once

#include "Kyoto/Graphics/CSkyboxSceneNodeProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;

class CSkyboxGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSkyboxGOC);

  CSkyboxGOC(SGOComponentInfo& info);
  ~CSkyboxGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateRenderState(const CStateManager& mgr);

  void RebuildSceneNode();
  void SetColorEffect(IRenderMethod::EColorEffect effect, const CColor4f& color);
  void UpdateColorModulate();

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::single_ptr< CSkyboxSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
  CColor4f mColorEffect;
};
CHECK_SIZEOF(CSkyboxGOC, 0xc0);
