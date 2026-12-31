#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CWarp.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CStateManager;

// Keeps the particles of a flame out of walls, and finds the points along it that do damage.
class CFlameWarpMP1 : public CWarp {
public:
  // `pointOffset` is how far the points are off a wall that the flame touches.
  CFlameWarpMP1(float maxInfluenceDist, const CVector3f& warpPoint, bool collisionWarp, float pointOffset);
  ~CFlameWarpMP1() override;

  bool UpdateWarp() override;
  void ModifyParticles(int count, int stride, int* lifetimes, CVector3f* previousPositions,
                       CVector3f* positions, CVector3f* velocities, CColor4f16* colors,
                       float* lineLengthsOrSizes, float* lineWidthsOrRotations) override;
  void Activate(bool active) override { mActivated = active; }
  bool IsActivated() override;
  uint Get4CharID() override;
  void Reset(const CVector3f& pos);

  // The names are the GameCube game's.
  inline const rstl::reserved_vector< CVector3f, 9 >& GetCollisionPoints() const {
    return mCollisionPoints;
  }
  inline float GetMinSize() const { return mMinSize; }
  inline float GetMaxSize() const { return mMaxSize; }
  inline void SetWarpPoint(const CVector3f& point) { mWarpPoint = point; }
  inline void SetFloatingPoint(const CVector3f& point) { mFloatingPoint = point; }
  inline const CVector3f& GetFloatingPoint() const { return mFloatingPoint; }
  inline void SetMaxDistSq(float distSq) { mMaxDistSq = distSq; }
  inline void SetStateManager(CStateManager& mgr) { mStateMgr = &mgr; }
  inline bool IsProcessed() const { return mProcessed; }

private:
  // A particle, the youngest first.
  class CSortItem {
  public:
    inline CSortItem(int lifetime, uchar index) : mLifetime(lifetime), mIndex(index) {}
    inline bool operator<(const CSortItem& other) const { return mLifetime > other.mLifetime; }

    int mLifetime;
    uchar mIndex;
    rstl::optional_object< CVector3f > mNormal; // of the wall that it touches
  };
  CHECK_SIZEOF(CSortItem, 0x18);

  rstl::reserved_vector< CVector3f, 9 > mCollisionPoints;
  CVector3f mWarpPoint;
  CVector3f mFloatingPoint;
  float mPointOffset;
  float mMaxDistSq;
  float mMinSize;
  float mMaxSize;
  float mMaxInfluenceDistSq;
  CStateManager* mStateMgr;
  bool mActivated : 1;
  bool mCollisionWarp : 1;
  bool mProcessed : 1;
};
CHECK_SIZEOF(CFlameWarpMP1, 0xb8);
