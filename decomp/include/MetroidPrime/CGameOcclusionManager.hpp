#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/COcclusionResourceData.hpp"
#include "Kyoto/Occlusion/COcclusionQuery.hpp"
#include "Kyoto/Occlusion/CQueryDataManager.hpp"
#include "Kyoto/Occlusion/NOcclusion.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "types.h"

class CAABox;
class CGameObjectComponent;
class CObjectId;
class COcclusionContextSceneNodeProxy;
class CStateManager;

// What of the rooms can't be seen from where the camera is.
class CGameOcclusionManager {
public:
  enum EVisibleState { kVS_Outside, kVS_InFrustum, kVS_Visible, kVS_Hidden }; // guesses

  CGameOcclusionManager(CStateManager& mgr);
  ~CGameOcclusionManager();

  bool IsSceneDataValid(NOcclusion::ESceneQueryUsage usage) const;
  bool IsNodeValid() const;
  bool ResultsValid(const CStateManager& mgr, uint id) const;
  const NOcclusion::COcclusionData& GetOcclusionData() const;
  void AddOcclusionAreaWithResource(const CStateManager& mgr, const TAreaId& area, const CObjectId& asset,
                                    const CObjectId& data, const CToken& token);
  bool InitOcclusionSceneData(const NOcclusion::COcclusionData& data, uchar area, const CObjectId& id);
  void AddOcclusionArea(const TAreaId& area, const CObjectId& asset);
  void RemoveOcclusionArea(const TAreaId& area);
  void ClearOcclusionSceneData(COcclusionNodeDataCollection& nodeData);
  void QueryGameVisibility(CStateManager& mgr);
  bool CanPerformPortalQuery() const;
  void UpdateGameQueryData();
  bool HasValidOcclusionBuffer() const;
  const COcclusionBuffer& GetOcclusionBuffer() const;
  uint GetOcclusionId(const CGameObjectComponent& component, const TAreaId& area, NOcclusion::ENodeType type) const;
  void PostAreaLoadUpdate(const TAreaId& area);
  void RegisterOcclusionGate(uint id, bool open);
  void UpdateGateState(uint id, bool open);
  bool CanPerformQueries() const;
  NOcclusion::EQueryResult PerformLineSegmentsQuery(const rstl::vector< CVector3f >& points,
                                                    NOcclusion::ESegmentTest test);
  NOcclusion::EQueryResult PerformShortestPathQuery(const CVector3f& from, const CVector3f& to, float radius,
                                                    float& length);
  NOcclusion::EQueryResult PerformShortestPathQuery(const CVector3f& from, const CVector3f& to, float radius,
                                                    NOcclusion::SPathQueryResult& result);
  bool IsVisible(const CAABox& box) const;
  bool IsVisible(const CStateManager& mgr, const CAABox& box) const;
  bool IsFullyVisible(const CStateManager& mgr, const CAABox& box) const;
  EVisibleState GetVisibleState(const CStateManager& mgr, const CAABox& box) const;
  EVisibleState GetVisibleState(const CStateManager& mgr, const CAABox& box, uint id) const;
  bool GetNearVisibleMask(uint id, NOcclusion::TPrevisBoundsMask& mask) const; // false when nothing is known
  void AddOcclusionArea(const CStateManager& mgr, const TAreaId& area, const CObjectId& asset, const CObjectId& data,
                        const rstl::optional_object< CToken >& token);

private:
  typedef rstl::pair< TAreaId, uchar > TArea; // a room and its number in the data; the name is a guess

  rstl::optional_object< TLockedToken< COcclusionResourceData > > mResource; // nothing ever sets it
  rstl::ncrc_ptr< COcclusionContextSceneNodeProxy > mNode;                   // nor this
  rstl::reserved_vector< rstl::ncrc_ptr< NOcclusion::CQueryDataManager >, NOcclusion::kSQU_Count > mDataManagers;
  rstl::vector< TArea > mAreas;
  NOcclusion::CGameOcclusionQuery mQuery;
  NOcclusion::EPortalQueryType mPortalQueryType;
  NOcclusion::EQueryResult mPortalResult;
  rstl::ncrc_ptr< NOcclusion::CQueryResults > mGameResults;
  NOcclusion::TIndexVector mVisibleObjects;
  rstl::ncrc_ptr< NOcclusion::CQueryResults > mResults; // those in use: the picture's or its own
  // The names of these are guesses.
  bool mQueryValid : 1;
  bool mGameQueries : 1; // it asks its own questions
  bool mSceneDataValid : 1;
  bool mEnabled : 1;
};
CHECK_SIZEOF(CGameOcclusionManager, 0x100);
