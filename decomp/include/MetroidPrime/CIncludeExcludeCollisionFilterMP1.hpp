#pragma once

#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CExcludeSomeCollisionFilter.hpp"
#include "Collision/CIncludeAllCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/COrientationCollisionFilter.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "types.h"

class CInputStream;

// The GameCube game's material filters for the new collision: what each asks of a material is
// asked of its translation (see NGamePhysicsUtilsMP1).
class COrientationCollisionFilterMP1 : public ICollisionFilter {
public:
  COrientationCollisionFilterMP1(const CMaterialListMP1& list);
  COrientationCollisionFilterMP1(CInputStream& in);
  ~COrientationCollisionFilterMP1() override {}
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;

private:
  COrientationCollisionFilter mFilter;
};
CHECK_SIZEOF(COrientationCollisionFilterMP1, 0x18);

class CIncludeCollisionFilterMP1 : public ICollisionFilter {
public:
  CIncludeCollisionFilterMP1(const CMaterialListMP1& list);
  CIncludeCollisionFilterMP1(CInputStream& in);
  ~CIncludeCollisionFilterMP1() override {}
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;
  inline CIncludeCollisionFilter& Positive() { return mPositive; }

private:
  CIncludeCollisionFilter mPositive;
  CExcludeSomeCollisionFilter mNegative;
  COrientationCollisionFilterMP1 mOrientation;
};
CHECK_SIZEOF(CIncludeCollisionFilterMP1, 0x40);

class CExcludeCollisionFilterMP1 : public ICollisionFilter {
public:
  CExcludeCollisionFilterMP1(const CMaterialListMP1& list);
  CExcludeCollisionFilterMP1(CInputStream& in);
  ~CExcludeCollisionFilterMP1() override {}
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;

  inline const CExcludeCollisionFilter& GetPositive() const { return mPositive; }

private:
  CExcludeCollisionFilter mPositive;
  CIncludeAllCollisionFilter mNegative;
  COrientationCollisionFilterMP1 mOrientation;
};
CHECK_SIZEOF(CExcludeCollisionFilterMP1, 0x40);

class CIncludeExcludeCollisionFilterMP1 : public ICollisionFilter {
public:
  CIncludeExcludeCollisionFilterMP1(const CMaterialFilterMP1& filter);
  CIncludeExcludeCollisionFilterMP1(CInputStream& in);
  ~CIncludeExcludeCollisionFilterMP1() override {}
  bool Passes(const CCollidableObject& object, const CCollisionMaterial& material) const override;
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override;
  void PutTo(COutputStream& out) const override;
  inline CIncludeCollisionFilterMP1& Include() { return mInclude; }
  inline const CExcludeCollisionFilterMP1& GetExcludeFilter() const { return mExclude; }

private:
  CIncludeCollisionFilterMP1 mInclude;
  CExcludeCollisionFilterMP1 mExclude;
  CMaterialFilterMP1::EFilterType mType;
};
CHECK_SIZEOF(CIncludeExcludeCollisionFilterMP1, 0x90);
