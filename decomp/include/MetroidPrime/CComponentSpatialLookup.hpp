#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/array.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTransform4f;
class CVector3f;
class IComponentSpatialVisitorNc;

// Where the components of one kind are, area by area. The names of the fields are guesses.
class CComponentSpatialLookup {
public:
  typedef rstl::growable_reserved_vector< TUniqueId, 128 > TComponentIds;

  enum EAreaState { kAS_Unloaded, kAS_Loading, kAS_Loaded }; // guesses; an area that is going counts as loading

  // The shapes and the place of a component. They stay the component's.
  struct SPrimitiveShapeInfo {
    inline SPrimitiveShapeInfo(const TPrimitiveShapeList* shapes, const CTransform4f& xf, const CVector3f& scale)
    : mShapes(shapes), mTransform(&xf), mScale(&scale) {}
    inline CAABox CalculateBounds() const;

    const TPrimitiveShapeList* mShapes; // null: only a point
    const CTransform4f* mTransform;
    const CVector3f* mScale;
  };

  class CAreaSpatialInfo {
  public:
    inline CAreaSpatialInfo();
    void AddComponent(TUniqueId component, const CAABox& bounds, const SPrimitiveShapeInfo& info);
    void UpdateComponent(TUniqueId component, const CAABox& bounds, const SPrimitiveShapeInfo& info);
    void UpdateComponentTransform(TUniqueId component, const CTransform4f& xf, const CVector3f& scale);
    void RemoveComponent(TUniqueId component);
    void SetAreaState(EAreaState state); // an area that goes takes its components with it
    void GetComponentsInBounds(const CAABox& bounds, const SPrimitiveShapeInfo& info, TComponentIds& out) const;
    void GetComponentsInAABox(const CAABox& box, TComponentIds& out) const;
    void VisitAllComponents(IComponentSpatialVisitorNc& visitor) const;

  private:
    EAreaState mState;
    CAABox mBounds; // of all of them; only ever grows
    // Which category they are counted in isn't known.
    typedef rstl::tracked_allocator< IAllocator::ECategory(37), IAllocator::EHint(0), 8 > TAllocator;
    rstl::vector< TUniqueId, TAllocator > mComponents;
    rstl::vector< CAABox, TAllocator > mComponentBounds;
    rstl::vector< SPrimitiveShapeInfo, TAllocator > mShapeInfos;
  };
  CHECK_SIZEOF(CAreaSpatialInfo, 0x50);

  inline CComponentSpatialLookup() {}

  void AddComponent(TUniqueId component, TAreaId area, const TPrimitiveShapeList* shapes, const CTransform4f& xf,
                    const CVector3f& scale);
  void UpdateComponent(TUniqueId component, TAreaId area, const TPrimitiveShapeList* shapes, const CTransform4f& xf,
                       const CVector3f& scale);
  void UpdateComponentTransform(TUniqueId component, TAreaId area, const CTransform4f& xf, const CVector3f& scale);
  void RemoveComponent(TUniqueId component, TAreaId area);
  void MarkAreaState(TAreaId area, EAreaState state);
  void Update();
  void GetComponentsInBounds(const TPrimitiveShapeList& shapes, const CTransform4f& xf, const CVector3f& scale,
                             TComponentIds& out) const;
  void GetComponentsInAABox(const CAABox& box, TComponentIds& out) const;
  void GetComponentsInBoundsForArea(const TPrimitiveShapeList& shapes, const CTransform4f& xf, const CVector3f& scale,
                                    TAreaId area, TComponentIds& out) const;
  void VisitAllComponents(IComponentSpatialVisitorNc& visitor) const;
  void VisitAllComponentsForArea(TAreaId area, IComponentSpatialVisitorNc& visitor) const;

private:
  rstl::array< CAreaSpatialInfo, 32 > mAreas;
};
CHECK_SIZEOF(CComponentSpatialLookup, 0xa00);

inline CComponentSpatialLookup::CAreaSpatialInfo::CAreaSpatialInfo()
: mState(kAS_Unloaded), mBounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f)) {}
