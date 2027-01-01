#include "Kyoto/Occlusion/CSceneQueryContext.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Occlusion/NOcclusionUtil.hpp"
#include "rstl/algorithm.hpp"

namespace NOcclusion {

void set_portal_query_flags(TQueryFlags& flags, TQueryFlagStates& states) {
  if (NRenderDebugDefaults::skUseNearPlanePortalQueries) {
    flags.Set(kQF_NearPlanePortals, true);
    states.Set(kQS_Set, true);
  }
  if (NRenderDebugDefaults::skNoOcclusionObjectOptimization) {
    flags.Set(kQF_NoObjectOptimization, true);
    states.Set(kQS_Set, true);
  }
}

EQueryResult get_any_hit_test_result(const rstl::vector< uchar >& hits) { return kQR_No; }

EQueryResult get_no_hits_test_result(const rstl::vector< uchar >& hits) { return kQR_Yes; }

EQueryResult get_all_hit_test_result(const rstl::vector< uchar >& hits) { return kQR_Yes; }

EQueryResult get_segment_test_result(ESegmentTest test, const rstl::vector< uchar >& hits) {
  switch (test) {
  case kST_NoHits:
    return get_no_hits_test_result(hits);
  case kST_AnyHit:
    return get_any_hit_test_result(hits);
  case kST_AllHit:
    return get_all_hit_test_result(hits);
  }
  return kQR_BadTest;
}

void init_path_nodes(const uchar& path, rstl::vector< SPathQueryResult::SNode >& nodes) {}

CQueryIdManager::CQueryIdManager() : mQueryDataCount(0), mQueryDataIds(3), mOcclusionCount(0), mOcclusionIds(2) {}

bool CQueryIdManager::IsValid() const { return mQueryDataCount > 0 && mOcclusionCount > 0; }

void CQueryIdManager::InitQueryDataIds(int count) {
  mQueryDataCount = count;
  mQueryDataIds[kQI_First].resize_uninitialized(ulong(long(count)));
  mQueryDataIds[kQI_Second].resize_uninitialized(ulong(long(mQueryDataCount)));
  mQueryDataIds[kQI_Count].resize_uninitialized(ulong(long(mQueryDataCount)));
}

void CQueryIdManager::InitOcclusionIds(int count) {
  mOcclusionCount = count;
  if (count > 0) {
    mOcclusionIds[kQI_First].resize_uninitialized(ulong(long(count)));
    mOcclusionIds[kQI_Second].resize_uninitialized(ulong(long(count)));
  }
}

const TIndexVector& CQueryIdManager::GetQueryDataIds(EQueryId id) const { return mQueryDataIds[ulong(long(id))]; }

TIndexVector& CQueryIdManager::QueryDataIds(EQueryId id) { return mQueryDataIds[ulong(long(id))]; }

const TIdVector& CQueryIdManager::GetOcclusionIds(EQueryId id) const { return mOcclusionIds[ulong(long(id))]; }

TIdVector& CQueryIdManager::OcclusionIds(EQueryId id) { return mOcclusionIds[ulong(long(id))]; }

bool CQueryIdManager::ProcessQueryDataIds(EQueryMethod method, bool success) {
  TIndexVector& all = mQueryDataIds[kQI_Count];
  if (success) {
    if (method == kQM_Single) {
      return !all.empty();
    }
    if (method == kQM_Multithreaded) {
      const TIndexVector& first = mQueryDataIds[kQI_First];
      const TIndexVector& second = mQueryDataIds[kQI_Second];
      all.clear();
      all.resize_uninitialized(ulong(long(mQueryDataCount)));
      // With nothing in either half, the count stays as if everything could be seen.
      if (!first.empty() || !second.empty()) {
        const TIndexVector::iterator end =
            rstl::set_union(first.begin(), first.end(), second.begin(), second.end(), all.begin());
        all.resize_uninitialized(ulong(end - all.begin()));
      }
      return !all.empty();
    }
  }
  all.clear();
  return !all.empty();
}

bool CQueryIdManager::ProcessOcclusionIds(EQueryMethod method, bool success, CQueryResults& results) {
  switch (method) {
  case kQM_Single:
    return results.RecordResults(mQueryDataIds[kQI_Count], success);
  case kQM_Multithreaded:
    return results.RecordResults(mOcclusionIds, success);
  default:
    return false;
  }
}

bool CQueryIdManager::ProcessOcclusionIdsMT(EQueryType type, EQueryId id,
                                            const rstl::vector< TIdVector, TAllocator >& idsOfObjects) {
  const TIndexVector& objects = mQueryDataIds[kQI_Count];
  TIdVector& ids = mOcclusionIds[ulong(long(id))];
  const int half = objects.size() >> 1;
  const int count = id == kQI_First ? half : objects.size() - half;
  ids.clear();
  if (count != 0) {
    const TIndexVector::const_iterator first = objects.begin() + (id == kQI_First ? 0 : half);
    const TIndexVector::const_iterator last = first + count;
    for (TIndexVector::const_iterator it = first; it != last; ++it) {
      const TIdVector& more = idsOfObjects[ulong(long(*it))];
      ids.insert_into(ids.end(), ulong(long(more.size())), more.begin());
    }
    rstl::sort(ids.begin(), ids.end());
  }
  return true;
}

SPathQueryResult::SPathQueryResult() : x0_(0.0f) {}

COcclusionQuery::COcclusionQuery() : mCode(kQC_None), mAccurateDistance(48.0f), mValid(false), mGateDataValid(false) {}

COcclusionQuery::~COcclusionQuery() {}

bool COcclusionQuery::UpdateQueryData(const rstl::rc_ptr< COcclusionQueryData >& data) {
  mQueryData = rstl::rc_ptr< COcclusionQueryData >();
  mGateData = rstl::rc_ptr< CCachedGateData >();
  mCode = kQC_None;
  mValid = false;
  mGateDataValid = false;
  if (data.get() != nullptr && data->IsValid()) {
    if (mImpl.get() == nullptr) {
      mImpl.reset(NEW uchar(0));
    }
    mQueryData = data;
    mValid = true;
  } else {
    mValid = false;
    mQueryData = rstl::rc_ptr< COcclusionQueryData >();
    mGateData = rstl::rc_ptr< CCachedGateData >();
  }
  return mValid;
}

void COcclusionQuery::InitializeQuery() {}

bool COcclusionQuery::UpdateGateData(const rstl::rc_ptr< CCachedGateData >& data) {
  mGateData = rstl::rc_ptr< CCachedGateData >();
  mGateDataValid = false;
  return mGateDataValid;
}

bool COcclusionQuery::IsValid() const { return mValid; }

int COcclusionQuery::GetObjectCount() const { return mValid ? mQueryData->GetObjectCount() : 0; }

void COcclusionQuery::SetAccurateDistance(float distance) { mAccurateDistance = distance; }

EQueryCode COcclusionQuery::GetQueryCode() const { return mCode; }

const TDataVersion& COcclusionQuery::GetQueryDataVersion() const {
  static const uint skNoVersion[2] = {uint(-1), uint(-1)};
  return reinterpret_cast< const TDataVersion& >(skNoVersion);
}

EQueryResult COcclusionQuery::QueryLineSegments(const rstl::vector< CVector3f >& points, ESegmentTest test) {
  return kQR_NotDone;
}

bool COcclusionQuery::QueryShortestPath(const CVector3f& from, const CVector3f& to, float radius, uchar& path) {
  return code_valid(mCode);
}

bool COcclusionQuery::QueryPortalViewNoBuffer(const CQueryCamera& camera, TIndexVector& objects, uint flags) {
  return false;
}

bool COcclusionQuery::QueryPortalViewBuffered(const CQueryCamera& camera, COcclusionBuffer& buffer,
                                              TIndexVector& objects, uint flags, EQueryId id, EQueryId count) {
  return false;
}

bool COcclusionQuery::QueryFrustumVisibility(const CQueryCamera& camera, TIndexVector& objects, uint flags,
                                             EQueryId id, EQueryId count) {
  return false;
}

bool COcclusionQuery::QueryCasterVisibility(CShadowCuller& culler, TIndexVector& objects, EQueryId id,
                                            EQueryId count) {
  return false;
}

bool COcclusionQuery::QueryCascadeVisibility(CShadowCuller& culler, TIndexVector& objects, EQueryId id,
                                             EQueryId count) {
  return false;
}

bool COcclusionQuery::BuildPlaneShadowCuller(CShadowCuller& culler, const CQueryCamera& camera,
                                             const CVector3f& direction, float& distance) {
  mCode = kQC_None;
  return code_valid(mCode);
}

bool COcclusionQuery::BuildMaskShadowCuller(CShadowCuller& culler, const uchar& mask,
                                            const rstl::vector< CAABox >& boxes, const CVector3f& direction,
                                            float& distance) {
  mCode = kQC_None;
  return code_valid(mCode);
}

CGameOcclusionQuery::CGameOcclusionQuery() {}

bool CGameOcclusionQuery::IsValid() const { return COcclusionQuery::IsValid(); }

bool CGameOcclusionQuery::UpdateQueryData(const rstl::rc_ptr< COcclusionQueryData >& data) {
  mBuffer.Clear();
  return COcclusionQuery::UpdateQueryData(data);
}

bool CGameOcclusionQuery::UpdateGateData(const rstl::rc_ptr< CCachedGateData >& data) {
  return COcclusionQuery::UpdateGateData(data);
}

bool CGameOcclusionQuery::IsOcclusionBufferValid() const { return mBuffer.IsValid(); }

EQueryResult CGameOcclusionQuery::PerformLineSegmentsQuery(const rstl::vector< CVector3f >& points,
                                                           ESegmentTest test) {
  return kQR_NotDone;
}

EQueryResult CGameOcclusionQuery::PerformShortestPathQuery(const CVector3f& from, const CVector3f& to, float radius,
                                                           float& length) {
  return kQR_NotDone;
}

EQueryResult CGameOcclusionQuery::PerformShortestPathQuery(const CVector3f& from, const CVector3f& to, float radius,
                                                           SPathQueryResult& result) {
  return kQR_NotDone;
}

EQueryResult CGameOcclusionQuery::PerformPortalQuery(const CTransform4f& xf, const SProjectionState& projection,
                                                     TIndexVector& objects, float distance, EPortalQueryType type) {
  return kQR_NotDone;
}

EQueryCode CGameOcclusionQuery::GetQueryCode() const { return COcclusionQuery::GetQueryCode(); }

const COcclusionBuffer& CGameOcclusionQuery::GetOcclusionBuffer() const { return mBuffer; }

CSceneOcclusionQuery::CSceneOcclusionQuery() {}

CSceneOcclusionQuery::~CSceneOcclusionQuery() {}

bool CSceneOcclusionQuery::UpdateQueryData(const rstl::rc_ptr< COcclusionQueryData >& data) {
  mBuffer.Clear();
  return COcclusionQuery::UpdateQueryData(data);
}

bool CSceneOcclusionQuery::UpdateGateData(const rstl::rc_ptr< CCachedGateData >& data) {
  return COcclusionQuery::UpdateGateData(data);
}

bool CSceneOcclusionQuery::IsValid() const { return COcclusionQuery::IsValid(); }

bool CSceneOcclusionQuery::PerformPortalQuery(const CQueryCamera& camera, TIndexVector& objects, uint flags,
                                              EQueryId id, EQueryId count) {
  if (IsValid()) {
    mBuffer.SetValid(false);
  }
  return false;
}

bool CSceneOcclusionQuery::PerformFrustumQuery(const CQueryCamera& camera, TIndexVector& objects, uint flags,
                                               EQueryId id, EQueryId count) {
  if (IsValid()) {
    mBuffer.SetValid(false);
  }
  return false;
}

bool CSceneOcclusionQuery::PerformPortalQuery(const CQueryCamera& camera, TIndexVector& objects, uint flags) {
  if (IsValid()) {
    mBuffer.SetValid(false);
  }
  return false;
}

bool CSceneOcclusionQuery::PerformCasterQuery(CShadowCuller& culler, TIndexVector& objects, EQueryId id,
                                              EQueryId count) {
  return false;
}

bool CSceneOcclusionQuery::PerformCascadeQuery(CShadowCuller& culler, TIndexVector& objects, EQueryId id,
                                               EQueryId count) {
  return false;
}

const COcclusionBuffer& CSceneOcclusionQuery::GetOcclusionBuffer() const { return mBuffer; }

EQueryCode CSceneOcclusionQuery::GetQueryCode() const { return COcclusionQuery::GetQueryCode(); }

COcclusionQuery& CSceneOcclusionQuery::Query() { return *this; }

CSceneQueryContext::CSceneQueryContext(CScene& scene)
: mQueries(int(kQI_Count))
, mJobs(*this)
, mType(kQT_None)
, mMethod(kQM_None)
, mCode(kQC_None)
, mCullerKind(kCK_Plane)
, mMultithreadedPortals(NRenderDebugDefaults::skMultithreadedPortalQuery)
, mMultithreadedCasters(NRenderDebugDefaults::skMultithreadedCasterQuery)
, mVisibilityKnown(false)
, mUpdateGameThreadData(false) {
  TQueryFlagStates states;
  set_portal_query_flags(mFlags, states);
}

CSceneQueryContext::~CSceneQueryContext() {}

bool CSceneQueryContext::IsValid() const {
  return mMetaData.get() != nullptr && mMetaData->IsValid() && mQueries[kQI_First].IsValid() && mIds.IsValid();
}

const CSceneOcclusionQuery& CSceneQueryContext::GetQuery(EQueryId id) const { return mQueries[id]; }

bool CSceneQueryContext::UpdateGameThreadData() const { return mUpdateGameThreadData; }

void CSceneQueryContext::Update(const COcclusionNodeDataCollection& data) {
  if (!data.HasUpdates()) {
    return;
  }
  if (data.IsDirty(kQD_QueryData)) {
    UpdateQueryData(data.GetQueryData());
  }
  if (data.IsDirty(kQD_MetaData)) {
    UpdateMetaData(data.GetMetaData());
  }
  if (data.IsDirty(kQD_GateData)) {
    UpdateGateData(data.GetGateData());
  }
}

void CSceneQueryContext::UpdateQueryData(const rstl::rc_ptr< COcclusionQueryData >& data) {
  mIds.InitQueryDataIds(data.get() != nullptr && data->IsValid() ? data->GetObjectCount() : 0);
  for (CSceneOcclusionQuery& query : mQueries) {
    query.UpdateQueryData(data);
  }
}

void CSceneQueryContext::UpdateMetaData(const rstl::rc_ptr< CMetaData >& data) {
  mMetaData = data;
  if (mMetaData.get() != nullptr && mMetaData->IsValid()) {
    mIds.InitOcclusionIds(data->GetResultsItemCount());
    mUpdateGameThreadData = !mMetaData->HasGameThreadData();
  } else {
    mIds.InitOcclusionIds(0);
    mUpdateGameThreadData = false;
  }
}

void CSceneQueryContext::UpdateGateData(const rstl::rc_ptr< CCachedGateData >& data) {
  for (CSceneOcclusionQuery& query : mQueries) {
    query.UpdateGateData(data);
  }
}

inline bool CSceneQueryContext::ResolveQuery(CQueryResults& results) {
  const bool success = JobsSuccess();
  return mIds.ProcessQueryDataIds(mMethod, success) && mIds.ProcessOcclusionIds(mMethod, success, results);
}

bool CSceneQueryContext::QueryPortalVisibility(CScene& scene, const CTransform4f& xf,
                                               const SProjectionState& projection, CQueryResults& results) {
  if (!InitQueryType(kQT_Portal)) {
    return false;
  }
  mCamera.Initialize(xf, projection);
  mBuffer.Clear();
  if (mMultithreadedPortals) {
    mMethod = kQM_Multithreaded;
    const bool success = QueryVisibilityMT(scene, results);
    if (success) {
      mBuffer.Accumulate(mQueries[kQI_First].GetOcclusionBuffer());
      mBuffer.Accumulate(mQueries[kQI_Second].GetOcclusionBuffer());
    }
    mBuffer.ResolveValidState(success, kQI_Count);
    return success;
  }
  mMethod = kQM_Single;
  mQueries[kQI_First].PerformPortalQuery(mCamera, mIds.QueryDataIds(kQI_Count), mFlags.GetBits());
  return ResolveQuery(results);
}

bool CSceneQueryContext::InitQueryType(EQueryType type) {
  mType = type;
  mCode = kQC_None;
  if (!IsValid()) {
    mCode = kQC_None;
    return false;
  }
  if (type == kQT_Portal || type == kQT_Frustum) {
    mVisibilityKnown = false;
    mType = type;
    return true;
  }
  return mVisibilityKnown;
}

bool CSceneQueryContext::QueryVisibilityMT(CScene& scene, CQueryResults& results) {
  ResetJobsForDuty(kQD_Query);
  mJobs.mGraph.PerformResetOnJobs();
  scene.AddSceneJobAndWait(*mJobs.mGraph.GetRoot());
  if (!mIds.ProcessQueryDataIds(mMethod, JobsSuccess())) {
    return false;
  }
  ResetJobsForDuty(kQD_Resolve);
  mJobs.mGraph.PerformResetOnJobs();
  scene.AddSceneJobAndWait(*mJobs.mGraph.GetRoot());
  return mIds.ProcessOcclusionIds(mMethod, JobsSuccess(), results);
}

CSceneOcclusionQuery& CSceneQueryContext::Query(EQueryId id) { return mQueries[id]; }

bool CSceneQueryContext::JobsSuccess() {
  switch (mDuty) {
  case kQD_Query:
    return QuerySuccess();
  case kQD_Resolve:
    return ResultSuccess();
  default:
    return false;
  }
}

bool CSceneQueryContext::QueryFrustumVisibility(CScene& scene, const CTransform4f& xf,
                                                const SProjectionState& projection, CQueryResults& results) {
  if (!InitQueryType(kQT_Frustum)) {
    return false;
  }
  mCamera.Initialize(xf, projection);
  mBuffer.Clear();
  if (mMultithreadedPortals) {
    mMethod = kQM_Multithreaded;
    return QueryVisibilityMT(scene, results);
  }
  mMethod = kQM_Single;
  mQueries[kQI_First].PerformFrustumQuery(mCamera, mIds.QueryDataIds(kQI_Count), mFlags.GetBits(), kQI_First,
                                          kQI_Second);
  return ResolveQuery(results);
}

bool CSceneQueryContext::QueryCasterVisibility(CScene& scene, const CVector3f& direction, float distance,
                                               CQueryResults& results) {
  if (!InitQueryType(kQT_Caster) || !InitShadowCuller(direction, distance)) {
    return false;
  }
  if (mMultithreadedPortals) {
    mMethod = kQM_Multithreaded;
    return QueryVisibilityMT(scene, results);
  }
  mMethod = kQM_Single;
  mQueries[kQI_First].PerformCasterQuery(mShadowCuller, mIds.QueryDataIds(kQI_Count), kQI_First, kQI_Second);
  return ResolveQuery(results);
}

bool CSceneQueryContext::InitShadowCuller(const CVector3f& direction, float distance) {
  switch (mCullerKind) {
  case kCK_Plane:
    return mShadowCuller.InitPlaneCuller(mQueries[kQI_First], mCamera, direction, distance);
  case kCK_Mask:
    return mShadowCuller.InitMaskCuller(mQueries[kQI_First], mBuffer, mIds.GetQueryDataIds(kQI_Count), mBoxes,
                                        direction, distance);
  default:
    mCode = kQC_NoShadowCuller;
    return false;
  }
}

bool CSceneQueryContext::QueryCascadeVisibility(CScene& scene, const CVector3f& direction, float distance,
                                                const rstl::vector< CTransform4f >& transforms,
                                                const rstl::vector< SProjectionState >& projections,
                                                CQueryResults& results) {
  if (!InitQueryType(kQT_Cascade) || !InitShadowCuller(direction, distance, transforms, projections)) {
    return false;
  }
  if (mMultithreadedPortals) {
    mMethod = kQM_Multithreaded;
    return QueryVisibilityMT(scene, results);
  }
  mMethod = kQM_Single;
  mQueries[kQI_First].PerformCascadeQuery(mShadowCuller, mIds.QueryDataIds(kQI_Count), kQI_First, kQI_Second);
  return ResolveQuery(results);
}

bool CSceneQueryContext::InitShadowCuller(const CVector3f& direction, float distance,
                                          const rstl::vector< CTransform4f >& transforms,
                                          const rstl::vector< SProjectionState >& projections) {
  mShadowCuller.UpdateCascadeData(transforms, projections, mCamera.GetCameraPosition());
  return InitShadowCuller(direction, distance);
}

void CSceneQueryContext::ResetJobsForDuty(EQueryDuty duty) {
  mDuty = duty;
  mJobs.Reset();
}

// The jobs of the graph without its groups. The name is a guess.
static inline const rstl::strong_ptr< NJobSystem::CJob >* first_job(const NJobSystem::CJobSubgraph& graph) {
  return graph.GetJobs().data() + graph.GetGroupCount();
}
static inline const rstl::strong_ptr< NJobSystem::CJob >* last_job(const NJobSystem::CJobSubgraph& graph) {
  return first_job(graph) + (uint(graph.GetJobs().size()) - graph.GetGroupCount());
}

void CSceneQueryContext::SQueryJobs::Reset() {
  for (const rstl::strong_ptr< NJobSystem::CJob >*it = first_job(mGraph), *end = last_job(mGraph); it != end; ++it) {
    static_cast< CQueryJob* >(it->get())->ResetProperties();
  }
}

const COcclusionBuffer& CSceneQueryContext::GetOcclusionBuffer() const { return mBuffer; }

const CShadowCuller& CSceneQueryContext::GetShadowCuller() const { return mShadowCuller; }

const CQueryCamera& CSceneQueryContext::GetQueryCamera() const { return mCamera; }

EQueryCode CSceneQueryContext::GetQueryCode() const { return mCode; }

EQueryType CSceneQueryContext::GetQueryType() const { return mType; }

EQueryDuty CSceneQueryContext::GetQueryDuty() const { return mDuty; }

uint CSceneQueryContext::GetQueryFlags() const { return mFlags.GetBits(); }

EQueryMethod CSceneQueryContext::GetQueryMethod() const { return mMethod; }

rstl::rc_ptr< CMetaData > CSceneQueryContext::GetMetaData() const { return mMetaData; }

bool CSceneQueryContext::PerformQueryMT(EQueryType type, EQueryId id, EQueryId count) {
  CSceneOcclusionQuery& query = mQueries[ulong(long(id))];
  TIndexVector& objects = mIds.QueryDataIds(id);
  switch (type) {
  case kQT_Portal:
    return query.PerformPortalQuery(mCamera, objects, mFlags.GetBits(), id, count);
  case kQT_Frustum:
    return query.PerformFrustumQuery(mCamera, objects, mFlags.GetBits(), id, count);
  case kQT_Caster:
    return query.PerformCasterQuery(mShadowCuller, objects, id, count);
  case kQT_Cascade:
    return query.PerformCascadeQuery(mShadowCuller, objects, id, count);
  default:
    return false;
  }
}

bool CSceneQueryContext::ResolveVisibleMT(EQueryType type, EQueryId id) {
  switch (type) {
  case kQT_Portal:
  case kQT_Frustum:
  case kQT_Caster:
  case kQT_Cascade:
    return mIds.ProcessOcclusionIdsMT(type, id, mMetaData->GetQueryDataIdCache());
  default:
    return false;
  }
}

bool CSceneQueryContext::AreaLoaded(uchar area) const {
  return area_valid(area) && mMetaData.get() != nullptr && mMetaData->IsValid() && mMetaData->AreaLoaded(area);
}

CSceneQueryContext::CQueryJob::CQueryJob(CSceneQueryContext& context, EQueryId id)
: CJob(NJobSystem::EJobClass(0), 0, 0)
, mContext(context)
, mType(context.GetQueryType())
, mDuty(context.GetQueryDuty())
, mId(id) {}

void CSceneQueryContext::CQueryJob::ResetProperties() {
  mType = mContext.GetQueryType();
  mDuty = mContext.GetQueryDuty();
}

NJobSystem::EJobResult CSceneQueryContext::CQueryJob::PerformJob() {
  bool success = false;
  switch (mDuty) {
  case kQD_Query:
    success = mContext.PerformQueryMT(mType, mId, kQI_Count);
    break;
  case kQD_Resolve:
    success = mContext.ResolveVisibleMT(mType, mId);
    break;
  }
  return success ? NJobSystem::kJR_Done : NJobSystem::kJR_Failed;
}

bool CSceneQueryContext::JobsComplete() const {
  switch (mMethod) {
  case kQM_Single:
    return true;
  case kQM_Multithreaded:
    return mJobs.Complete();
  default:
    return false;
  }
}

bool CSceneQueryContext::SQueryJobs::Complete() const {
  for (const rstl::strong_ptr< NJobSystem::CJob >*it = first_job(mGraph), *end = last_job(mGraph); it != end; ++it) {
    if (!(*it)->IsComplete()) {
      return false;
    }
  }
  return true;
}

bool CSceneQueryContext::QuerySuccess() {
  bool success = false;
  switch (mMethod) {
  case kQM_Single:
    mCode = mQueries[kQI_First].GetQueryCode();
    success = code_valid(mCode);
    break;
  case kQM_Multithreaded: {
    const EQueryCode first = mQueries[kQI_First].GetQueryCode();
    const EQueryCode second = mQueries[kQI_Second].GetQueryCode();
    mCode = second > first ? second : first;
    success = mJobs.Success() && code_valid(mCode);
    break;
  }
  default:
    break;
  }
  mVisibilityKnown = success && (mType == kQT_Portal || mType == kQT_Frustum);
  return success;
}

bool CSceneQueryContext::SQueryJobs::Success() const {
  for (const rstl::strong_ptr< NJobSystem::CJob >*it = first_job(mGraph), *end = last_job(mGraph); it != end; ++it) {
    if ((*it)->IsFailed()) {
      return false;
    }
  }
  return true;
}

bool CSceneQueryContext::ResultSuccess() {
  switch (mMethod) {
  case kQM_Single:
    return !mIds.GetQueryDataIds(kQI_First).empty();
  case kQM_Multithreaded:
    return !mIds.GetOcclusionIds(kQI_First).empty() || !mIds.GetOcclusionIds(kQI_Second).empty();
  default:
    return false;
  }
}

CSceneQueryContext::SQueryJobs::SQueryJobs(CSceneQueryContext& context) : mGraph(3) {
  mGraph.AddGroupJob(rstl::strong_ptr< NJobSystem::CJobGroup >(),
                     rstl::make_strong< NJobSystem::CJobGroupUnordered, NJobSystem::CJobGroupUnordered >(2u));
  for (int id = kQI_First; id < kQI_Count; ++id) {
    const rstl::strong_ptr< NJobSystem::CJob > job = rstl::make_strong< CQueryJob, CQueryJob >(context, EQueryId(id));
    mGraph.AddWorkJob(mGraph.GetRoot(), job);
  }
}

} // namespace NOcclusion
