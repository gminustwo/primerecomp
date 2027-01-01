#include "MetroidPrime/CCollisionWarpMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"

#include <float.h>

static const CIncludeExcludeCollisionFilterMP1 skCollisionFilter(
    CMaterialFilterMP1::MakeIncludeExclude(CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_ProjectilePassthrough)));

CCollisionWarpMP1::CCollisionWarpMP1(CStateManager& mgr) : mMgr(&mgr), mActive(false) {}

bool CCollisionWarpMP1::UpdateWarp() { return mActive; }

void CCollisionWarpMP1::ModifyParticles(int count, int stride, int*, CVector3f* previousPositions,
                                        CVector3f* positions, CVector3f* velocities, CColor4f16*, float*, float*) {
  if (mMgr == nullptr || count <= 0) {
    return;
  }
  for (int i = 0; i < count; ++i) {
    const long offset = long(i) * stride;
    const CVector3f& previous = *reinterpret_cast< CVector3f* >(reinterpret_cast< uchar* >(previousPositions) + offset);
    CVector3f& position = *reinterpret_cast< CVector3f* >(reinterpret_cast< uchar* >(positions) + offset);
    CVector3f& velocity = *reinterpret_cast< CVector3f* >(reinterpret_cast< uchar* >(velocities) + offset);

    const CVector3f delta = position - previous;
    if (delta.MagSquared() < FLT_EPSILON * 10000.f) {
      continue;
    }
    const CVector3f dir = delta.AsNormalized();
    const CVector3f start = previous - dir * 0.5f;
    const float length = (position - start).Magnitude();
    const CRayCastResultMP1 result = static_cast< CStateManagerGameLogicMP1* >(mMgr->GameLogic())
                                         ->RayStaticIntersection(start, dir, length, skCollisionFilter);
    if (!result.IsValid()) {
      continue;
    }

    const CVector3f& normal = result.GetPlane().GetNormal();
    const float height = result.GetPlane().GetHeight(position);
    if (height > 0.f) {
      continue;
    }
    position -= normal * height;
    const float speed = CVector3f::Dot(normal, velocity);
    if (speed < 0.f) {
      const float fraction = -1.f - result.GetPlane().GetHeight(position - velocity) / speed;
      position += velocity * fraction;
      velocity -= velocity * 0.001f;
    }
  }
}

bool CCollisionWarpMP1::IsActivated() { return mActive; }

uint CCollisionWarpMP1::Get4CharID() { return 'CWRP'; }
