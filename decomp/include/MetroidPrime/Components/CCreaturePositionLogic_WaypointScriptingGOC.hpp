#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "types.h"

class CCreaturePositionLogic_Waypoint;
class CCreaturePositioningGOC;

class CCreaturePositionLogic_WaypointScriptingGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreaturePositionLogic_WaypointScriptingGOC);

  CCreaturePositionLogic_WaypointScriptingGOC(SGOComponentInfo& info);
  ~CCreaturePositionLogic_WaypointScriptingGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetWaypointToOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  TUniqueId GetInitialWaypointId(const CStateManager& mgr) const;

private:
  bool CacheRequiredComponents(const CStateManager& mgr);
  const CCreaturePositioningGOC* GetCreaturePositioningGOC(const CStateManager& mgr) const;
  CCreaturePositionLogic_Waypoint* GetLogic(const CStateManager& mgr) const;

  TUniqueId mPositioningId;
};
CHECK_SIZEOF(CCreaturePositionLogic_WaypointScriptingGOC, 0x80);
