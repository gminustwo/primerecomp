#include "Kyoto/Occlusion/CQueryDataManager.hpp"

namespace NOcclusion {

CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryDataBuilder() : mResult(kR_None) {}

CQueryDataManager::CUniqueQueryDataBuilder::~CUniqueQueryDataBuilder() {}

bool CQueryDataManager::CUniqueQueryDataBuilder::IsQueryDataValid() const { return false; }

bool CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::IsValid() const { return false; }

CQueryDataManager::IQueryDataBuilder::EResult
CQueryDataManager::CUniqueQueryDataBuilder::Update(ESceneQueryUsage usage, CQueryDataState& state,
                                                   const COcclusionData& data) {
  if (!state.IsDirty(kRU_QueryData)) {
    mResult = kR_Unchanged;
    return mResult;
  }
  mResult = kR_Changed;
  rstl::rc_ptr< CCachedQueryData > cache;
  cache = rstl::make_rc_ptr< CCachedQueryData >(usage, state, data);
  if (cache->IsValid()) {
    mData = rstl::make_rc_ptr< CUniqueQueryData >(state.GetDataVersion(kRU_QueryData), cache);
  } else {
    mData = rstl::rc_ptr< COcclusionQueryData >();
  }
  return mResult;
}

rstl::rc_ptr< COcclusionQueryData > CQueryDataManager::CUniqueQueryDataBuilder::GetData() const { return mData; }

CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::CUniqueQueryData(
    const TDataVersion& version, const rstl::rc_ptr< CCachedQueryData >& cache)
: COcclusionQueryData(version, cache), mImpl(nullptr) {}

CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::~CUniqueQueryData() {}

void CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::InitializeQuery(uchar& query) const {}

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::SetPathQueryMemory(uchar& query, TDataStream& memory) const {
  return 0;
}

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::GetTomeCount() const { return 1; }

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::GetSize(int tome) const { return 0; }

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::GetSize() const { return 0; }

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::GetObjectCount() const { return 0; }

uint CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::GetOcclusionId(int index) const { return uint(-1); }

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::GetGateCount() const { return 0; }

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::FindGateIndex(uint id) const { return 0; }

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::GetGateStateSize() const { return 0; }

int CQueryDataManager::CUniqueQueryDataBuilder::CUniqueQueryData::GetOcclusionIds(int object, TIdVector& ids) const { return 0; }

CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryDataBuilder() : mCode(kSQC_Success), mResult(kR_None) {}

CQueryDataManager::CStreamQueryDataBuilder::~CStreamQueryDataBuilder() {}

bool CQueryDataManager::CStreamQueryDataBuilder::IsQueryDataValid() const { return mData && mData->CStreamQueryData::IsValid(); }

bool CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::IsValid() const {
  return mImpl != nullptr && GetQueryDataCache() && GetQueryDataCache()->IsValid() &&
         (GetVersion().first != uint(-1) || GetVersion().second != uint(-1));
}

CQueryDataManager::IQueryDataBuilder::EResult
CQueryDataManager::CStreamQueryDataBuilder::Update(ESceneQueryUsage usage, CQueryDataState& state,
                                                   const COcclusionData& data) {
  if (state.IsDirty(kRU_QueryData)) {
    rstl::rc_ptr< CCachedQueryData > cache;
    if (IsQueryDataValid()) {
      cache = rstl::make_rc_ptr< CCachedQueryData >(usage, state, data, *mData->GetQueryDataCache());
    } else {
      cache = rstl::make_rc_ptr< CCachedQueryData >(usage, state, data);
    }
    if (cache->IsValid()) {
      cache->GetUniqueImplPtrs(mImplPtrs);
      BuildQueryData(state, cache);
      mResult = kR_Failed;
    }
  } else if (IsQueryDataValid() && mResult == kR_Changed) {
    mResult = kR_Unchanged;
  }
  return mResult;
}

void CQueryDataManager::CStreamQueryDataBuilder::BuildQueryData(CQueryDataState& state,
                                                                const rstl::rc_ptr< CCachedQueryData >& cache) {}

rstl::rc_ptr< COcclusionQueryData > CQueryDataManager::CStreamQueryDataBuilder::GetData() const { return mData; }

CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::CStreamQueryData(
    uchar* impl, const TDataVersion& version, const rstl::rc_ptr< CCachedQueryData >& cache)
: COcclusionQueryData(version, cache), mImpl(impl) {}

CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::~CStreamQueryData() {}

void CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::InitializeQuery(uchar& query) const {}

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::SetPathQueryMemory(uchar& query, TDataStream& memory) const {
  return 0;
}

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetTomeCount() const { return 0; }

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetSize(int tome) const { return 0; }

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetSize() const { return 0; }

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetObjectCount() const { return 0; }

uint CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetOcclusionId(int index) const { return 0; }

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetGateCount() const { return 0; }

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::FindGateIndex(uint id) const { return 0; }

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetGateStateSize() const { return 0; }

int CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetOcclusionIds(int object, TIdVector& ids) const { return 0; }

uchar* CQueryDataManager::CStreamQueryDataBuilder::CStreamQueryData::GetImplPtr() const { return mImpl; }

CQueryDataManager::CDefaultStateController::CDefaultStateController() {}

void CQueryDataManager::CDefaultStateController::AppendArea(ESceneQueryUsage usage, uchar area,
                                                            const COcclusionData& data) {
  if (!data.IsValid(usage)) {
    return;
  }
  mTrackers[kRU_Areas].UpdateResourceState(area, kRS_Added);
  const TIdVector& ids = data.GetAreaData(area).GetTomeIds();
  for (TIdVector::const_iterator it = ids.begin(); it != ids.end(); ++it) {
    const CQueryData* const queryData = data.FindQueryData(usage, *it);
    if (queryData != nullptr && queryData->GetSize() != 0) {
      mTrackers[kRU_QueryData].UpdateResourceState(queryData->GetResourceIndex(), kRS_Added);
    }
  }
}

bool CQueryDataManager::CDefaultStateController::RemoveArea(ESceneQueryUsage usage, uchar area,
                                                            const COcclusionData& data) {
  if (mAreaId == area) {
    Clear();
    return true;
  }
  if (data.IsValid(usage)) {
    mTrackers[kRU_Areas].UpdateResourceState(area, kRS_Removed);
    const TIdVector& ids = data.GetAreaData(area).GetTomeIds();
    for (TIdVector::const_iterator it = ids.begin(); it != ids.end(); ++it) {
      const CQueryData* const queryData = data.FindQueryData(usage, *it);
      if (queryData != nullptr && queryData->GetSize() != 0) {
        mTrackers[kRU_QueryData].UpdateResourceState(queryData->GetResourceIndex(), kRS_Removed);
      }
    }
  }
  return false;
}

CQueryDataManager::CQueryDataManager() : mUsage(kSQU_Invalid) {}

bool CQueryDataManager::IsBuilderValid() const { return bool(mBuilder); }

bool CQueryDataManager::IsValid() const {
  return IsBuilderValid() && IsDataValid(kQD_QueryData) && IsDataValid(kQD_MetaData);
}

bool CQueryDataManager::IsDataValid(EQueryData data) const { return mValid.Has(data); }

bool CQueryDataManager::HasUpdates() const { return mDirty.GetBits() != 0; }

bool CQueryDataManager::IsDataDirty(EQueryData data) const { return mDirty.Has(data); }

void CQueryDataManager::NewResource(ESceneQueryUsage usage, uchar area, const CObjectId& id,
                                    const COcclusionData& data) {
  mUsage = usage;
  Invalidate();
  const EQueryDataUsage type = data.GetQueryDataType();
  mState = rstl::make_ncrc_ptr< CDefaultStateController >();
  mState->NewResource(mUsage, area, id, data);
  mGateState.NewResource(area, id, data);
  if (mState->IsValid()) {
    if (unique_data_type(type)) {
      mBuilder = rstl::make_ncrc_ptr< CUniqueQueryDataBuilder >();
    } else {
      mBuilder = rstl::make_ncrc_ptr< CStreamQueryDataBuilder >();
    }
  }
}

void CQueryDataManager::AppendArea(uchar area, const COcclusionData& data) {
  if (data.IsValid(mUsage)) {
    mState->AppendArea(mUsage, area, data);
    mGateState.AppendArea(area, data);
  }
}

bool CQueryDataManager::RemoveArea(uchar area, const COcclusionData& data, COcclusionNodeDataCollection& nodeData) {
  if (!data.IsValid(mUsage) || mState->RemoveArea(mUsage, area, data)) {
    Invalidate();
    mDirty = TQueryDataMask(0xff);
    UpdateData(data, nodeData);
    return true;
  }
  mGateState.RemoveArea(area);
  return false;
}

void CQueryDataManager::Invalidate() {
  mBuilder = rstl::ncrc_ptr< IQueryDataBuilder >();
  mState = rstl::ncrc_ptr< CQueryDataState >();
  mQueryData = rstl::rc_ptr< COcclusionQueryData >();
  mMetaData = rstl::rc_ptr< CMetaData >();
  mGateData = rstl::rc_ptr< CCachedGateData >();
  mGateState.Clear();
  mDirty = TQueryDataMask();
  mValid = TQueryDataMask();
}

TQueryDataMask CQueryDataManager::UpdateData(const COcclusionData& data, COcclusionNodeDataCollection& nodeData) {
  if (mDirty.Has(kQD_QueryData)) {
    UpdateQueryData(nodeData);
  }
  if (mDirty.Has(kQD_MetaData)) {
    UpdateMetaData(data, nodeData);
  }
  if (mDirty.Has(kQD_GateData)) {
    UpdateGateData(nodeData);
  }
  const TQueryDataMask updated = mDirty;
  mDirty = TQueryDataMask();
  return updated;
}

TQueryDataMask CQueryDataManager::Update(const COcclusionData& data, COcclusionNodeDataCollection& nodeData) {
  static const TQueryDataMask skAll = TQueryDataMask(0xff);
  if ((!data.IsValid(mUsage) || !mBuilder) && mValid.GetBits() != 0) {
    Invalidate();
    mDirty = skAll;
  } else {
    mState->Update();
    mDirty = mBuilder->Update(mUsage, *mState, data) == IQueryDataBuilder::kR_Changed ? skAll : TQueryDataMask();
    if (!HasUpdates() && IsDataValid(kQD_QueryData)) {
      if (IsDataValid(kQD_MetaData) && mState->IsDirty(kRU_Areas)) {
        mMetaData->UpdateAreaMask(mState->GetResourceIndexMask(kRU_Areas));
        mDirty.Set(kQD_MetaData, true);
      }
      if (IsDataValid(kQD_GateData) && mGateState.HasGateUpdates()) {
        mGateState.UpdateCachedGateStates(*mQueryData, *mGateData);
        mDirty.Set(kQD_GateData, true);
      }
    }
    mState->ResetDeltas();
  }
  return UpdateData(data, nodeData);
}

void CQueryDataManager::PostLoadAreaUpdate(uchar area) {
  if (IsBuilderValid()) {
    mGateState.PostLoadAreaUpdate(area);
  }
}

void CQueryDataManager::RegisterGate(uint id, bool open) { mGateState.RegisterGate(id, EGateState(open)); }

void CQueryDataManager::UpdateGateState(uint id, bool open) { mGateState.SetGateState(id, EGateState(open)); }

rstl::rc_ptr< COcclusionQueryData > CQueryDataManager::GetQueryData() const { return mQueryData; }

rstl::rc_ptr< CMetaData > CQueryDataManager::GetMetaData() const { return mMetaData; }

rstl::rc_ptr< CCachedGateData > CQueryDataManager::GetGateData() const { return mGateData; }

void CQueryDataManager::UpdateQueryData(COcclusionNodeDataCollection& nodeData) {
  mQueryData = mBuilder ? mBuilder->GetData() : rstl::rc_ptr< COcclusionQueryData >();
  mValid.Set(kQD_QueryData, bool(mQueryData));
  if (mUsage == kSQU_Scene) {
    nodeData.SetQueryData(mQueryData);
  }
}

void CQueryDataManager::UpdateMetaData(const COcclusionData& data, COcclusionNodeDataCollection& nodeData) {
  if (IsDataDirty(kQD_QueryData)) {
    mMetaData = IsDataValid(kQD_QueryData)
                    ? rstl::make_rc_ptr< CMetaData >(mUsage, mQueryData, data, mState->GetResourceIndexMask(kRU_Areas))
                    : rstl::rc_ptr< CMetaData >();
  }
  mValid.Set(kQD_MetaData, bool(mMetaData));
  if (mUsage == kSQU_Scene) {
    nodeData.SetMetaData(mMetaData);
  }
}

void CQueryDataManager::UpdateGateData(COcclusionNodeDataCollection& nodeData) {
  if (IsDataDirty(kQD_QueryData)) {
    mGateData = IsDataValid(kQD_QueryData) ? rstl::make_rc_ptr< CCachedGateData >(*mQueryData)
                                           : rstl::rc_ptr< CCachedGateData >();
  }
  mValid.Set(kQD_GateData, bool(mGateData));
  if (mUsage == kSQU_Scene) {
    nodeData.SetGateData(mGateData);
  }
}

const TBits& CQueryDataManager::GetAreaMask() const { return mState->GetResourceIndexMask(kRU_Areas); }

CQueryDataManager::IQueryDataBuilder::~IQueryDataBuilder() {}

} // namespace NOcclusion
