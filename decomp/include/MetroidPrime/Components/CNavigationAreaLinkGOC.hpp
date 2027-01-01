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
class CPFRegion;
class ISlot;

// A link from one path finding area to another, set between two objects, and back if it is wanted. It moves along with them.
class CNavigationAreaLinkGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNavigationAreaLinkGOC);

  CNavigationAreaLinkGOC(SGOComponentInfo& info);
  ~CNavigationAreaLinkGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ClearObstructed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetObstructed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForceSetupLinks(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);

  void OnPathFindAreaUnload(CStateManager& mgr, const CPFArea& area);
  void OnPathFindDynamicRegionAdded(const CPFArea& area, const CPFRegion& region);
  void OnPathFindDynamicRegionRemoved(const CPFArea& area, const CPFRegion& region);
  void RemovePathFindAreaLinks(CStateManager& mgr);
  void RemovePathFindAreaLinks(CStateManager& mgr, const CPFArea& area); // if it is one of the two
  void TryToFindAreaIds(CStateManager& mgr);
  void SetupPathFindAreaLinks(CStateManager& mgr);
  int GetPathFindAreaIdAtWaypoint(CStateManager& mgr, TUniqueId waypoint);

private:
  // The names are guesses.
  inline bool AreAreasKnown() const { return mSourceArea != -1 && mTargetArea != -1; }
  inline void ForgetAreas() {
    mSourceArea = -1;
    mTargetArea = -1;
  }
  bool HasMoved(const CEntityGOC& entity, const CPFArea* area, const rstl::optional_object< CVector3f >& lastAR,
                const rstl::optional_object< CVector3f >& lastWR) const;
  void SetLinksObstructed(CStateManager& mgr, bool setUp);
  void OnDynamicRegionChange(const CPFArea& area, const CPFRegion& region);

  CStateManager* mStateManager;
  TFrameSignal::slot mBeforeThinkSlot;
  TUniqueId mSourceId; // what stands at its two ends
  TUniqueId mTargetId;
  rstl::single_ptr< CPathFindSearch > mSearch;
  int mLinkedSourceArea; // those of the links that were made last
  int mSourceArea;       // -1 until they are known
  int mLinkedTargetArea;
  int mTargetArea;
  int mSourceRegion;
  int mTargetRegion;
  int mLinkId;
  int mReturnLinkId;
  CStringCRC32 mName;
  rstl::single_ptr< ISlot > mAreaUnloadSlot;
  rstl::single_ptr< ISlot > mSourceRegionAddedSlot;
  rstl::single_ptr< ISlot > mSourceRegionRemovedSlot;
  rstl::single_ptr< ISlot > mTargetRegionAddedSlot;
  rstl::single_ptr< ISlot > mTargetRegionRemovedSlot;
  rstl::optional_object< int > mTriedInFrame; // when the last room was loaded at the last attempt
  rstl::optional_object< CVector3f > mSourcePointAR; // where the two stood then
  rstl::optional_object< CVector3f > mTargetPointAR;
  rstl::optional_object< CVector3f > mSourcePointWR;
  rstl::optional_object< CVector3f > mTargetPointWR;
  bool mObstructed;
  bool mLinked;
};
CHECK_SIZEOF(CNavigationAreaLinkGOC, 0x180);
