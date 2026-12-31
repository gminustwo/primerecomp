#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CPFArea;
class ISlot;

// Links the path finding areas of two rooms at the door between them. Each side of the door has one, which makes the way out
// of its own room.
class CNavigationMeshDockGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNavigationMeshDockGOC);

  CNavigationMeshDockGOC(SGOComponentInfo& info);
  ~CNavigationMeshDockGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ClearObstruction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetObstructed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThinkCallback(CStateManager& mgr, float dt);

  void OnPathFindAreaUnloadCallback(CStateManager& mgr, const CPFArea& area);
  // Takes this side's link away, or if the area is one of the two that the link joins.
  void RemovePathFindAreaLink(CStateManager& mgr);
  void RemovePathFindAreaLink(CStateManager& mgr, const CPFArea& area);
  CNavigationMeshDockGOC* PairedNavigationMeshDock(CStateManager& mgr);
  const CNavigationMeshDockGOC* GetPairedNavigationMeshDock(const CStateManager& mgr) const;
  void TryToFindAreaId(CStateManager& mgr);
  void SetupPathFindAreaLinkToDock(CStateManager& mgr, const CNavigationMeshDockGOC& dock);
  int GetPathFindAreaIdAtWaypoint(CStateManager& mgr, TUniqueId waypoint);
  void SetObstructed(CStateManager& mgr);

private:
  inline bool IsLinkComplete() const { return mAreaId != -1 && mLinkId != -1; }

  TFrameSignal::slot mBeforeThinkCallbackSlot;
  rstl::single_ptr< ISlot > mAreaUnloadSlot;
  TUniqueId mDockId;     // the CDockGOC of this side
  TUniqueId mWaypointId; // what stands where the link begins
  rstl::single_ptr< CPathFindSearch > mSearch;
  int mAreaId; // -1 until they are known
  int mLinkId;
  rstl::optional_object< int > mTriedInFrame; // when the last room was loaded at the last attempt
  bool mObstructed;
  bool mLinked;
  char xb0_[0x10]; // nothing uses it
};
CHECK_SIZEOF(CNavigationMeshDockGOC, 0xc0);
