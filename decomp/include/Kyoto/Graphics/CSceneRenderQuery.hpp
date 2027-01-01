#pragma once

#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CMeshDrawFilter.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRenderSceneNode;
class CSphere;

// Which nodes of a scene to draw: what is in the view and passes the filters. The nodes' groups can each have a view of
// their own.
class CSceneRenderQuery {
public:
  CSceneRenderQuery();
  CSceneRenderQuery(const CFrustumPlanes& frustum);

  void SetFrustum(const CFrustumPlanes& frustum);
  // Which of the views each group has.
  void SetFrustums(rstl::memory_array< const uchar > groups, rstl::memory_array< const CFrustumPlanes > frustums);
  void SetDrawFilter(const CDrawFilter& filter);
  void SetMeshDrawFilter(const CMeshDrawFilter& filter);

  bool BoxCheck(const CAABox& box, uint group) const;
  const CFrustumPlanes& GetFrustum(uint group) const;
  bool SphereCheck(const CSphere& sphere, uint group) const;
  bool DrawFilterCheck(TDrawFlags flags) const;
  bool MeshDrawFilterCheck(TMeshFlags flags) const;
  const CMeshDrawFilter& GetMeshDrawFilter() const;
  CMeshDrawFilter& MeshDrawFilter();
  bool IsVisible(const CAABox& box, uint group) const;
  bool IsVisible(const CSphere& sphere, uint group) const;
  // A bit for each box.
  void CheckVisibleRange(const CAABox* boxes, uchar* bits, uint count, const CFrustumPlanes& frustum) const;

  // The name is a guess.
  inline const CFrustumPlanes& GetGroupFrustum(uint group) const {
    return mFrustums.size() != 0 ? mFrustums[mGroups[group]] : mFrustum;
  }

private:
  CFrustumPlanes mFrustum;
  rstl::memory_array< const uchar > mGroups;
  rstl::memory_array< const CFrustumPlanes > mFrustums;
  rstl::optional_object< CDrawFilter > mDrawFilter;
  CMeshDrawFilter mMeshDrawFilter;
};
CHECK_SIZEOF(CSceneRenderQuery, 0x108);

// The nodes a query has found.
class CSceneRenderQueryResult {
public:
  CSceneRenderQueryResult();
  ~CSceneRenderQueryResult();

  void Add(CRenderSceneNode* node);
  void ReserveBack(ulong count);
  void AccumulateBounds(CAABox& bounds);
  void AccumulateBounds(const CTransform4f& xf, CAABox& bounds);

  inline const rstl::vector< CRenderSceneNode* >& GetNodes() const { return mNodes; } // the name is a guess

private:
  rstl::vector< CRenderSceneNode* > mNodes;
};
CHECK_SIZEOF(CSceneRenderQueryResult, 0x10);
