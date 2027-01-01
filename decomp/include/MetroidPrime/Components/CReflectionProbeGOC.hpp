#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/SReflectionProbeCaptureDesc.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// What shiny things inside a box reflect.
class CReflectionProbeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CReflectionProbeGOC);

  CReflectionProbeGOC(SGOComponentInfo& info);
  ~CReflectionProbeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CaptureReflectionProbeScreenShot(CStateManager& mgr, const CScriptMsg& msg);

  rstl::optional_object< SReflectionProbeCaptureDesc > BuildReflectionProbeCaptureDesc(const CStateManager& mgr) const;
  void RebuildContextNode(CStateManager& mgr, bool active);
  CVector3f GetCapturePosition() const;

private:
  rstl::single_ptr< CSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
};
CHECK_SIZEOF(CReflectionProbeGOC, 0x80);
