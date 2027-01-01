#pragma once

#include "Kyoto/Occlusion/COcclusionNodeDataCollection.hpp"
#include "Kyoto/Occlusion/CQueryCamera.hpp"
#include "Kyoto/Occlusion/CQueryIdManager.hpp"
#include "Kyoto/Occlusion/CShadowCuller.hpp"
#include "Kyoto/Threads/CJobSubgraph.hpp"

class CScene;

namespace NOcclusion {

enum EQueryDuty { kQD_Query, kQD_Resolve }; // guesses

// Asks all questions for one picture.
class CSceneQueryContext {
public:
  // One half of the work.
  class CQueryJob : public NJobSystem::CJob {
  public:
    CQueryJob(CSceneQueryContext& context, EQueryId id);
    NJobSystem::EJobResult PerformJob() override;
    void ResetProperties();

  private:
    CSceneQueryContext& mContext;
    EQueryType mType;
    EQueryDuty mDuty;
    EQueryId mId;
  };

  struct SQueryJobs {
    explicit SQueryJobs(CSceneQueryContext& context);

    void Reset();
    bool Complete() const;
    bool Success() const;

    NJobSystem::CJobSubgraph mGraph; // the name is a guess
  };

  explicit CSceneQueryContext(CScene& scene);
  ~CSceneQueryContext();

  bool IsValid() const;
  const CSceneOcclusionQuery& GetQuery(EQueryId id) const;
  bool UpdateGameThreadData() const;
  void Update(const COcclusionNodeDataCollection& data);
  void UpdateQueryData(const rstl::rc_ptr< COcclusionQueryData >& data);
  void UpdateMetaData(const rstl::rc_ptr< CMetaData >& data);
  void UpdateGateData(const rstl::rc_ptr< CCachedGateData >& data);
  bool QueryPortalVisibility(CScene& scene, const CTransform4f& xf, const SProjectionState& projection,
                             CQueryResults& results);
  bool InitQueryType(EQueryType type);
  bool QueryVisibilityMT(CScene& scene, CQueryResults& results);
  CSceneOcclusionQuery& Query(EQueryId id);
  bool JobsSuccess();
  bool QueryFrustumVisibility(CScene& scene, const CTransform4f& xf, const SProjectionState& projection,
                              CQueryResults& results);
  bool QueryCasterVisibility(CScene& scene, const CVector3f& direction, float distance, CQueryResults& results);
  bool InitShadowCuller(const CVector3f& direction, float distance);
  bool QueryCascadeVisibility(CScene& scene, const CVector3f& direction, float distance,
                              const rstl::vector< CTransform4f >& transforms,
                              const rstl::vector< SProjectionState >& projections, CQueryResults& results);
  bool InitShadowCuller(const CVector3f& direction, float distance, const rstl::vector< CTransform4f >& transforms,
                        const rstl::vector< SProjectionState >& projections);
  void ResetJobsForDuty(EQueryDuty duty);
  const COcclusionBuffer& GetOcclusionBuffer() const;
  const CShadowCuller& GetShadowCuller() const;
  const CQueryCamera& GetQueryCamera() const;
  EQueryCode GetQueryCode() const;
  EQueryType GetQueryType() const;
  EQueryDuty GetQueryDuty() const;
  uint GetQueryFlags() const;
  EQueryMethod GetQueryMethod() const;
  rstl::rc_ptr< CMetaData > GetMetaData() const;
  bool PerformQueryMT(EQueryType type, EQueryId id, EQueryId count);
  bool ResolveVisibleMT(EQueryType type, EQueryId id);
  bool AreaLoaded(uchar area) const;
  bool JobsComplete() const;
  bool QuerySuccess();
  bool ResultSuccess();

private:
  enum ECullerKind { kCK_Plane, kCK_Mask }; // guesses

  bool ResolveQuery(CQueryResults& results); // the name is a guess

  rstl::rc_ptr< CMetaData > mMetaData;
  CQueryCamera mCamera;
  COcclusionBuffer mBuffer;
  CShadowCuller mShadowCuller;
  CQueryIdManager mIds;
  rstl::reserved_vector< CSceneOcclusionQuery, kQI_Count > mQueries;
  SQueryJobs mJobs;
  rstl::vector< CAABox > mBoxes; // the name is a guess, nothing puts any in
  EQueryType mType;
  EQueryDuty mDuty;
  EQueryMethod mMethod;
  EQueryCode mCode;
  TQueryFlags mFlags;
  ECullerKind mCullerKind;
  bool mMultithreadedPortals : 1;
  bool mMultithreadedCasters : 1;
  bool mVisibilityKnown : 1;      // of the camera, which shadows need; the name is a guess
  bool mUpdateGameThreadData : 1;
};
CHECK_SIZEOF(CSceneQueryContext::CQueryJob, 0x58);
CHECK_SIZEOF(CSceneQueryContext, 0x280);

} // namespace NOcclusion
