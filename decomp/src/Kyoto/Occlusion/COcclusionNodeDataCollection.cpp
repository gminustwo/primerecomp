#include "Kyoto/Occlusion/COcclusionNodeDataCollection.hpp"

using namespace NOcclusion;

COcclusionNodeDataCollection::COcclusionNodeDataCollection() : mQueryDataFlow(kSQU_Scene) {}

COcclusionNodeDataCollection::~COcclusionNodeDataCollection() {}

void COcclusionNodeDataCollection::PullData(COcclusionNodeDataCollection& from) {
  mDirty = from.mDirty;
  if (HasUpdates()) {
    mQueryData = from.mQueryData;
    mMetaData = from.mMetaData;
    mGateData = from.mGateData;
    mValid = from.mValid;
    mQueryDataFlow = from.mQueryDataFlow;
    from.mDirty = TQueryDataMask();
  }
  if (mQueryDataFlow == kSQU_Game) {
    mOcclusionBuffer = from.mOcclusionBuffer;
  }
}

const rstl::rc_ptr< COcclusionQueryData >& COcclusionNodeDataCollection::GetQueryData() const { return mQueryData; }

const rstl::rc_ptr< CMetaData >& COcclusionNodeDataCollection::GetMetaData() const { return mMetaData; }

const rstl::rc_ptr< CCachedGateData >& COcclusionNodeDataCollection::GetGateData() const { return mGateData; }

const ESceneQueryUsage& COcclusionNodeDataCollection::GetQueryDataFlow() const { return mQueryDataFlow; }

void COcclusionNodeDataCollection::PushData(COcclusionNodeDataCollection& to) {
  if (mQueryDataFlow == kSQU_Scene) {
    to.mOcclusionBuffer = mOcclusionBuffer;
    to.mQueryResults = mQueryResults;
  }
}

bool COcclusionNodeDataCollection::IsQueryDataValid() const {
  static const TQueryDataMask skNeeded = TQueryDataMask(1 << kQD_QueryData | 1 << kQD_MetaData);
  return (skNeeded.GetBits() & ~mValid.GetBits()) == 0;
}

bool COcclusionNodeDataCollection::HasUpdates() const { return mDirty.GetBits() != 0; }

bool COcclusionNodeDataCollection::IsValid(EQueryData data) const { return mValid.Has(data); }

bool COcclusionNodeDataCollection::IsDirty(EQueryData data) const { return mDirty.Has(data); }

void COcclusionNodeDataCollection::SetQueryData(const rstl::rc_ptr< COcclusionQueryData >& data) {
  mQueryData = data;
  mDirty.Set(kQD_QueryData, true);
  mValid.Set(kQD_QueryData, bool(mQueryData));
}

void COcclusionNodeDataCollection::SetMetaData(const rstl::rc_ptr< CMetaData >& data) {
  mMetaData = data;
  mDirty.Set(kQD_MetaData, true);
  mValid.Set(kQD_MetaData, bool(mMetaData));
}

void COcclusionNodeDataCollection::SetGateData(const rstl::rc_ptr< CCachedGateData >& data) {
  mGateData = data;
  mDirty.Set(kQD_GateData, true);
  mValid.Set(kQD_GateData, bool(mGateData));
}

COcclusionBuffer& COcclusionNodeDataCollection::OcclusionBuffer() { return mOcclusionBuffer; }

const COcclusionBuffer& COcclusionNodeDataCollection::GetOcclusionBuffer() const { return mOcclusionBuffer; }

void COcclusionNodeDataCollection::SetQueryResults(const rstl::ncrc_ptr< CQueryResults >& results) {
  mQueryResults = results;
}

const rstl::ncrc_ptr< CQueryResults >& COcclusionNodeDataCollection::GetQueryResults() const { return mQueryResults; }

void COcclusionNodeDataCollection::SetQueryDataFlow(ESceneQueryUsage usage) { mQueryDataFlow = usage; }
