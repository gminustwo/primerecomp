#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static const CFourCC kType('I', 'E', 'C', '1');

static inline bool Includes(CMaterialFilterMP1::EFilterType type) {
  return type == CMaterialFilterMP1::kFT_Include || type == CMaterialFilterMP1::kFT_IncludeExclude;
}

static inline bool Excludes(CMaterialFilterMP1::EFilterType type) {
  return type == CMaterialFilterMP1::kFT_Exclude || type == CMaterialFilterMP1::kFT_IncludeExclude;
}

// A list the type doesn't use stands for everything or nothing when it is empty.
static inline CMaterialListMP1 GetInclude(const CMaterialFilterMP1& filter) {
  const CMaterialListMP1& list = filter.GetIncludeList();
  return list.GetValue() < 2 && !Includes(filter.GetType()) ? CMaterialListMP1(0xfffffffful) : list;
}

static inline CMaterialListMP1 GetExclude(const CMaterialFilterMP1& filter) {
  const CMaterialListMP1& list = filter.GetExcludeList();
  return list.GetValue() < 2 && !Excludes(filter.GetType()) ? CMaterialListMP1() : list;
}

CIncludeExcludeCollisionFilterMP1::CIncludeExcludeCollisionFilterMP1(const CMaterialFilterMP1& filter)
: mInclude(GetInclude(filter)), mExclude(GetExclude(filter)), mType(filter.GetType()) {}

// Its filters' types come before them in a stream, and aren't looked at.
CIncludeExcludeCollisionFilterMP1::CIncludeExcludeCollisionFilterMP1(CInputStream& in)
: mInclude((CFourCC(in), in))
, mExclude((CFourCC(in), in))
, mType(CMaterialFilterMP1::EFilterType(in.ReadUint32())) {}

bool CIncludeExcludeCollisionFilterMP1::Passes(const CCollidableObject& object,
                                               const CCollisionMaterial& material) const {
  if (Includes(mType) && !mInclude.Passes(object, material)) {
    return false;
  }
  return !(Excludes(mType) && !mExclude.Passes(object, material));
}

bool CIncludeExcludeCollisionFilterMP1::SurfaceCollisionPasses(const CCollidableObject& object,
                                                               const CCollisionMaterial& material,
                                                               const CUnitVector3f& normal) const {
  if (Includes(mType) && !mInclude.SurfaceCollisionPasses(object, material, normal)) {
    return false;
  }
  return !(Excludes(mType) && !mExclude.SurfaceCollisionPasses(object, material, normal));
}

void CIncludeExcludeCollisionFilterMP1::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  mInclude.PutTo(out);
  mExclude.PutTo(out);
  out.WriteUint32(mType);
}
