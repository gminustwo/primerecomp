#pragma once

#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Gives the camera manager the paths that cameras of an area follow.
class CCameraManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCameraManagerGOC);

  CCameraManagerGOC(SGOComponentInfo& info);
  ~CCameraManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_ClearCameraPaths(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetCameraPaths(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  void SetCameraPaths(CStateManager& mgr);
  void ClearCameraPaths(CStateManager& mgr);
  void GetCameraPaths(CStateManager& mgr, NCameraData::TCameraPaths& paths) const;
};
CHECK_SIZEOF(CCameraManagerGOC, 0x40);
