#include "MetroidPrime/CPortalFrustumManager.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

#include <float.h>

using namespace NPortalFrustum;

namespace {

// The part of the screen that a portal covers, from -1 to 1. The name is a guess.
struct SPortalScreen {
  inline SPortalScreen() : mBox(CAABox2f::BuildInvertedBox()), mDepth(FLT_MAX), mW(FLT_MAX) {}

  // The point is in the camera's space.
  inline void Add(const CMatrix4f& projection, const CVector3f& point) {
    const CVector4f clip = projection * CVector4f(point.GetX(), point.GetY(), point.GetZ(), 1.f);
    const float inverseW = FastReciprocalF(clip.GetW());
    const float depth = clip.GetZ() * inverseW;
    mBox.AccumulateBounds(CVector2f(clip.GetX() * inverseW, clip.GetY() * inverseW));
    if (depth < mDepth) {
      mDepth = depth;
      mW = clip.GetW();
    }
  }
  // Cuts off what isn't on the screen; false when nothing is left.
  inline bool Clip() {
    mBox = CAABox2f(CMath::Clamp(-1.f, mBox.GetMinPoint().GetX(), 1.f),
                    CMath::Clamp(-1.f, mBox.GetMinPoint().GetY(), 1.f),
                    CMath::Clamp(-1.f, mBox.GetMaxPoint().GetX(), 1.f),
                    CMath::Clamp(-1.f, mBox.GetMaxPoint().GetY(), 1.f));
    return mBox.GetWidth() > 0.f && mBox.GetHeight() > 0.f;
  }

  CAABox2f mBox;
  float mDepth; // of the nearest point
  float mW;
};
CHECK_SIZEOF(SPortalScreen, 0x18);

inline CVector3f Unproject(float x, float y, const SPortalScreen& screen, const CMatrix4f& clipToView,
                           const CTransform4f& viewToWorld) {
  const CVector4f view = clipToView * CVector4f(screen.mW * x, screen.mW * y, screen.mDepth * screen.mW, screen.mW);
  return viewToWorld * CVector3f(view.GetX(), view.GetY(), view.GetZ());
}

inline CVector3f ExtendToFarPlane(const CVector3f& point, const CVector3f& position, const CPlane& farPlane,
                                  float length) {
  const CUnitVector3f direction(point - position);
  return farPlane.ClipLineSegmentVector(point, direction * length + point);
}

// From the nearest point of the portal to the camera's far plane.
CFrustumPlanes BuildPortalFrustum(const SPortalScreen& screen, CVector3f position, const CFrustumPlanes& camera,
                                  const SProjectionState& projection, const CMatrix4f& clipToView,
                                  const CTransform4f& viewToWorld) {
  const CVector2f& min = screen.mBox.GetMinPoint();
  const CVector2f& max = screen.mBox.GetMaxPoint();
  const CVector3f minMin = Unproject(min.GetX(), min.GetY(), screen, clipToView, viewToWorld);
  const CVector3f minMax = Unproject(min.GetX(), max.GetY(), screen, clipToView, viewToWorld);
  const CVector3f maxMin = Unproject(max.GetX(), min.GetY(), screen, clipToView, viewToWorld);
  const CVector3f maxMax = Unproject(max.GetX(), max.GetY(), screen, clipToView, viewToWorld);

  const CPlane& farPlane = camera.GetPlanes()[CFrustumPlanes::kP_Far];
  const float length = 2.f * (projection.mFar - projection.mNear);
  CFrustumPlanes::TCorners corners(8, CVector3f::skZeroVector);
  corners[0] = maxMax;
  corners[1] = maxMin;
  corners[2] = minMin;
  corners[3] = minMax;
  corners[6] = ExtendToFarPlane(minMin, position, farPlane, length);
  corners[7] = ExtendToFarPlane(minMax, position, farPlane, length);
  corners[5] = ExtendToFarPlane(maxMin, position, farPlane, length);
  corners[4] = ExtendToFarPlane(maxMax, position, farPlane, length);
  return CFrustumPlanes::BuildFromWorldCorners(corners, CFrustumPlanes::TPlaneMask(0xff));
}

inline bool IsInFront(const CPlane& plane, const CVector3f& point) {
  return CVector3f::Dot(plane.GetNormal(), point) >= plane.GetConstant();
}

} // namespace

CPortalFrustumManager::CPortalFrustumManager(uchar areas)
: mMaxGroups(areas), mGroupIdToFrustumIndex(areas, uchar(0)) {}

void CPortalFrustumManager::Initialize(const CFrustumPlanes& camera, const CFrustumPlanes& hidden) {
  mCameraFrustum = camera;
  mHiddenFrustum = hidden;
  mPortalFrustums.clear();
  mPortalFrustums.reserve(mMaxGroups);
  for (uchar& index : mGroupIdToFrustumIndex) {
    index = 0;
  }
}

void CPortalFrustumManager::AssemblePortalFrustums(const CTransform4f& camera, const SProjectionState& projection,
                                                   const TQuadDescriptions& portals) {
  if (portals.empty()) {
    return;
  }
  if (mPortalFrustums.empty()) {
    AddFrustum(0, mCameraFrustum);
  }
  for (const SQuadDescription& portal : portals) {
    ProcessQuadDescription(portal, projection, camera);
  }
}

void CPortalFrustumManager::AddFrustum(uchar group, const CFrustumPlanes& frustum) {
  mGroupIdToFrustumIndex[group] = uchar(mPortalFrustums.size());
  mPortalFrustums.push_back(frustum);
}

void CPortalFrustumManager::ProcessQuadDescription(const SQuadDescription& portal, const SProjectionState& projection,
                                                   const CTransform4f& camera) {
  const TQuad& quad = *portal.mPoints;
  const uchar group = portal.mGroup;
  const TPortalState state = portal.mState;
  if (quad.empty()) {
    const bool hidden = state.GetBits() != 0 && !state.Has(kPS_CrossesNearPlane) && state.Has(kPS_Hidden);
    AddFrustum(group, hidden ? mHiddenFrustum : mCameraFrustum);
    return;
  }

  const CTransform4f view = CGraphicsMath::GetRetroToGfxSpaceTransform() * camera.GetQuickInverse();
  const CMatrix4f clip = CGraphicsMath::BuildProjectionMatrix(projection);
  SPortalScreen screen;
  bool visible = false;
  if (state.Has(kPS_CrossesNearPlane)) {
    // Which points are next to one, around the quad.
    const rstl::reserved_vector< uchar, 2 > oddNeighbors = [] {
      rstl::reserved_vector< uchar, 2 > v;
      v.push_back(1);
      v.push_back(3);
      return v;
    }();
    const rstl::reserved_vector< uchar, 2 > evenNeighbors = [] {
      rstl::reserved_vector< uchar, 2 > v;
      v.push_back(0);
      v.push_back(2);
      return v;
    }();
    const CPlane& nearPlane = mCameraFrustum.GetPlanes()[CFrustumPlanes::kP_Near];
    uint behind = 0;
    for (int i = 0; i < 4; ++i) {
      behind |= uint(IsInFront(nearPlane, quad[i])) << i;
    }
    if (behind != 0xf) {
      rstl::reserved_vector< CVector3f, 8 > points;
      for (uint i = 0; i < 4; ++i) {
        const CVector3f point = quad[i];
        if (((behind >> i) & 1) == 0) {
          points.push_back(point);
          continue;
        }
        for (const uchar neighbor : (i & 1) != 0 ? evenNeighbors : oddNeighbors) {
          if (((behind >> neighbor) & 1) == 0) {
            points.push_back(nearPlane.ClipLineSegmentVector(point, quad[neighbor]));
          }
        }
      }
      if (!points.empty()) {
        for (const CVector3f& point : points) {
          screen.Add(clip, view * point);
        }
        visible = screen.Clip();
      }
    }
  } else {
    for (const CVector3f& point : quad) {
      screen.Add(clip, view * point);
    }
    visible = screen.Clip();
  }
  const CFrustumPlanes frustum =
      visible ? BuildPortalFrustum(screen, camera.GetTranslation(), mCameraFrustum, projection, clip.Inverted(),
                                   view.GetQuickInverse())
              : mCameraFrustum;
  AddFrustum(group, frustum);
}

void CPortalFrustumManager::AssemblePortalFrustums(const CTransform4f& camera, const SProjectionState& projection,
                                                   const TBoundsDescriptions& portals) {
  if (portals.empty()) {
    return;
  }
  if (mPortalFrustums.empty()) {
    AddFrustum(0, mCameraFrustum);
  }
  for (const SBoundsDescription& portal : portals) {
    ProcessBoundsDescription(portal, projection, camera);
  }
}

void CPortalFrustumManager::ProcessBoundsDescription(const SBoundsDescription& portal,
                                                     const SProjectionState& projection, const CTransform4f& camera) {
  // The three corners next to each one.
  static const int skNeighbors[8][3] = {{4, 1, 2}, {0, 5, 3}, {0, 3, 6}, {7, 2, 1},
                                        {0, 5, 6}, {1, 4, 7}, {2, 7, 4}, {3, 6, 5}};
  const CAABox& bounds = portal.mBounds;
  const uchar group = portal.mGroup;
  const TPortalState state = portal.mState;
  if (bounds.Invalid()) {
    const bool hidden = state.GetBits() != 0 && !state.Has(kPS_CrossesNearPlane) && !state.Has(kPS_AtItsPlane) &&
                        state.Has(kPS_Hidden);
    AddFrustum(group, hidden ? mHiddenFrustum : mCameraFrustum);
    return;
  }

  const CTransform4f view = CGraphicsMath::GetRetroToGfxSpaceTransform() * camera.GetQuickInverse();
  const CMatrix4f clip = CGraphicsMath::BuildProjectionMatrix(projection);
  SPortalScreen screen;
  bool visible = false;
  if (state.Has(kPS_CrossesNearPlane)) {
    const CPlane& nearPlane = mCameraFrustum.GetPlanes()[CFrustumPlanes::kP_Near];
    uint behind = 0;
    for (int i = 0; i < 8; ++i) {
      behind |= uint(IsInFront(nearPlane, bounds.GetPoint(i))) << i;
    }
    if (behind != 0xff) {
      rstl::reserved_vector< CVector3f, 24 > points;
      for (int i = 0; i < 8; ++i) {
        const CVector3f point = bounds.GetPoint(i);
        if (((behind >> i) & 1) == 0) {
          points.push_back(point);
          continue;
        }
        for (const int neighbor : skNeighbors[i]) {
          if (((behind >> neighbor) & 1) == 0) {
            points.push_back(nearPlane.ClipLineSegmentVector(point, bounds.GetPoint(neighbor)));
          }
        }
      }
      if (!points.empty()) {
        for (const CVector3f& point : points) {
          screen.Add(clip, view * point);
        }
        visible = screen.Clip();
      }
    }
  } else {
    for (int i = 0; i < 8; ++i) {
      screen.Add(clip, view * bounds.GetPoint(i));
    }
    visible = screen.Clip();
  }
  const CFrustumPlanes frustum =
      visible ? BuildPortalFrustum(screen, camera.GetTranslation(), mCameraFrustum, projection, clip.Inverted(),
                                   view.GetQuickInverse())
              : mCameraFrustum;
  AddFrustum(group, frustum);
}

const CPortalFrustumManager::TGroupIdToFrustumIndex& CPortalFrustumManager::GetGroupIdToFrustumIndexVec() const {
  return mGroupIdToFrustumIndex;
}

CPortalFrustumManager::TFrustums&& CPortalFrustumManager::ReleasePortalFrustums() {
  return rstl::move(mPortalFrustums);
}

bool CPortalFrustumManager::PortalFrustumsValid() const { return !mPortalFrustums.empty(); }

const CFrustumPlanes& CPortalFrustumManager::GetCameraFrustum() const { return mCameraFrustum; }

TQuad CPortalFrustumManager::GetDefaultCameraPortalQuad() { return TQuad(); }

CAABox CPortalFrustumManager::GetDefaultCameraPortalBounds() { return CAABox::skInvertedBox; }

TPortalState CPortalFrustumManager::GetPortalState(const CVector3f& cameraPosition, const CFrustumPlanes& camera,
                                                   const CPlane& plane, const CAABox& bounds) {
  TPortalState state;
  const CFrustumPlanes::EBoxCheck check = camera.BoxFrustumPlanesCheck(bounds);
  if (check != CFrustumPlanes::kBC_Outside) {
    state.Set(kPS_InView, true);
    if (check != CFrustumPlanes::kBC_Inside) {
      const CPlane& nearPlane = camera.GetPlanes()[CFrustumPlanes::kP_Near];
      for (int i = 0; i < 8; ++i) {
        if (IsInFront(nearPlane, bounds.GetPoint(i))) {
          state.Set(kPS_CrossesNearPlane, true);
          break;
        }
      }
    }
  }

  const CFrustumPlanes::TCorners& corners = camera.GetCorners();
  if (IsInFront(plane, corners[0]) || IsInFront(plane, corners[1]) || IsInFront(plane, corners[2]) ||
      IsInFront(plane, corners[3]) || IsInFront(plane, cameraPosition)) {
    state.Set(kPS_AtItsPlane, true);
  }
  CAABox cameraBounds = CAABox::skInvertedBox;
  cameraBounds.AccumulateBounds(cameraPosition);
  for (int i = 0; i < 4; ++i) {
    cameraBounds.AccumulateBounds(corners[i]);
  }
  if (bounds.DoBoundsOverlap(cameraBounds)) {
    state.Set(kPS_AtItsBounds, true);
  }
  return state;
}

bool CPortalFrustumManager::IsPortalVisible(TPortalState state) {
  return state.Has(kPS_InView) || state.Has(kPS_AtItsPlane);
}

bool CPortalFrustumManager::ShouldUsePortalFrustum(TPortalState state) {
  return state.Has(kPS_InView) && !state.Has(kPS_AtItsPlane) && !state.Has(kPS_AtItsBounds);
}
