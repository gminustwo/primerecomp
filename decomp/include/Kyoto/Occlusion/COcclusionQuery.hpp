#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Occlusion/COcclusionBuffer.hpp"
#include "Kyoto/Occlusion/COcclusionQueryData.hpp"
#include "Kyoto/Occlusion/CQueryGateState.hpp"

class CAABox;
class CShadowCuller;
class CTransform4f;

struct SProjectionState;

namespace NOcclusion {
class CQueryCamera;

// The names of all of these enums' values are guesses.
enum EQueryCode { kQC_Success, kQC_NoShadowCuller, kQC_None = 10 };
enum EQueryId { kQI_First, kQI_Second, kQI_Count }; // half of the work each
enum EQueryFlags {
  kQF_Unknown0,
  kQF_NearPlanePortals,
  kQF_Unknown2,
  kQF_NoObjectOptimization,
  kQF_Count = 11,
};
enum EQueryFlagState { kQS_Set, kQS_Count = 2 };
enum ESegmentTest { kST_NoHits, kST_AnyHit, kST_AllHit };
enum EQueryResult { kQR_Yes, kQR_No, kQR_BadTest, kQR_NotDone };
enum EPortalQueryType { kPQT_None, kPQT_Objects, kPQT_ObjectsAndBuffer }; // the last also for the picture

typedef rstl::enum_bit_field< EQueryFlags, uint, kQF_Count > TQueryFlags;           // the name is a guess
typedef rstl::enum_bit_field< EQueryFlagState, uint, kQS_Count > TQueryFlagStates; // too

void set_portal_query_flags(TQueryFlags& flags, TQueryFlagStates& states);
EQueryResult get_any_hit_test_result(const rstl::vector< uchar >& hits);
EQueryResult get_no_hits_test_result(const rstl::vector< uchar >& hits);
EQueryResult get_all_hit_test_result(const rstl::vector< uchar >& hits);
EQueryResult get_segment_test_result(ESegmentTest test, const rstl::vector< uchar >& hits);

struct SPathQueryResult {
  struct SNode {
    CVector3f x0_; // a guess
  };

  SPathQueryResult();

  float x0_; // probably the way's length
  rstl::vector< SNode > mNodes;
};
CHECK_SIZEOF(SPathQueryResult, 0x18);

void init_path_nodes(const uchar& path, rstl::vector< SPathQueryResult::SNode >& nodes);

// Asks the library, if it were there.
class COcclusionQuery {
public:
  COcclusionQuery();
  ~COcclusionQuery();

  bool UpdateQueryData(const rstl::rc_ptr< COcclusionQueryData >& data);
  void InitializeQuery();
  bool UpdateGateData(const rstl::rc_ptr< CCachedGateData >& data);
  bool IsValid() const;
  int GetObjectCount() const;
  void SetAccurateDistance(float distance);
  EQueryCode GetQueryCode() const;
  const TDataVersion& GetQueryDataVersion() const;
  EQueryResult QueryLineSegments(const rstl::vector< CVector3f >& points, ESegmentTest test);
  bool QueryShortestPath(const CVector3f& from, const CVector3f& to, float radius, uchar& path);
  bool QueryPortalViewNoBuffer(const CQueryCamera& camera, TIndexVector& objects, uint flags);
  bool QueryPortalViewBuffered(const CQueryCamera& camera, COcclusionBuffer& buffer, TIndexVector& objects, uint flags,
                               EQueryId id, EQueryId count);
  bool QueryFrustumVisibility(const CQueryCamera& camera, TIndexVector& objects, uint flags, EQueryId id,
                              EQueryId count);
  bool QueryCasterVisibility(CShadowCuller& culler, TIndexVector& objects, EQueryId id, EQueryId count);
  bool QueryCascadeVisibility(CShadowCuller& culler, TIndexVector& objects, EQueryId id, EQueryId count);
  bool BuildPlaneShadowCuller(CShadowCuller& culler, const CQueryCamera& camera, const CVector3f& direction,
                              float& distance);
  bool BuildMaskShadowCuller(CShadowCuller& culler, const uchar& mask, const rstl::vector< CAABox >& boxes,
                             const CVector3f& direction, float& distance);

private:
  rstl::rc_ptr< COcclusionQueryData > mQueryData;
  rstl::rc_ptr< CCachedGateData > mGateData;
  rstl::single_ptr< uchar > mImpl; // stands for the library's query
  EQueryCode mCode;
  TDataStream mPathMemory; // the name is a guess
  float mAccurateDistance;
  bool mValid : 1;
  bool mGateDataValid : 1;
};
CHECK_SIZEOF(COcclusionQuery, 0x48);

// The questions of the game: for its creatures, sounds and so on.
class CGameOcclusionQuery : public COcclusionQuery {
public:
  CGameOcclusionQuery();

  bool IsValid() const;
  bool UpdateQueryData(const rstl::rc_ptr< COcclusionQueryData >& data);
  bool UpdateGateData(const rstl::rc_ptr< CCachedGateData >& data);
  bool IsOcclusionBufferValid() const;
  EQueryResult PerformLineSegmentsQuery(const rstl::vector< CVector3f >& points, ESegmentTest test);
  EQueryResult PerformShortestPathQuery(const CVector3f& from, const CVector3f& to, float radius, float& length);
  EQueryResult PerformShortestPathQuery(const CVector3f& from, const CVector3f& to, float radius,
                                          SPathQueryResult& result);
  EQueryResult PerformPortalQuery(const CTransform4f& xf, const SProjectionState& projection, TIndexVector& objects,
                                    float distance, EPortalQueryType type);
  EQueryCode GetQueryCode() const;
  const COcclusionBuffer& GetOcclusionBuffer() const;

private:
  COcclusionBuffer mBuffer;
};
CHECK_SIZEOF(CGameOcclusionQuery, 0x58);

// Those of the picture.
class CSceneOcclusionQuery : public COcclusionQuery {
public:
  CSceneOcclusionQuery();
  ~CSceneOcclusionQuery();

  bool UpdateQueryData(const rstl::rc_ptr< COcclusionQueryData >& data);
  bool UpdateGateData(const rstl::rc_ptr< CCachedGateData >& data);
  bool IsValid() const;
  bool PerformPortalQuery(const CQueryCamera& camera, TIndexVector& objects, uint flags, EQueryId id, EQueryId count);
  bool PerformFrustumQuery(const CQueryCamera& camera, TIndexVector& objects, uint flags, EQueryId id, EQueryId count);
  bool PerformPortalQuery(const CQueryCamera& camera, TIndexVector& objects, uint flags);
  bool PerformCasterQuery(CShadowCuller& culler, TIndexVector& objects, EQueryId id, EQueryId count);
  bool PerformCascadeQuery(CShadowCuller& culler, TIndexVector& objects, EQueryId id, EQueryId count);
  const COcclusionBuffer& GetOcclusionBuffer() const;
  EQueryCode GetQueryCode() const;
  COcclusionQuery& Query();

private:
  COcclusionBuffer mBuffer;
};
CHECK_SIZEOF(CSceneOcclusionQuery, 0x58);

} // namespace NOcclusion
