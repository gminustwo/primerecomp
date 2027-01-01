#pragma once

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Graphics/CLightSceneNodeProxy.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CLight;
class CLightSceneNodeProxy;
struct SLdrLightStatic;

class CLightStaticGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLightStaticGOC);

  CLightStaticGOC(SGOComponentInfo& info);
  ~CLightStaticGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  const CLight* GetLight() const;
  void RebuildBuildLightProxy(CStateManager& mgr, const SLdrLightStatic& properties);

  void UpdateActivationState(CStateManager& mgr);

  ELightType GetLightType() const;

  bool GetCastsShadows() const;

  bool GetLightProxyActive() const;

private:
  rstl::single_ptr< CLightSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mLight;
};
CHECK_SIZEOF(CLightStaticGOC, 0x80);
