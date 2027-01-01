#include "MetroidPrime/CComponentSpatialLookup.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "rstl/algorithm.hpp"

inline CAABox CComponentSpatialLookup::SPrimitiveShapeInfo::CalculateBounds() const {
  if (mShapes == nullptr) {
    const CVector3f point = mTransform->GetColumn(3);
    return CAABox(point, point);
  }
  return NTouchableUtils::CalculatePrimitiveShapesBoundingBox(
      *mShapes, NTouchableUtils::SShapeTransformData(*mTransform, *mScale, CVector3f(0.f, 0.f, 0.f)));
}

static inline NTouchableUtils::SShapeTransformData
GetTransformData(const CComponentSpatialLookup::SPrimitiveShapeInfo& info) {
  return NTouchableUtils::SShapeTransformData(*info.mTransform, *info.mScale, CVector3f(0.f, 0.f, 0.f));
}

void CComponentSpatialLookup::AddComponent(TUniqueId component, TAreaId area, const TPrimitiveShapeList* shapes,
                                           const CTransform4f& xf, const CVector3f& scale) {
  const SPrimitiveShapeInfo info(shapes, xf, scale);
  mAreas[area.Value()].AddComponent(component, info.CalculateBounds(), info);
}

// Room for 32 more each time.
template < typename T, typename TAllocator >
static inline void PushBack(rstl::vector< T, TAllocator >& items, const T& item) {
  const uint capacity = uint(items.capacity());
  if (capacity < uint(items.size() + 1) && capacity < capacity + 32) {
    items.reserve(ulong(long(int(capacity)) + 32));
  }
  items.push_back(item);
}

void CComponentSpatialLookup::CAreaSpatialInfo::AddComponent(TUniqueId component, const CAABox& bounds,
                                                             const SPrimitiveShapeInfo& info) {
  if (mState == kAS_Unloaded) {
    return;
  }
  mBounds.AccumulateBounds(bounds.GetMinPoint());
  mBounds.AccumulateBounds(bounds.GetMaxPoint());
  PushBack(mComponents, component);
  PushBack(mComponentBounds, bounds);
  PushBack(mShapeInfos, info);
}

void CComponentSpatialLookup::UpdateComponent(TUniqueId component, TAreaId area, const TPrimitiveShapeList* shapes,
                                              const CTransform4f& xf, const CVector3f& scale) {
  const SPrimitiveShapeInfo info(shapes, xf, scale);
  mAreas[area.Value()].UpdateComponent(component, info.CalculateBounds(), info);
}

void CComponentSpatialLookup::CAreaSpatialInfo::UpdateComponent(TUniqueId component, const CAABox& bounds,
                                                                const SPrimitiveShapeInfo& info) {
  if (mState == kAS_Unloaded) {
    return;
  }
  const rstl::vector< TUniqueId, TAllocator >::iterator at = rstl::find(mComponents.begin(), mComponents.end(), component);
  if (at != mComponents.end()) {
    const long index = at - mComponents.begin();
    mComponentBounds[index] = bounds;
    mShapeInfos[index] = info;
    mBounds.AccumulateBounds(bounds.GetMinPoint());
    mBounds.AccumulateBounds(bounds.GetMaxPoint());
  }
}

void CComponentSpatialLookup::UpdateComponentTransform(TUniqueId component, TAreaId area, const CTransform4f& xf,
                                                       const CVector3f& scale) {
  mAreas[area.Value()].UpdateComponentTransform(component, xf, scale);
}

void CComponentSpatialLookup::CAreaSpatialInfo::UpdateComponentTransform(TUniqueId component, const CTransform4f& xf,
                                                                         const CVector3f& scale) {
  if (mState == kAS_Unloaded) {
    return;
  }
  const rstl::vector< TUniqueId, TAllocator >::iterator at = rstl::find(mComponents.begin(), mComponents.end(), component);
  if (at != mComponents.end()) {
    const long index = at - mComponents.begin();
    SPrimitiveShapeInfo& info = mShapeInfos[index];
    info.mTransform = &xf;
    info.mScale = &scale;
    const CAABox bounds = info.CalculateBounds();
    mComponentBounds[index] = bounds;
    mBounds.AccumulateBounds(bounds.GetMinPoint());
    mBounds.AccumulateBounds(bounds.GetMaxPoint());
  }
}

void CComponentSpatialLookup::RemoveComponent(TUniqueId component, TAreaId area) {
  mAreas[area.Value()].RemoveComponent(component);
}

void CComponentSpatialLookup::CAreaSpatialInfo::RemoveComponent(TUniqueId component) {
  const rstl::vector< TUniqueId, TAllocator >::iterator at = rstl::find(mComponents.begin(), mComponents.end(), component);
  if (at != mComponents.end()) {
    const long index = at - mComponents.begin();
    rstl::erase_unordered(mComponents, at);
    rstl::erase_unordered(mComponentBounds, mComponentBounds.begin() + index);
    rstl::erase_unordered(mShapeInfos, mShapeInfos.begin() + index);
  }
}

void CComponentSpatialLookup::MarkAreaState(TAreaId area, EAreaState state) {
  mAreas[area.Value()].SetAreaState(state);
}

void CComponentSpatialLookup::CAreaSpatialInfo::SetAreaState(EAreaState state) {
  if (mState == state) {
    return;
  }
  mState = state;
  if (state == kAS_Unloaded) {
    mComponents.clear();
    mBounds = CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
    mComponentBounds.clear();
    mShapeInfos.clear();
  }
}

void CComponentSpatialLookup::Update() {}

void CComponentSpatialLookup::GetComponentsInBounds(const TPrimitiveShapeList& shapes, const CTransform4f& xf,
                                                    const CVector3f& scale, TComponentIds& out) const {
  const CAABox bounds = NTouchableUtils::CalculatePrimitiveShapesBoundingBox(
      shapes, NTouchableUtils::SShapeTransformData(xf, scale, CVector3f(0.f, 0.f, 0.f)));
  const SPrimitiveShapeInfo info(&shapes, xf, scale);
  for (const CAreaSpatialInfo& area : mAreas) {
    area.GetComponentsInBounds(bounds, info, out);
  }
}

void CComponentSpatialLookup::CAreaSpatialInfo::GetComponentsInBounds(const CAABox& bounds,
                                                                      const SPrimitiveShapeInfo& info,
                                                                      TComponentIds& out) const {
  if (mState != kAS_Loaded || !mBounds.DoBoundsOverlap(bounds)) {
    return;
  }
  const int count = mComponentBounds.size();
  for (int i = 0; i < count; ++i) {
    if (!bounds.DoBoundsOverlap(mComponentBounds[i])) {
      continue;
    }
    const SPrimitiveShapeInfo& other = mShapeInfos[i];
    const bool overlap =
        other.mShapes == nullptr
            ? NTouchableUtils::PointInsideShapeList(other.mTransform->GetColumn(3), *info.mShapes,
                                                    GetTransformData(info))
            : NTouchableUtils::DoShapeListsOverlap(*info.mShapes, GetTransformData(info), *other.mShapes,
                                                   GetTransformData(other));
    if (overlap) {
      out.reserve_by_double_for_push_back_if_overflowed();
      out.push_back(TUniqueId(mComponents[i]));
    }
  }
}

void CComponentSpatialLookup::GetComponentsInAABox(const CAABox& box, TComponentIds& out) const {
  for (const CAreaSpatialInfo& area : mAreas) {
    area.GetComponentsInAABox(box, out);
  }
}

void CComponentSpatialLookup::CAreaSpatialInfo::GetComponentsInAABox(const CAABox& box, TComponentIds& out) const {
  if (mState != kAS_Loaded || !mBounds.DoBoundsOverlap(box)) {
    return;
  }
  const int count = mComponentBounds.size();
  for (int i = 0; i < count; ++i) {
    if (!box.DoBoundsOverlap(mComponentBounds[i])) {
      continue;
    }
    const SPrimitiveShapeInfo& other = mShapeInfos[i];
    if (other.mShapes != nullptr &&
        !NTouchableUtils::DoBoundsOverlapWithShapeList(box, *other.mShapes, GetTransformData(other))) {
      continue;
    }
    out.reserve_by_double_for_push_back_if_overflowed();
    out.push_back(TUniqueId(mComponents[i]));
  }
}

void CComponentSpatialLookup::GetComponentsInBoundsForArea(const TPrimitiveShapeList& shapes, const CTransform4f& xf,
                                                           const CVector3f& scale, TAreaId area,
                                                           TComponentIds& out) const {
  if (area != kInvalidAreaUniqueId) {
    const CAABox bounds = NTouchableUtils::CalculatePrimitiveShapesBoundingBox(
        shapes, NTouchableUtils::SShapeTransformData(xf, scale, CVector3f(0.f, 0.f, 0.f)));
    mAreas[area.Value()].GetComponentsInBounds(bounds, SPrimitiveShapeInfo(&shapes, xf, scale), out);
  }
}

void CComponentSpatialLookup::VisitAllComponents(IComponentSpatialVisitorNc& visitor) const {
  for (const CAreaSpatialInfo& area : mAreas) {
    area.VisitAllComponents(visitor);
  }
}

void CComponentSpatialLookup::CAreaSpatialInfo::VisitAllComponents(IComponentSpatialVisitorNc& visitor) const {
  if (mState == kAS_Loaded) {
    for (const TUniqueId& component : mComponents) {
      visitor.Visit(component);
    }
  }
}

void CComponentSpatialLookup::VisitAllComponentsForArea(TAreaId area, IComponentSpatialVisitorNc& visitor) const {
  if (area != kInvalidAreaUniqueId) {
    mAreas[area.Value()].VisitAllComponents(visitor);
  }
}
