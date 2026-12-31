#pragma once

#include "Kyoto/Occlusion/COcclusionBuffer.hpp"
#include "Kyoto/Occlusion/CQueryGateState.hpp"
#include "Kyoto/Occlusion/CQueryResults.hpp"

namespace NOcclusion {
enum EQueryData { kQD_QueryData, kQD_MetaData, kQD_GateData }; // guesses
typedef rstl::enum_bit_field< EQueryData, uchar, kQD_GateData > TQueryDataMask; // the name is a guess
} // namespace NOcclusion

// What the scene's occlusion node hands to the render thread.
class COcclusionNodeDataCollection {
public:
  COcclusionNodeDataCollection();
  ~COcclusionNodeDataCollection();

  void PullData(COcclusionNodeDataCollection& from);
  const rstl::rc_ptr< NOcclusion::COcclusionQueryData >& GetQueryData() const;
  const rstl::rc_ptr< NOcclusion::CMetaData >& GetMetaData() const;
  const rstl::rc_ptr< NOcclusion::CCachedGateData >& GetGateData() const;
  const NOcclusion::ESceneQueryUsage& GetQueryDataFlow() const;
  void PushData(COcclusionNodeDataCollection& to);
  bool IsQueryDataValid() const;
  bool HasUpdates() const;
  COcclusionBuffer& OcclusionBuffer();
  const COcclusionBuffer& GetOcclusionBuffer() const;
  const rstl::ncrc_ptr< NOcclusion::CQueryResults >& GetQueryResults() const;
  bool IsValid(NOcclusion::EQueryData data) const;
  bool IsDirty(NOcclusion::EQueryData data) const;
  void SetQueryData(const rstl::rc_ptr< NOcclusion::COcclusionQueryData >& data);
  void SetMetaData(const rstl::rc_ptr< NOcclusion::CMetaData >& data);
  void SetGateData(const rstl::rc_ptr< NOcclusion::CCachedGateData >& data);
  void SetQueryResults(const rstl::ncrc_ptr< NOcclusion::CQueryResults >& results);
  void SetQueryDataFlow(NOcclusion::ESceneQueryUsage usage);

private:
  rstl::rc_ptr< NOcclusion::COcclusionQueryData > mQueryData;
  rstl::rc_ptr< NOcclusion::CMetaData > mMetaData;
  rstl::rc_ptr< NOcclusion::CCachedGateData > mGateData;
  NOcclusion::TQueryDataMask mDirty;
  NOcclusion::TQueryDataMask mValid;
  rstl::ncrc_ptr< NOcclusion::CQueryResults > mQueryResults;
  COcclusionBuffer mOcclusionBuffer;
  NOcclusion::ESceneQueryUsage mQueryDataFlow;
};
CHECK_SIZEOF(COcclusionNodeDataCollection, 0x60);
