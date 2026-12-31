#pragma once
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGameRenderCommandState;
class CStateManager;
struct SCallbackContextData;

// What a renderer's callback gets. Everything from kDT_Actor on is the callback's own type plus 3.
enum EDrawableType : ushort { kDT_Invalid, kDT_Particle, kDT_Projectile, kDT_Actor };

// What is see-through, sorted by its distance and by the planes (water surfaces) in between.
class CGameRenderBucketsMP1 {
public:
  typedef void (*TRenderCallback)(EDrawableType type, const void* drawable, SCallbackContextData* context);

  CGameRenderBucketsMP1();
  ~CGameRenderBucketsMP1();

  void Insert(const CVector3f& pos, const CAABox& box, EDrawableType type, const void* data, const CPlane& plane,
              float bias, NSceneRenderSort::ESortType sort);
  void InsertPlaneObject(float closeDist, float farDist, const CAABox& box, bool viewInFront, const CPlane& plane,
                         bool optimalPlane, EDrawableType type, const void* data);
  void Sort();
  void Clear();
  void RenderItems(const CStateManager& mgr, CGameRenderCommandState& state, TRenderCallback callback,
                   void* context) const;

private:
  class CDrawable {
  public:
    inline CDrawable(EDrawableType type, const void* data, const CAABox& bounds, float distance,
                     NSceneRenderSort::ESortType sort)
    : mType(type)
    , mData(data)
    , mBounds(bounds)
    , mDistance(distance)
    , mSort(sort) {}
    inline EDrawableType GetType() const { return mType; }
    inline const void* GetData() const { return mData; }
    inline const CAABox& GetBounds() const { return mBounds; }
    inline float GetDistance() const { return mDistance; }
    inline NSceneRenderSort::ESortType GetSort() const { return mSort; }
    inline void SetSort(NSceneRenderSort::ESortType sort) { mSort = sort; }

  private:
    EDrawableType mType;
    const void* mData;
    CAABox mBounds;
    float mDistance;
    NSceneRenderSort::ESortType mSort;

  protected:
    ushort mBucketIndex; // only a plane has one
  };
  CHECK_SIZEOF(CDrawable, 0x30);

  class CDrawablePlaneObject : public CDrawable {
  public:
    inline CDrawablePlaneObject(EDrawableType type, const void* data, const CAABox& bounds, float closeDist,
                                float farDist, const CPlane& plane, bool viewInFront, bool optimalPlane)
    : CDrawable(type, data, bounds, closeDist, NSceneRenderSort::kST_Unsorted)
    , mFarDist(farDist)
    , mPlane(plane)
    , mViewInFront(viewInFront)
    , mOptimalPlane(optimalPlane) {
      mBucketIndex = 0;
    }
    inline ushort GetBucketIndex() const { return mBucketIndex; }
    inline void SetBucketIndex(ushort index) { mBucketIndex = index; }
    inline const CPlane& GetPlane() const { return mPlane; }
    inline bool IsViewInFront() const { return mViewInFront; }
    inline bool IsOptimalPlane() const { return mOptimalPlane; }

  private:
    float mFarDist;
    CPlane mPlane;
    bool mViewInFront : 1;
    bool mOptimalPlane : 1; // it lies flat
  };
  CHECK_SIZEOF(CDrawablePlaneObject, 0x48);

  struct planeSorter {
    const CGameRenderBucketsMP1* mBuckets;
    inline bool operator()(ushort a, ushort b) const {
      return mBuckets->mPlaneObjects[a].GetDistance() < mBuckets->mPlaneObjects[b].GetDistance();
    }
  };
  struct sorter {
    inline bool operator()(const CDrawable* a, const CDrawable* b) const { return a->GetDistance() > b->GetDistance(); }
  };

  typedef rstl::reserved_vector< CDrawable*, 128 > TBucket;

  static const rstl::pair< float, float > skWorstMinMaxDistance;

  rstl::reserved_vector< CDrawable, 512 > mData;
  rstl::reserved_vector< TBucket, 50 > mBuckets;
  rstl::reserved_vector< ushort, 50 > mBucketOrder;
  rstl::reserved_vector< CDrawablePlaneObject, 9 > mPlaneObjects;
  rstl::reserved_vector< ushort, 9 > mPlaneOrder;
  rstl::pair< float, float > mMinMaxDistance;
};
CHECK_SIZEOF(CGameRenderBucketsMP1, 0x12cb8);
