#pragma once

#include "Kyoto/Occlusion/CCascadeData.hpp"
#include "Kyoto/Occlusion/CQueryDataState.hpp"
#include "types.h"

class CAABox;
class COcclusionBuffer;

namespace NOcclusion {
class COcclusionQuery;
class CQueryCamera;
} // namespace NOcclusion

// Finds what throws a shadow that can be seen. It leaves nothing out.
class CShadowCuller {
public:
  enum ECullerType { kCT_None = -1, kCT_Plane }; // the names are guesses, like those below

  CShadowCuller();
  ~CShadowCuller();

  const uchar* GetImpl() const;
  uchar* Impl();
  void UpdateCascadeData(const rstl::vector< CTransform4f >& transforms,
                         const rstl::vector< SProjectionState >& projections, const CVector3f& cameraPosition);
  void RemoveCascadeData();
  bool InitPlaneCuller(NOcclusion::COcclusionQuery& query, const NOcclusion::CQueryCamera& camera,
                       const CVector3f& direction, float distance);
  bool InitMaskCuller(NOcclusion::COcclusionQuery& query, COcclusionBuffer& buffer,
                      const NOcclusion::TIndexVector& objects, const rstl::vector< CAABox >& boxes,
                      const CVector3f& direction, float distance);
  bool IsVisible(const CAABox& box) const;
  bool IsVisible(const CAABox& box, uint& cascades) const;
  const NOcclusion::CCascadeData& GetCascadeData() const;

  inline ECullerType GetType() const { return mType; }

private:

  float mDistance;
  ECullerType mType;
  NOcclusion::CCascadeData mCascades;
  rstl::single_ptr< uchar > mImpl; // stands for the library's culler
  rstl::vector< uchar > mMemory;
  bool mValid;
};
CHECK_SIZEOF(CShadowCuller, 0x80);
