#include "Kyoto/Occlusion/CShadowCuller.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Occlusion/COcclusionQuery.hpp"

using namespace NOcclusion;

CShadowCuller::CShadowCuller() : mDistance(0.0f), mType(kCT_None), mImpl(NEW uchar(0)), mValid(false) {}

CShadowCuller::~CShadowCuller() {}

const uchar* CShadowCuller::GetImpl() const { return mImpl.get(); }

uchar* CShadowCuller::Impl() { return mImpl.get(); }

void CShadowCuller::UpdateCascadeData(const rstl::vector< CTransform4f >& transforms,
                                      const rstl::vector< SProjectionState >& projections,
                                      const CVector3f& cameraPosition) {
  mCascades.Initialize(transforms, projections, cameraPosition);
}

void CShadowCuller::RemoveCascadeData() { mCascades.SetCount(0); }

bool CShadowCuller::InitPlaneCuller(COcclusionQuery& query, const CQueryCamera& camera, const CVector3f& direction,
                                    float distance) {
  mDistance = distance;
  mType = kCT_Plane;
  mValid = query.BuildPlaneShadowCuller(*this, camera, direction, mDistance);
  return mValid;
}

bool CShadowCuller::InitMaskCuller(COcclusionQuery& query, COcclusionBuffer& buffer, const TIndexVector& objects,
                                   const rstl::vector< CAABox >& boxes, const CVector3f& direction, float distance) {
  return mValid;
}

bool CShadowCuller::IsVisible(const CAABox& box) const { return true; }

bool CShadowCuller::IsVisible(const CAABox& box, uint& cascades) const { return true; }

const CCascadeData& CShadowCuller::GetCascadeData() const { return mCascades; }
