#include "MetroidPrime/CGameRenderBucketsMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SCallbackContextData.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/pair.hpp"

using namespace NSceneRenderSort;

const rstl::pair< float, float > CGameRenderBucketsMP1::skWorstMinMaxDistance(99999.f, -99999.f);

CGameRenderBucketsMP1::CGameRenderBucketsMP1()
: mMinMaxDistance(skWorstMinMaxDistance) {
  mBuckets.resize(50);
}

CGameRenderBucketsMP1::~CGameRenderBucketsMP1() {}

void CGameRenderBucketsMP1::Insert(const CVector3f& pos, const CAABox& box, EDrawableType type, const void* data,
                                   const CPlane& plane, float bias, ESortType sort) {
  if (mData.size() == mData.capacity()) {
    return;
  }
  const float distance = CVector3f::Dot(plane.GetNormal(), pos) - plane.GetConstant() + bias;
  mData.push_back(CDrawable(type, data, box, distance, sort));
  mMinMaxDistance.first = rstl::min_val(mMinMaxDistance.first, distance);
  mMinMaxDistance.second = rstl::max_val(mMinMaxDistance.second, distance);
}

void CGameRenderBucketsMP1::InsertPlaneObject(float closeDist, float farDist, const CAABox& box, bool viewInFront,
                                              const CPlane& plane, bool optimalPlane, EDrawableType type,
                                              const void* data) {
  if (mPlaneObjects.size() == mPlaneObjects.capacity()) {
    return;
  }
  mPlaneObjects.push_back(CDrawablePlaneObject(type, data, box, closeDist, farDist, plane, viewInFront, optimalPlane));
}

void CGameRenderBucketsMP1::Sort() {
  ushort index = 0;
  const float minDistance = mMinMaxDistance.first;
  float delta = mMinMaxDistance.second - minDistance;
  for (CDrawablePlaneObject* it = mPlaneObjects.begin(); it != mPlaneObjects.end(); ++it, ++index) {
    if (mPlaneOrder.size() < mPlaneOrder.capacity()) {
      mPlaneOrder.push_back(index);
    }
  }

  delta = __builtin_fmaxf(delta, 1.f);
  int precision = 50;
  int waterPlane = -1;
  float pitch;
  if (mPlaneOrder.size() != 0) {
    rstl::sort(mPlaneOrder.begin(), mPlaneOrder.end(), planeSorter{this});
    precision = 50 / (mPlaneOrder.size() + 1);
    pitch = delta * (1.f / float(precision - 2));
    int count = 0;
    for (const ushort* it = mPlaneOrder.begin(); it != mPlaneOrder.end(); ++it, ++count) {
      if (waterPlane < 0) {
        waterPlane = count;
      }
      mPlaneObjects[*it].SetBucketIndex(ushort((count + 1) * precision));
    }
  } else {
    pitch = delta * (1.f / 49.f);
  }

  for (CDrawable* it = mData.begin(); it != mData.end(); ++it) {
    int slot = int((1.f / pitch) * (it->GetDistance() - minDistance));
    if (mPlaneOrder.size() == 0) {
      slot = rstl::max_val(rstl::min_val(49, slot), 1);
    } else {
      slot = rstl::max_val(rstl::min_val(precision - 2, slot), 0);
      if (it->GetSort() == kST_BelowPlane) {
        slot += mPlaneObjects[mPlaneOrder[waterPlane]].IsViewInFront() ? precision : 0;
      } else if (it->GetSort() == kST_AbovePlane) {
        slot += mPlaneObjects[mPlaneOrder[waterPlane]].IsViewInFront() ? 0 : precision;
      } else {
        int planeIndex = 0;
        for (const ushort* jt = mPlaneOrder.begin(); jt != mPlaneOrder.end(); ++jt, ++planeIndex) {
          const CDrawablePlaneObject& planeObj = mPlaneObjects[*jt];
          const CPlane& plane = planeObj.GetPlane();
          bool partial;
          bool full;
          if (planeObj.IsOptimalPlane()) {
            partial = it->GetBounds().GetMaxPoint().GetY() > plane.GetConstant();
            full = it->GetBounds().GetMinPoint().GetY() > plane.GetConstant();
          } else {
            partial = plane.GetHeight(it->GetBounds().ClosestPointAlongVector(plane.GetNormal())) > 0.f;
            full = plane.GetHeight(it->GetBounds().FurthestPointAlongVector(plane.GetNormal())) > 0.f;
          }

          bool behind;
          switch (it->GetType()) {
          case kDT_Particle:
          case kDT_Projectile:
          case kDT_Actor + 1:
            behind = planeObj.IsViewInFront() ? !partial : full;
            break;
          default:
            behind = planeObj.IsViewInFront() ? !(partial && full) : partial || full;
            break;
          }
          if (!behind) {
            if (waterPlane >= 0 && planeIndex <= waterPlane) {
              it->SetSort(planeObj.IsViewInFront() ? kST_AbovePlane : kST_BelowPlane);
            }
            break;
          }
          if (waterPlane >= 0) {
            it->SetSort(planeObj.IsViewInFront() ? kST_BelowPlane : kST_AbovePlane);
          }
          slot += precision;
        }
      }
    }

    TBucket& bucket = mBuckets[slot];
    if (bucket.size() < bucket.capacity()) {
      bucket.push_back(it);
    }
  }

  for (int i = mBuckets.size() - 1; i >= 0; --i) {
    TBucket& bucket = mBuckets[i];
    mBucketOrder.push_back(ushort(i));
    if (bucket.size() != 0) {
      rstl::sort(bucket.begin(), bucket.end(), sorter());
    }
  }

  for (const ushort* it = mPlaneOrder.end() - 1; it != mPlaneOrder.begin() - 1; --it) {
    CDrawablePlaneObject& planeObj = mPlaneObjects[*it];
    TBucket& bucket = mBuckets[planeObj.GetBucketIndex()];
    if (bucket.size() < bucket.capacity()) {
      bucket.push_back(&planeObj);
    }
  }
}

void CGameRenderBucketsMP1::Clear() {
  mData.clear();
  mPlaneObjects.clear();
  mPlaneOrder.clear();
  mBucketOrder.clear();
  for (TBucket* it = mBuckets.begin(); it != mBuckets.end(); ++it) {
    it->clear();
  }
  mMinMaxDistance = skWorstMinMaxDistance;
}

void CGameRenderBucketsMP1::RenderItems(const CStateManager& mgr, CGameRenderCommandState& state,
                                        TRenderCallback callback, void* context) const {
  if (callback == nullptr) {
    return;
  }
  SCallbackContextData data(mgr, &state, context);
  state.AddUnknownDepthSortedCommands();
  ulong count = state.GetDepthSortedCommands().size();
  for (const ushort* it = mBucketOrder.begin(); it != mBucketOrder.end(); ++it) {
    const TBucket& bucket = mBuckets[*it];
    for (CDrawable* const* jt = bucket.begin(); jt != bucket.end(); ++jt) {
      const CDrawable& drawable = **jt;
      callback(drawable.GetType(), drawable.GetData(), &data);
      const ulong newCount = state.GetDepthSortedCommands().size();
      if (newCount > count) {
        state.AddSortedDepthRecord(drawable.GetDistance(), drawable.GetSort(), ushort(newCount - count));
        count = newCount;
      }
    }
  }
  state.RecordKnownDepthSortedCommands();
}

SCallbackContextData::SCallbackContextData(const CStateManager& mgr, CGameRenderCommandState* state, void* context)
: mStateManager(&mgr), mState(state), mContext(context) {}
