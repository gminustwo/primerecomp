#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraPointOfInterest.hpp"
#include "types.h"

class CCameraPointOfInterestGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraPointOfInterestGOC);

  CCameraPointOfInterestGOC(SGOComponentInfo& info);
  ~CCameraPointOfInterestGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines this; the name is a guess.
  inline const SLdrCameraPointOfInterest& GetData() const { return Properties< SLdrCameraPointOfInterest >(); }
};
CHECK_SIZEOF(CCameraPointOfInterestGOC, 0x40);
