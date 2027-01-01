#include "MetroidPrime/Typedefs/GameSurface/CGameSurfacePlane.hpp"

#include "Kyoto/Math/CTransform4f.hpp"

static inline CUnitVector3f GetAxis(const CTransform4f& xf, int column) {
  return CUnitVector3f(xf.Get(0, column), xf.Get(1, column), xf.Get(2, column));
}

CGameSurfacePlane::CGameSurfacePlane(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameSurface(properties)
, mSurface(CPlane(static_cast< const CUnitVector3f& >(CVector3f::skUpVector), 0.f), CVector3f::skRightVector,
           CVector3f::skForwardVector, CVector3f::skZeroVector, 0.f, 0.f) {}

CGameSurfacePlane::~CGameSurfacePlane() {}

TYPEDEF_CLASS_SOURCE(GameSurfacePlane, 0x982529a5)
TYPEDEF_CLASS_BUILDS(GameSurfacePlane, GameSurface)

void CGameSurfacePlane::SetupFromTransform(const CTransform4f& xf, const CVector3f& size) {
  const CPlane plane(GetAxis(xf, 2), CVector3f::Dot(xf.GetColumn(3), xf.GetColumn(2)));
  mSurface = CPlaneSurface(plane, -xf.GetColumn(0), xf.GetColumn(1), xf.GetColumn(3), size.GetX(), size.GetY());
}

CVector3f CGameSurfacePlane::GetClosestPoint(const CVector3f& point) const { return mSurface.GetClosestPoint(point); }

CVector3f CGameSurfacePlane::GetClosestPointWithNormalizedOffset(const CVector3f& point,
                                                                 const CVector2f& offset) const {
  return mSurface.GetClosestPointWithNormalizedOffset(point, offset);
}

bool CGameSurfacePlane::IsFacing(const CVector3f& point) const { return mSurface.IsFacing(point); }

CVector3f CGameSurfacePlane::GetWorldSpacePoint(const CVector2f& at) const { return mSurface.GetWorldSpacePoint(at); }
