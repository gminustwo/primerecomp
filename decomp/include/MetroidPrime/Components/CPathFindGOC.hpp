#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/PathFinding/CPathFindPathAvoidance.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFind.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAABox;
class CPFArea;
class CPathFindPointSearch;

// What a creature needs to find its way: a search, set up as the level's file says, and where it is.
class CPathFindGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPathFindGOC);

  CPathFindGOC(SGOComponentInfo& info);
  ~CPathFindGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DumpNavMeshInfo(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DebugSearchPath(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);
  void CreatePathFindSearch(CStateManager& mgr);
  void HandleOnTargetChanged(CStateManager& mgr, TUniqueId target);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void OnPathFindAreaUnload(CStateManager& mgr, const CPFArea& area);
  void NotifyPathSearchResult(EPathSearchResult result);
  void SetArea(const CPFArea* area) const;
  void TryUpdateHeightOfFloor(CStateManager& mgr, EAITaskScheduling scheduling);
  void UpdatePathFindSearchArea(CStateManager& mgr);
  void UpdateOffMeshTime(CStateManager& mgr);
  rstl::single_ptr< ISlot > ConnectDeletingCallback(TFunctorR< void, CStateManager& > callback);

  const CVector3f& GetTranslation() const;
  float GetLookAheadDistance() const;
  void RestoreObstructionFlags(); // as the level's file has them; the same for the next two
  void RestoreCreatureFilterFlags();
  void RestoreRegionFlags();
  void AdjustCreatureUp(const CStateManager& mgr, CVector3f& position, const CEntityGOC* target,
                        rstl::optional_object< float > height) const;
  bool FacingPoint2D(const CVector3f& point, float angle) const;

  // Regions that others keep out of. They do nothing unless the level's file asks for it.
  void ClearMyPath(int area); // -1 for all
  void MarkMyPath();
  void MarkMySpot();
  void MarkThisSpot(const CVector3f& position);
  void MarkThisArea(const CAABox& box);
  bool IsThisSpotMarked(const CVector3f& position) const;

  // The game inlines these; the names are guesses.
  inline CPathFindSearch* GetSearch() const { return mSearch.get(); }
  inline CPathFindPointSearch* GetPointSearch() const { return mPointSearch.get(); }
  inline const SLdrPathFind& GetData() const { return Properties< SLdrPathFind >(); }
  inline const SLdrPathFindNavigationParameters& GetNavigationParameters() const {
    return Properties< SLdrPathFind >().mPathFindNavigationParameters;
  }
  inline bool IsPathFinding() const { return mIsPathFinding; }
  inline void SetIsPathFinding(bool pathFinding) { mIsPathFinding = pathFinding; }
  inline uint GetPathMeshAvoidanceFlags() const { return mPathMeshAvoidanceFlags; }
  inline uint GetAvoidanceFilter() const {
    return mAvoidanceFilterOverride.valid() ? *mAvoidanceFilterOverride : mAvoidanceFilter;
  }
  inline void SetAvoidanceFilterOverride(const rstl::optional_object< uint >& filter) {
    mAvoidanceFilterOverride = filter;
  }
  inline float GetMinimumJumpDistance2D() const { return mMinimumJumpDistance2D; }
  inline float GetJumpLookAhead() const { return mJumpLookAhead; }
  inline float GetOffMeshTime() const { return mOffMeshTime; }
  inline void SetLookAheadLimits(float shortest, float longest) {
    mShortestLookAhead = shortest;
    mLongestLookAhead = longest;
  }
  inline void SetLongestLookAhead(float distance) { mLongestLookAhead = distance; }
  inline bool CanTurnOnTheSpot() const { return mSearch->IsInAir() ? mCanTurnInAir : mCanTurnOnGround; }

private:
  inline void ResetState();
  inline void ResetAvoidanceFilter();
  inline void CancelRequest(CStateManager& mgr, rstl::optional_object< CAITaskRequest >& request);
  inline CAITaskRequest RequestTask(CStateManager& mgr, EAITaskType type, float shortest, float longest) const;

  // The names of the fields are guesses.
  TFrameSignal::slot mBeforeThinkSlot;
  rstl::single_ptr< ISlot > mPathFindAreaUnloadedSlot;
  TSignalR< void, CStateManager& > mDeleting;
  rstl::single_ptr< CPathFindSearch > mSearch;
  rstl::single_ptr< CPathFindPointSearch > mPointSearch;
  rstl::optional_object< CPathFindPathAvoidance > mPathAvoidance;
  TUniqueId mTargetId;
  rstl::optional_object< CAITaskRequest > mHeightOfFloorRequest;
  rstl::optional_object< CAITaskRequest > mOffMeshRequest;
  rstl::optional_object< CAITaskRequest > mSearchAreaRequest;
  rstl::optional_object< float > mHeightOfFloor;
  float mShortestLookAhead;
  float mLongestLookAhead;
  float mMinimumJumpDistance2D;
  float mJumpLookAhead;
  float mOffMeshTime;
  uint mPathMeshAvoidanceFlags; // what it marks a region on its way with
  uint mAvoidanceFilter;        // what it keeps out of
  rstl::optional_object< uint > mAvoidanceFilterOverride;
  bool mIsPathFinding;
  bool mIsOffMesh;
  bool mCanTurnOnGround;
  bool mCanTurnInAir;

  friend struct SPathFindGOCLayout;
};
CHECK_SIZEOF(CPathFindGOC, 0x200);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPathFindGOCLayout {
  CHECK_OFFSETOF(CPathFindGOC, mPathFindAreaUnloadedSlot, 0x80);
  CHECK_OFFSETOF(CPathFindGOC, mSearch, 0xb0);
  CHECK_OFFSETOF(CPathFindGOC, mPathAvoidance, 0xc0);
  CHECK_OFFSETOF(CPathFindGOC, mTargetId, 0x178);
  CHECK_OFFSETOF(CPathFindGOC, mSearchAreaRequest, 0x1ac);
  CHECK_OFFSETOF(CPathFindGOC, mHeightOfFloor, 0x1c4);
  CHECK_OFFSETOF(CPathFindGOC, mPathMeshAvoidanceFlags, 0x1e0);
  CHECK_OFFSETOF(CPathFindGOC, mIsPathFinding, 0x1f0);
};
#pragma clang diagnostic pop
