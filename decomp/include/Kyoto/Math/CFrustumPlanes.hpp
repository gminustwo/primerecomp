#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"

class CAABox2f;
class CAbsAngle;
class CSphere;
class CTransform4f;

// The normals point outward: a point is inside while it is below every plane.
// Unlike on the GameCube there is a far plane, the corners are kept, and planes can be turned off.
class CFrustumPlanes {
public:
  // Names are guesses, except for the count's value. The first four are the sides.
  enum EPlane { kP_Side0, kP_Side1, kP_Side2, kP_Side3, kP_Near, kP_Far, kP_Count };
  typedef rstl::enum_bit_field< EPlane, uchar, kP_Count > TPlaneMask;
  typedef rstl::reserved_vector< CPlane, 6 > TPlanes;
  typedef rstl::reserved_vector< CVector3f, 8 > TCorners;

  // Name is a guess.
  enum EBoxCheck { kBC_Outside, kBC_Inside, kBC_Crossing };

  // Heights allowed over the side planes.
  class CRange {
  public:
    void SetRange(float range);
    void ExpandRangeToIncludePoint(const CFrustumPlanes& frustum, CVector3f point);

    float GetRange() const { return mRange; }
    float GetSideRange(int side) const { return mSideRanges[side]; }

  private:
    float mRange;
    float mSideRanges[4];
  };

  // Name is a guess.
  struct SClippedSegment {
    inline SClippedSegment(const CVector3f& start, const CVector3f& end)
    : mStart(start), mEnd(end), mStartClipped(false), mEndClipped(false) {}

    CVector3f mStart;
    CVector3f mEnd;
    bool mStartClipped;
    bool mEndClipped;
  };

  static const TPlaneMask skSkipNearPlane;

  inline CFrustumPlanes() {} // no planes
  CFrustumPlanes(const TPlanes& planes, const TCorners& corners, const TPlaneMask& mask);

  static CFrustumPlanes BuildOrthographic(const CTransform4f& xf, const CAABox2f& bounds,
                                          float nearZ, float farZ, TPlaneMask mask);
  static CFrustumPlanes BuildOrthographicAroundBox(const CTransform4f& xf, const CAABox& box,
                                                   TPlaneMask mask);
  static CFrustumPlanes BuildPerspectiveAroundBox(const CTransform4f& xf, const CAABox& box,
                                                  TPlaneMask mask);
  static CFrustumPlanes BuildPerspectiveFromFOV(const CTransform4f& xf, const CAbsAngle& fov,
                                                float aspect, float nearZ, float farZ,
                                                TPlaneMask mask);
  static CFrustumPlanes BuildPerspectiveFromNearPlane(const CTransform4f& xf,
                                                      const CAABox2f& bounds, float nearZ,
                                                      float farZ, TPlaneMask mask);
  // Nothing (no planes, no mask) when there are fewer than 8 corners.
  static CFrustumPlanes BuildFromWorldCorners(const TCorners& corners, TPlaneMask mask);
  static CFrustumPlanes BuildTransformedUsing8Corners(const CTransform4f& xf,
                                                      const CFrustumPlanes& frustum);

  bool BoxInFrustumPlanes(const CAABox& box) const;
  bool BoxInFrustumPlanes(const rstl::optional_object< CAABox, false >& box) const;
  bool BoxInFrustumPlanesSkipNearPlane(const CAABox& box) const;
  bool BoxInFrustumPlanesAndRange(const CAABox& box, const CRange& range, bool& inRange) const;
  EBoxCheck BoxFrustumPlanesCheck(const CAABox& box) const;
  EBoxCheck BoxFrustumPlanesCheck(const rstl::optional_object< CAABox, false >& box) const;
  EBoxCheck BoxFrustumPlanesCheckExclude(const CAABox& box, const TPlaneMask& exclude) const;
  rstl::optional_object< SClippedSegment > ClipLineSegment(const CVector3f& start,
                                                           const CVector3f& end) const;
  bool SphereInFrustumPlanes(const CSphere& sphere) const;
  EBoxCheck SpherePlanesCheck(const CSphere& sphere) const;
  bool PointInFrustumPlanes(const CVector3f& point) const;
  float BoxDistanceOutsideFrustum(const CAABox& box) const;
  float BoxPercentageOutsideFrustum(const CAABox& box) const;
  inline const TCorners& GetCorners() const { return mCorners; } // the name is a guess
  inline bool HasPlanes() const { return mPlanes.size() != 0; } // the name is a guess
  // The names are guesses.
  inline const TPlanes& GetPlanes() const { return mPlanes; }
  inline const TPlaneMask& GetPlaneMask() const { return mMask; }

private:
  inline bool UsesPlane(int i) const { return mMask.Has(static_cast< EPlane >(i)); }

  TPlanes mPlanes;
  TCorners mCorners;
  TPlaneMask mMask;
};
CHECK_SIZEOF(CFrustumPlanes, 0xcc);
CHECK_SIZEOF(CFrustumPlanes::CRange, 0x14);
