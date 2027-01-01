#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CLineSeg.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/set.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CPFArea;

// Closes the ground its boxes stand on for path finding, also while they move: regions they only touch are split along
// their edges, and put together again when they leave.
class CNavigationMeshDynamicObstructionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNavigationMeshDynamicObstructionGOC);

  CNavigationMeshDynamicObstructionGOC(SGOComponentInfo& info);
  ~CNavigationMeshDynamicObstructionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetNewRegionOwnerEntity(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetObstructed(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearObstructed(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);
  void OnPathFindAreaUnload(CStateManager& mgr, const CPFArea& area);
  void OnPathFindRegionRevertedToStatic(const CPFArea& area, int region);
  void TrySetObstructed(CStateManager& mgr);
  void SetObstructed(CStateManager& mgr);
  void ClearObstructed(CStateManager& mgr);
  void CancelSplitRegionRequest(CStateManager& mgr);
  void FindRegions(CStateManager& mgr);
  void SplitRegion(CStateManager& mgr, int region);
  bool IsPointInside(const CVector3f& point) const;
  TUniqueId GetObstructingEntityUniqueId() const;

private:
  typedef rstl::reserved_vector< CLineSeg, 4 > TBoxEdges;
  typedef rstl::fixed_allocator< 32, 32 > TRevertedAllocator;

  inline bool IsTimeToSplit(CStateManager& mgr);

  TFrameSignal::slot mBeforeThinkSlot;
  TUniqueId mPhysicsId;
  TPrimitiveShapeList mShapes;
  rstl::vector< COBBox > mBoxes; // the shapes, those that are boxes
  rstl::vector< TBoxEdges > mBoxEdges; // of their undersides
  CPFArea* mPathFindArea;
  rstl::single_ptr< ISlot > mAreaUnloadSlot;
  uint mRegionFlags;
  rstl::reserved_vector< int, 32 > mContainedRegions;
  rstl::reserved_vector< int, 32 > mClippedRegions;
  rstl::set< int, rstl::less< int >, TRevertedAllocator > mRevertedRegions; // to be split again
  TRevertedAllocator::memory mRevertedMemory;
  rstl::single_ptr< ISlot > mRegionRevertedSlot;
  rstl::optional_object< CAITaskRequest > mSplitRequest;
  rstl::optional_object< CVector3f > mObstructedPosition; // where it was when the regions were split
  rstl::optional_object< CVector3f > mLastPosition;
  float mTimeAtRest;
  TUniqueId mOwnerId; // the entity that obstructs them; this one if it isn't set
  bool mObstructed;
  bool mShouldBeObstructed;
};
CHECK_SIZEOF(CNavigationMeshDynamicObstructionGOC, 0x780);
