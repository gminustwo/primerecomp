#include "MetroidPrime/NComponentSpatialLookup.hpp"

#include "MetroidPrime/CComponentSpatialLookup.hpp"
#include "MetroidPrime/InvalidIds.hpp"

namespace NComponentSpatialLookup {

CComponentHandle CComponentHandle::CreateInvalidHandle() { return CComponentHandle(); }

CComponentHandle::CComponentHandle() : mComponent(kInvalidUniqueId), mArea(kInvalidAreaUniqueId) {}

CComponentHandle::CComponentHandle(rstl::ncrc_ptr< CComponentSpatialLookup > lookup, TUniqueId component, TAreaId area)
: mLookup(lookup), mComponent(component), mArea(area) {}

CComponentHandle::~CComponentHandle() {
  if (mLookup) {
    mLookup->RemoveComponent(mComponent, mArea);
  }
}

CComponentHandle::CComponentHandle(CComponentHandle&& other)
: mLookup(rstl::move(other.mLookup)), mComponent(other.mComponent), mArea(other.mArea) {
  other.mLookup = rstl::ncrc_ptr< CComponentSpatialLookup >();
}

// The game doesn't take the component this one had out of its lookup.
CComponentHandle& CComponentHandle::operator=(CComponentHandle&& other) {
  if (this != &other) {
    mLookup = rstl::move(other.mLookup);
    mComponent = other.mComponent;
    mArea = other.mArea;
    other.mLookup = rstl::ncrc_ptr< CComponentSpatialLookup >();
  }
  return *this;
}

void CComponentHandle::Update(const TPrimitiveShapeList* shapes, const CTransform4f& xf, const CVector3f& scale) {
  mLookup->UpdateComponent(mComponent, mArea, shapes, xf, scale);
}

void CComponentHandle::UpdateTransform(const CTransform4f& xf, const CVector3f& scale) {
  mLookup->UpdateComponentTransform(mComponent, mArea, xf, scale);
}

} // namespace NComponentSpatialLookup
