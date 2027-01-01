#pragma once

#include "MetroidPrime/Components/CCameraTargetBaseGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// The camera target of an object that a camera hint is linked to but that has none of its own.
class CGeneratedCameraTargetGOC : public CCameraTargetBaseGOC {
public:
  COMPONENT_CASTS(CGeneratedCameraTargetGOC);

  static TUniqueId AddToEntity(CStateManager& mgr, CEntityGOC& entity);

  CGeneratedCameraTargetGOC(SGOComponentInfo& info);
  ~CGeneratedCameraTargetGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  ETargetPriority GetTargetPriority(const CStateManager& mgr) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CGeneratedCameraTargetGOC, 0x280);
