#include "MetroidPrime/CMapWorldMP1.hpp"

#include "GuiSys/CGuiMap.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "rstl/ncrc_ptr.hpp"

#include <float.h>

extern "C" int rand();

static inline CVector2f operator+(const CVector2f& a, const CVector2f& b) {
  return CVector2f(a.GetX() + b.GetX(), a.GetY() + b.GetY());
}

static inline CVector2f operator-(const CVector2f& a, const CVector2f& b) {
  return CVector2f(a.GetX() - b.GetX(), a.GetY() - b.GetY());
}

namespace {

class Circle2 {
public:
  Circle2() : mCenter(CVector2f::skZeroVector), mRadius(0.f) {}
  CVector2f& Center() { return mCenter; }
  float& Radius() { return mRadius; }
  const CVector2f& GetCenter() const { return mCenter; }
  float GetRadius() const { return mRadius; }

private:
  CVector2f mCenter;
  float mRadius; // squared until the end
};

struct Support {
  int mCount;
  int mIndices[3];

  bool Contains(int idx, CVector2f** points) const {
    for (int i = 0; i < mCount; ++i) {
      const CVector2f delta = *points[idx] - *points[mIndices[i]];
      if (delta.MagSquared() < 0.01f) {
        return true;
      }
    }
    return false;
  }
};

} // namespace

static bool PointInsideCircle(const CVector2f& point, const Circle2& circle, float& distance) {
  const CVector2f delta = point - circle.GetCenter();
  float distanceSquared = delta.MagSquared();
  distance = distanceSquared - circle.GetRadius();
  return distance <= 0.f;
}

static Circle2 ExactCircle1(const CVector2f& point) {
  Circle2 result;
  result.Center() = point;
  result.Radius() = 0.f;
  return result;
}

static Circle2 ExactCircle2(const CVector2f& a, const CVector2f& b) {
  Circle2 result;
  result.Center() = 0.5f * (a + b);
  const CVector2f delta = b - a;
  result.Radius() = 0.25f * delta.MagSquared();
  return result;
}

static Circle2 ExactCircle3(const CVector2f& a, const CVector2f& b, const CVector2f& c) {
  const CVector2f d1 = b - a;
  const CVector2f d2 = c - a;
  const float x1 = d1.GetX();
  const float y1 = d1.GetY();
  const float x2 = d2.GetX();
  const float y2 = d2.GetY();
  const float halfMag1 = 0.5f * d1.MagSquared();
  const float halfMag2 = 0.5f * d2.MagSquared();
  const float determinant = x1 * y2 - y1 * x2;
  Circle2 result;
  if (__builtin_fabsf(determinant) > 0.01f) {
    const float inverse = 1.f / determinant;
    CVector2f offset = CVector2f::skZeroVector;
    offset[0] = inverse * (y2 * halfMag1 - y1 * halfMag2);
    offset[1] = inverse * (x1 * halfMag2 - x2 * halfMag1);
    result.Center() = a + offset;
    result.Radius() = offset.MagSquared();
  } else {
    result.Center() = CVector2f::skZeroVector;
    result.Radius() = FLT_MAX;
  }
  return result;
}

static Circle2 UpdateSupport1(int idx, CVector2f** points, Support& support) {
  Circle2 result = ExactCircle2(*points[support.mIndices[0]], *points[idx]);
  support.mCount = 2;
  support.mIndices[1] = idx;
  return result;
}

static Circle2 UpdateSupport2(int idx, CVector2f** points, Support& support) {
  const CVector2f& a = *points[support.mIndices[0]];
  const CVector2f& b = *points[support.mIndices[1]];
  const CVector2f& point = *points[idx];
  Circle2 circles[3];
  float distance;
  int best = -1;
  float minRadius = FLT_MAX;
  circles[0] = ExactCircle2(a, point);
  if (PointInsideCircle(b, circles[0], distance)) {
    minRadius = circles[0].GetRadius();
    best = 0;
  }
  circles[1] = ExactCircle2(b, point);
  if (circles[1].GetRadius() < minRadius && PointInsideCircle(a, circles[1], distance)) {
    best = 1;
  }
  Circle2 result;
  if (best != -1) {
    result = circles[best];
    support.mIndices[1 - best] = idx;
  } else {
    result = ExactCircle3(a, b, point);
    support.mCount = 3;
    support.mIndices[2] = idx;
  }
  return result;
}

static Circle2 UpdateSupport3(int idx, CVector2f** points, Support& support) {
  const CVector2f& a = *points[support.mIndices[0]];
  const CVector2f& b = *points[support.mIndices[1]];
  const CVector2f& c = *points[support.mIndices[2]];
  const CVector2f& point = *points[idx];
  Circle2 circles[6];
  float distance;
  int best = -1;
  int fallback = -1;
  float minRadius = FLT_MAX;
  float minDistance = FLT_MAX;

  circles[0] = ExactCircle2(a, point);
  if (PointInsideCircle(b, circles[0], distance)) {
    if (PointInsideCircle(c, circles[0], distance)) {
      minRadius = circles[0].GetRadius();
      best = 0;
    } else {
      minDistance = distance;
      fallback = 0;
    }
  } else {
    minDistance = distance;
    fallback = 0;
  }

  circles[1] = ExactCircle2(b, point);
  if (circles[1].GetRadius() < minRadius) {
    if (PointInsideCircle(a, circles[1], distance)) {
      if (PointInsideCircle(c, circles[1], distance)) {
        minRadius = circles[1].GetRadius();
        best = 1;
      } else if (distance < minDistance) {
        minDistance = distance;
        fallback = 1;
      }
    } else if (distance < minDistance) {
      minDistance = distance;
      fallback = 1;
    }
  }

  circles[2] = ExactCircle2(c, point);
  if (circles[2].GetRadius() < minRadius) {
    if (PointInsideCircle(a, circles[2], distance)) {
      if (PointInsideCircle(b, circles[2], distance)) {
        minRadius = circles[2].GetRadius();
        best = 2;
      } else if (distance < minDistance) {
        minDistance = distance;
        fallback = 2;
      }
    } else if (distance < minDistance) {
      minDistance = distance;
      fallback = 2;
    }
  }

  circles[3] = ExactCircle3(a, b, point);
  if (circles[3].GetRadius() < minRadius) {
    if (PointInsideCircle(c, circles[3], distance)) {
      minRadius = circles[3].GetRadius();
      best = 3;
    } else if (distance < minDistance) {
      minDistance = distance;
      fallback = 3;
    }
  }

  circles[4] = ExactCircle3(a, c, point);
  if (circles[4].GetRadius() < minRadius) {
    if (PointInsideCircle(b, circles[4], distance)) {
      minRadius = circles[4].GetRadius();
      best = 4;
    } else if (distance < minDistance) {
      minDistance = distance;
      fallback = 4;
    }
  }

  circles[5] = ExactCircle3(b, c, point);
  if (circles[5].GetRadius() < minRadius) {
    if (PointInsideCircle(a, circles[5], distance)) {
      best = 5;
    } else if (distance < minDistance) {
      fallback = 5;
    }
  }

  if (best == -1) {
    best = fallback;
  }
  Circle2 result = circles[best];
  switch (best) {
  case 0:
    support.mCount = 2;
    support.mIndices[1] = idx;
    break;
  case 1:
    support.mCount = 2;
    support.mIndices[0] = idx;
    break;
  case 2:
    support.mCount = 2;
    support.mIndices[0] = support.mIndices[2];
    support.mIndices[1] = idx;
    break;
  case 3:
    support.mIndices[2] = idx;
    break;
  case 4:
    support.mIndices[1] = idx;
    break;
  case 5:
    support.mIndices[0] = idx;
    break;
  }
  return result;
}

typedef Circle2 (*FUpdateSupport)(int, CVector2f**, Support&);
static const FUpdateSupport skUpdateSupport[4] = {nullptr, UpdateSupport1, UpdateSupport2, UpdateSupport3};

// The smallest circle around the points.
static inline Circle2 MinCircle(int count, const CVector2f* points) {
  CVector2f** const shuffled = NEW CVector2f*[count];
  for (int i = 0; i < count; ++i) {
    shuffled[i] = const_cast< CVector2f* >(&points[i]);
  }
  for (int i = count - 1; i > 0; --i) {
    const int j = rand() % (i + 1);
    if (j != i) {
      CVector2f* const swapped = shuffled[i];
      shuffled[i] = shuffled[j];
      shuffled[j] = swapped;
    }
  }
  Circle2 result = ExactCircle1(*shuffled[0]);
  Support support;
  support.mCount = 1;
  support.mIndices[0] = 0;
  int i = 1;
  while (i < count) {
    if (!support.Contains(i, shuffled)) {
      float distance;
      if (!PointInsideCircle(*shuffled[i], result, distance)) {
        const Circle2 next = skUpdateSupport[support.mCount](i, shuffled, support);
        if (next.GetRadius() > result.GetRadius()) {
          result = next;
          i = 0;
          continue;
        }
      }
    }
    ++i;
  }
  delete[] shuffled;
  result.Radius() = CMath::SqrtF(result.GetRadius());
  return result;
}

// Its sphere stays as it is while the player is here.
static constexpr CObjectId
    skKeepsWorldSphere(CGuid(0xce44a797, 0xc442, 0x4128, 0x83, 0x72, 0x69, 0x46, 0x26, 0xa8, 0x37, 0x22));

CMapWorldMP1::CMapWorldMP1(const CGuiMap* map)
: mName(map->GetName()), mWorldSpherePoint(0.f, 0.f, 0.f), mWorldSphereRadius(0.f), mWorldSphereHalfDepth(0.f) {
  mAreas.reserve(map->GetAreas().size());
  const CGuiMap::TAreas::value_vector& areas = map->GetAreas().values();
  for (CGuiMap::TAreas::value_vector::const_iterator it = areas.begin(); it != areas.end(); ++it) {
    const rstl::ncrc_ptr< CMapAreaMP1 > area = rstl::make_ncrc_ptr< CMapAreaMP1 >(*it);
    mAreas.insert_sorted(area->GetAreaAssetId(), area);
  }
  AssembleMappableObjectData();
}

CMapWorldMP1::~CMapWorldMP1() {}

static inline int IconForType(uint type) {
  static const int kIcons[11] = {7, 8, 3, 4, 5, 6, 0, 1, -1, 1, 2};
  const uint icon = type - CMappableObjectMP1::kMOT_DownArrowYellow;
  return icon < 11 ? kIcons[icon] : -1;
}

template < typename T >
static inline void MakeRoom(T& items, ulong count) {
  if (ulong(long(items.capacity())) < count) {
    ulong capacity = ulong(long(items.capacity() == 0 ? 1 : items.capacity() * 2));
    while (capacity < count) {
      capacity *= 2;
    }
    items.reserve(capacity);
  }
}

void CMapWorldMP1::AssembleMappableObjectData() {
  NGuiMapFormat::CMappableObjectData::TDoors doors;
  NGuiMapFormat::CMappableObjectData::TIcons icons;
  NGuiMapFormat::CMappableObjectData::TRangesTable ranges;
  ranges.reserve(mAreas.values().size());
  for (TAreas::value_vector::iterator it = mAreas.values().begin(); it != mAreas.values().end(); ++it) {
    if (!*it) {
      continue;
    }
    NGuiMapFormat::CMappableObjectData::TRanges areaRanges(3);
    areaRanges[CMappableObjectMP1::kDK_Door].mFirst = doors.size();
    areaRanges[CMappableObjectMP1::kDK_Icon].mFirst = icons.size();
    const CTransform4f& areaXf = (*it)->GetTransform();
    const int count = (*it)->GetMappableObjects().size();
    for (int i = 0; i < count; ++i) {
      CMappableObjectMP1& object = (*it)->MappableObjects()[i];
      if (object.GetVisibilityMode() == CMappableObjectMP1::kVM_Never) {
        continue;
      }
      if (object.GetDrawKind() == CMappableObjectMP1::kDK_Icon) {
        object.SetDrawIndex(icons.size());
        MakeRoom(icons, long(icons.size()) + 1);
        NGuiMapFormat::SIconInstance icon;
        icon.mPosition = (areaXf * object.GetScaledTransform()).GetTranslation();
        icon.mIcon = IconForType(object.GetType());
        icon.mAreaIndex = (*it)->GetAreaIndex();
        icons.push_back(icon);
        ++areaRanges[CMappableObjectMP1::kDK_Icon].mCount;
      } else if (object.GetDrawKind() == CMappableObjectMP1::kDK_Door) {
        object.SetDrawIndex(doors.size());
        NGuiMapFormat::SDoorInstance door;
        door.mTransform = areaXf * object.GetScaledTransform();
        door.mColor = object.GetColor();
        MakeRoom(doors, long(doors.size()) + 1);
        doors.push_back(door);
        ++areaRanges[CMappableObjectMP1::kDK_Door].mCount;
      }
    }
    ranges.insert_sorted((*it)->GetAreaIndex(), areaRanges);
  }
  NGuiMapFormat::CMappableObjectData data(doors, icons, ranges);
  mMappableObjectData.reset(NEW NGuiMapFormat::CMappableObjectData(rstl::move(data)));
}

bool CMapWorldMP1::HasMapArea(const CObjectId& area) const { return mAreas.find_sorted(area) != nullptr; }

const rstl::ncrc_ptr< CMapAreaMP1 >& CMapWorldMP1::GetMapArea(const CObjectId& area) const {
  if (const rstl::ncrc_ptr< CMapAreaMP1 >* found = mAreas.find_sorted(area)) {
    return *found;
  }
  return mAreas.insert_unique_sorted(area, rstl::make_ncrc_ptr< CMapAreaMP1 >());
}

rstl::vector< CObjectId > CMapWorldMP1::GetVisibleAreas(const CStateManager& mgr, const IWorldMP1& world,
                                                        const CMapWorldInfoMP1& info) const {
  rstl::vector< CObjectId > result;
  result.reserve(mAreas.size());
  for (TAreas::key_vector::const_iterator it = mAreas.keys().begin(), end = mAreas.keys().end(); it != end; ++it) {
    if (IsMapAreaValid(mgr, world, *it, true)) {
      const CMapAreaMP1* const area = GetMapArea(*it).get();
      if (area && area->GetIsVisibleToAutoMapper(info.IsWorldOrAreaMapped(*it), info.IsAreaVisitedOrRhsVisible(*it))) {
        result.push_back(*it);
      }
    }
  }
  return result;
}

bool CMapWorldMP1::IsMapAreaValid(const CStateManager& mgr, const IWorldMP1& world, const CObjectId& area,
                                  bool needsMap) const {
  const CStateManagerGameLogicMP1& logic = *static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic());
  const rstl::ncrc_ptr< const CAreaGameLogicMP1 > areaLogic = logic.GetAreaGameLogic(area);
  if (areaLogic && !areaLogic->GetX15()) {
    return false;
  }
  const rstl::ncrc_ptr< CMapAreaMP1 >& mapArea = GetMapArea(area);
  return !(needsMap && mapArea->GetAreaAssetId() == CObjectId::Invalid());
}

void CMapWorldMP1::RecalculateWorldSphere(const CStateManager& mgr, const CMapWorldInfoMP1& info,
                                          const IWorldMP1& world) const {
  if (mgr.AreaManager()->GetCurrentAreaAssetId() == skKeepsWorldSphere) {
    return;
  }
  rstl::vector< CVector2f > coords;
  coords.reserve(mAreas.size() * 8);
  float yMin = FLT_MAX;
  float yMax = -FLT_MAX;
  for (TAreas::key_vector::const_iterator it = mAreas.keys().begin(), end = mAreas.keys().end(); it != end; ++it) {
    if (IsMapAreaValid(mgr, world, *it, true)) {
      const rstl::ncrc_ptr< CMapAreaMP1 >& area = GetMapArea(*it);
      if (area->GetIsVisibleToAutoMapper(info.IsWorldOrAreaMapped(*it), info.IsAreaVisitedOrRhsVisible(*it))) {
        const CAABox box = area->GetBoundingBox();
        for (int i = 0; i < 8; ++i) {
          const CVector3f point = box.GetPoint(i);
          coords.push_back(CVector2f(point.GetX(), point.GetZ()));
          yMin = rstl::min_val(point.GetY(), yMin);
          yMax = rstl::max_val(point.GetY(), yMax);
        }
      }
    }
  }
  if (coords.size() > 0) {
    const Circle2 circle = MinCircle(coords.size(), coords.data());
    mWorldSphereRadius = circle.GetRadius();
    mWorldSpherePoint =
        CVector3f(circle.GetCenter().GetX(), (yMax + yMin) * 0.5f, circle.GetCenter().GetY());
    mWorldSphereHalfDepth = (yMax - yMin) * 0.5f;
  }
}

// The offset is where the level is in the universe.
CVector3f CMapWorldMP1::ConstrainToWorldVolume(const CVector3f& point, const CVector3f& offset,
                                               const CVector3f& lookVec) const {
  const CTransform4f toUniverse = CTransform4f::Translate(offset);
  const CVector3f local = toUniverse.GetQuickInverse() * point;
  CVector3f result = local;
  if (__builtin_fabsf(lookVec.GetY()) > FLT_EPSILON) {
    const float above = local.GetY() - (mWorldSpherePoint.GetY() + mWorldSphereHalfDepth);
    const float below = local.GetY() - (mWorldSpherePoint.GetY() - mWorldSphereHalfDepth);
    if (above > 0.f) {
      result = local + (-above / lookVec.GetY()) * lookVec;
    } else if (below < 0.f) {
      result = local + (-below / lookVec.GetY()) * lookVec;
    }
  } else {
    result.SetY(CMath::Clamp(mWorldSpherePoint.GetY() - mWorldSphereHalfDepth, result.GetY(),
                             mWorldSpherePoint.GetY() + mWorldSphereHalfDepth));
  }
  const CVector2f delta(local.GetX() - mWorldSpherePoint.GetX(), local.GetZ() - mWorldSpherePoint.GetZ());
  if (delta.Magnitude() > mWorldSphereRadius) {
    const CVector2f edge = delta.AsNormalized() * mWorldSphereRadius;
    result.SetX(edge.GetX() + mWorldSpherePoint.GetX());
    result.SetZ(edge.GetY() + mWorldSpherePoint.GetZ());
  }
  return toUniverse * result;
}

void CMapWorldMP1::CopyMappableObjectData(rstl::single_ptr< NGuiMapFormat::CMappableObjectData >& out) const {
  NGuiMapFormat::CMappableObjectData data(*mMappableObjectData);
  out.reset(NEW NGuiMapFormat::CMappableObjectData(rstl::move(data)));
}
