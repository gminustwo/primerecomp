#pragma once

#include "Kyoto/Alloc/IAllocatorInterfaces.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CPlane;
class CTransform4f;
struct SProjectionState;

namespace NPortalFrustum {
// How a portal is to the camera. The names of the values are guesses.
enum EPortalState : int {
  kPS_InView,
  kPS_CrossesNearPlane, // some of it is behind the near plane
  kPS_AtItsPlane,       // the camera's near plane isn't all on one side of the portal's
  kPS_AtItsBounds,      // the near plane is in the portal's bounds
  kPS_Hidden,           // nothing can be seen through it
  kPS_Count
};
typedef rstl::enum_bit_field< EPortalState, signed char, kPS_Count > TPortalState;

typedef rstl::reserved_vector< CVector3f, 4 > TQuad; // no points: the camera's whole view

// What can be seen of a room (a group of the scene) through a portal. The names of the fields are guesses.
struct SQuadDescription {
  inline SQuadDescription(uchar group, TPortalState state, const TQuad* points)
  : mGroup(group), mState(state), mPoints(points) {}

  uchar mGroup;
  TPortalState mState;
  const TQuad* mPoints;
};
CHECK_SIZEOF(SQuadDescription, 0x10);

struct SBoundsDescription {
  inline SBoundsDescription(uchar group, TPortalState state, const CAABox& bounds)
  : mGroup(group), mState(state), mBounds(bounds) {}

  uchar mGroup;
  TPortalState mState;
  CAABox mBounds; // inverted: the camera's whole view
};
CHECK_SIZEOF(SBoundsDescription, 0x1c);

typedef rstl::reserved_vector< SQuadDescription, 32 > TQuadDescriptions;
typedef rstl::reserved_vector< SBoundsDescription, 32 > TBoundsDescriptions;
} // namespace NPortalFrustum

// Which part of each room can be seen through the doors: a frustum for each room that is drawn.
class CPortalFrustumManager {
public:
  typedef rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(7) > TAllocator;
  typedef rstl::vector< uchar, TAllocator > TGroupIdToFrustumIndex;
  typedef rstl::vector< CFrustumPlanes, TAllocator > TFrustums;

  explicit CPortalFrustumManager(uchar areas);

  // The second is for the rooms behind portals that nothing can be seen through.
  void Initialize(const CFrustumPlanes& camera, const CFrustumPlanes& hidden);
  void AssemblePortalFrustums(const CTransform4f& camera, const SProjectionState& projection,
                              const NPortalFrustum::TQuadDescriptions& portals);
  void AssemblePortalFrustums(const CTransform4f& camera, const SProjectionState& projection,
                              const NPortalFrustum::TBoundsDescriptions& portals);

  const TGroupIdToFrustumIndex& GetGroupIdToFrustumIndexVec() const;
  TFrustums&& ReleasePortalFrustums();
  bool PortalFrustumsValid() const;
  const CFrustumPlanes& GetCameraFrustum() const;

  // They stand for the camera's whole view.
  NPortalFrustum::TQuad GetDefaultCameraPortalQuad();
  CAABox GetDefaultCameraPortalBounds();

  static NPortalFrustum::TPortalState GetPortalState(const CVector3f& cameraPosition, const CFrustumPlanes& camera,
                                                     const CPlane& plane, const CAABox& bounds);
  static bool IsPortalVisible(NPortalFrustum::TPortalState state);
  static bool ShouldUsePortalFrustum(NPortalFrustum::TPortalState state);

private:
  void AddFrustum(uchar group, const CFrustumPlanes& frustum);
  void ProcessQuadDescription(const NPortalFrustum::SQuadDescription& portal, const SProjectionState& projection,
                              const CTransform4f& camera);
  void ProcessBoundsDescription(const NPortalFrustum::SBoundsDescription& portal, const SProjectionState& projection,
                                const CTransform4f& camera);

  uchar mMaxGroups; // guess
  TGroupIdToFrustumIndex mGroupIdToFrustumIndex;
  TFrustums mPortalFrustums;
  CFrustumPlanes mCameraFrustum;
  CFrustumPlanes mHiddenFrustum;
};
CHECK_SIZEOF(CPortalFrustumManager, 0x1c0);
