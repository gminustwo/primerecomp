#include "Collision/CCollisionMaterial.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

using namespace NCollisionMaterial;

static const uint kDefaultFilters = 0x3e000;
static const uint kAllBehaviors = 0x3fff;
static const uint kAllFilters = 0x3fffff;

CCollisionMaterial::CCollisionMaterial(ECollisionOrientation orientation, EMaterialType material,
                                       EWorldType world, uint behaviors, uint filters)
: mOrientation(orientation)
, mMaterial(material)
, mWorld(world)
, mBehaviors(behaviors)
, mFilters(filters) {}

CCollisionMaterial::CCollisionMaterial(CInputStream& in)
: mOrientation(ECollisionOrientation(in.ReadUint32()))
, mMaterial(EMaterialType(in.ReadUint32()))
, mWorld(EWorldType(in.ReadUint32()))
, mBehaviors(in.ReadUint32())
, mFilters(in.ReadUint32()) {}

void CCollisionMaterial::PutTo(COutputStream& out) const {
  out.WriteUint32(mOrientation);
  out.WriteUint32(mMaterial);
  out.WriteUint32(mWorld);
  out.WriteUint32(mBehaviors);
  out.WriteUint32(mFilters);
}

CCollisionMaterial CCollisionMaterial::DefaultCollisionMaterial() {
  return CCollisionMaterial(kCO_None, kMT_None, kWT_None, 0, kDefaultFilters);
}

CCollisionMaterial CCollisionMaterial::BuildFromLists(const CCollisionBehaviorList& behaviors,
                                                      const CCollisionFilterList& filters) {
  return CCollisionMaterial(kCO_None, kMT_None, kWT_None, behaviors.GetValue(),
                            filters.GetValue());
}

CCollisionMaterial CCollisionMaterial::MergeSurfaceWithObjectMaterial(CCollisionMaterial surface,
                                                                      CCollisionMaterial object) {
  return CCollisionMaterial(surface.mOrientation, surface.mMaterial, surface.mWorld,
                            object.mBehaviors | surface.mBehaviors,
                            object.mFilters | surface.mFilters);
}

void CCollisionMaterial::UnionWith(const CCollisionMaterial& other) {
  if (mMaterial == kMT_None) {
    mMaterial = other.mMaterial;
  }
  if (mWorld == kWT_None) {
    mWorld = other.mWorld;
  }
  mBehaviors |= other.mBehaviors;
  mFilters |= other.mFilters;
}

void CCollisionMaterial::IntersectWith(const CCollisionMaterial& other) {
  if (mMaterial != other.mMaterial) {
    mMaterial = kMT_None;
  }
  if (mWorld != other.mWorld) {
    mWorld = kWT_None;
  }
  mBehaviors &= other.mBehaviors;
  mFilters &= other.mFilters;
}

EMaterialType CCollisionMaterial::GetMaterialType() const { return mMaterial; }

EWorldType CCollisionMaterial::GetWorldType() const { return mWorld; }

CCollisionMaterial CCollisionMaterial::EmptyCollisionMaterial() {
  return CCollisionMaterial(kCO_None, kMT_None, kWT_None, 0, 0);
}

CCollisionMaterial CCollisionMaterial::FullCollisionMaterial() {
  return CCollisionMaterial(kCO_None, kMT_None, kWT_None, kAllBehaviors, kAllFilters);
}

CCollisionBehaviorList CCollisionMaterial::GetBehaviorList() const {
  return CCollisionBehaviorList(mBehaviors);
}

CCollisionFilterList CCollisionMaterial::GetFilterList() const { return CCollisionFilterList(mFilters); }
