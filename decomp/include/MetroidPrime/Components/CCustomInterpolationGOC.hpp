#pragma once

#include "MetroidPrime/Cameras/NCameraInterpolation.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrCameraInterpolation;

// How to get from a hint's camera to another's, when not in the usual way.
class CCustomInterpolationGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCustomInterpolationGOC);

  CCustomInterpolationGOC(SGOComponentInfo& info);
  ~CCustomInterpolationGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_InterpolateToCurrentCamera(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool IsLinkedToDestinationCameraHint(const CStateManager& mgr, TUniqueId hint) const;
  TUniqueId GetPositionPathControlId(const CStateManager& mgr) const;
  TUniqueId GetOrientationPathControlId(const CStateManager& mgr) const;
  TUniqueId GetRotationPointId(const CStateManager& mgr) const;
  NCameraInterpolation::SInterpolationData GetInterpolationData() const;
};
CHECK_SIZEOF(CCustomInterpolationGOC, 0x40);
