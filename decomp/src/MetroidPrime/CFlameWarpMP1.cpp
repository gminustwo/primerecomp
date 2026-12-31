#include "MetroidPrime/CFlameWarpMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"

#include <float.h>

static const float kMinPointDistance = 0.0011920929f;

static const CIncludeExcludeCollisionFilterMP1 skSolidFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_ProjectilePassthrough)));

template < typename T >
static inline T& GetParticleField(T* base, int stride, int index) {
  return *reinterpret_cast< T* >(reinterpret_cast< char* >(base) + long(index) * stride);
}

CFlameWarpMP1::CFlameWarpMP1(float maxInfluenceDist, const CVector3f& warpPoint, bool collisionWarp,
                             float pointOffset)
: mCollisionPoints(9, warpPoint)
, mWarpPoint(warpPoint)
, mFloatingPoint(warpPoint)
, mPointOffset(pointOffset)
, mMaxDistSq(0.f)
, mMinSize(FLT_MAX)
, mMaxSize(FLT_MIN)
, mMaxInfluenceDistSq(maxInfluenceDist * maxInfluenceDist)
, mStateMgr(nullptr)
, mActivated(false)
, mCollisionWarp(collisionWarp)
, mProcessed(false) {}

bool CFlameWarpMP1::UpdateWarp() { return mActivated; }

void CFlameWarpMP1::ModifyParticles(int count, int stride, int* lifetimes, CVector3f* previousPositions,
                                    CVector3f* positions, CVector3f* velocities, CColor4f16* colors,
                                    float* lineLengthsOrSizes, float* lineWidthsOrRotations) {
  if (count < 9 || mStateMgr == nullptr) {
    return;
  }

  rstl::vector< CSortItem > items;
  items.reserve(count);

  int minLifetime = 0x7fffffff;
  mMinSize = FLT_MAX;
  mMaxSize = FLT_MIN;
  for (int i = 0; i < count; ++i) {
    CVector3f& pos = GetParticleField(positions, stride, i);
    const int& lifetime = GetParticleField(lifetimes, stride, i);
    const float& size = GetParticleField(lineLengthsOrSizes, stride, i);
    if (lifetime < minLifetime) {
      const float distSq = (pos - mWarpPoint).MagSquared();
      if (distSq > mMaxDistSq && distSq < mMaxInfluenceDistSq) {
        mMaxDistSq = distSq;
        mFloatingPoint = pos;
        minLifetime = lifetime;
      }
    }
    if (size < mMinSize) {
      mMinSize = size;
    }
    if (size > mMaxSize) {
      mMaxSize = size;
    }
    items.push_back(CSortItem(lifetime, i));

    if (mCollisionWarp) {
      const CVector3f& previousPos = GetParticleField(previousPositions, stride, i);
      const CVector3f delta = pos - previousPos;
      if (!(delta.MagSquared() < kMinPointDistance)) {
        const CVector3f direction = delta.AsNormalized();
        const CVector3f start = previousPos - direction * 0.5f;
        const float length = (pos - start).Magnitude();
        const CRayCastResultMP1 result =
            GameLogicMP1(*mStateMgr).RayStaticIntersection(start, direction, length, skSolidFilter);
        if (result.IsValid()) {
          const CVector3f normal = result.GetPlane().GetNormal();
          const float dist = CVector3f::Dot(normal, pos) - result.GetPlane().GetConstant();
          if (!(dist > mPointOffset)) {
            pos -= normal * dist;
            items[i].mNormal = normal;
            CVector3f& velocity = GetParticleField(velocities, stride, i);
            const float speed = CVector3f::Dot(normal, velocity);
            if (speed < 0.f) {
              const float before =
                  CVector3f::Dot(normal, pos - velocity) - result.GetPlane().GetConstant();
              pos += velocity * (-1.f - before / speed);
              velocity -= velocity * 0.001f;
            }
          }
        }
      }
    }
  }

  rstl::sort(items.begin(), items.end());

  const int pitch = count / 9;
  int index = 0;
  for (int i = 0; i < 9; ++i) {
    const CSortItem& item = items[index];
    CVector3f& point = mCollisionPoints[i];
    point = GetParticleField(positions, stride, item.mIndex);
    if (i > 0) {
      const CVector3f delta = point - mCollisionPoints[i - 1];
      if (delta.IsNormalizable() && delta.Magnitude() < kMinPointDistance) {
        point += delta.AsNormalized() * kMinPointDistance;
      }
    }
    if (mPointOffset > 0.f && item.mNormal.valid()) {
      point += *item.mNormal * mPointOffset;
    }
    index += pitch;
  }
  mCollisionPoints[0] = mWarpPoint;
  mFloatingPoint = mCollisionPoints[8];
  mProcessed = true;
}

void CFlameWarpMP1::Reset(const CVector3f& pos) {
  for (CVector3f& point : mCollisionPoints) {
    point = pos;
  }
  mProcessed = false;
}

CFlameWarpMP1::~CFlameWarpMP1() {}

bool CFlameWarpMP1::IsActivated() { return mActivated; }

uint CFlameWarpMP1::Get4CharID() { return 'FWRP'; }
