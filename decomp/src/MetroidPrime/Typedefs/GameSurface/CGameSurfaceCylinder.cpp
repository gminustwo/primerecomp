#include "MetroidPrime/Typedefs/GameSurface/CGameSurfaceCylinder.hpp"

#include "Kyoto/Math/CTransform4f.hpp"

static inline CUnitVector3f GetAxis(const CTransform4f& xf, int column) {
  return CUnitVector3f(xf.Get(0, column), xf.Get(1, column), xf.Get(2, column));
}

CGameSurfaceCylinder::CGameSurfaceCylinder(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameSurface(properties)
, mSurface(CCylinder(CVector3f::skOneVector, static_cast< const CUnitVector3f& >(CVector3f::skUpVector), 0.5f), 1.f,
           static_cast< const CUnitVector3f& >(CVector3f::skForwardVector)) {}

CGameSurfaceCylinder::~CGameSurfaceCylinder() {}

TYPEDEF_CLASS_SOURCE(GameSurfaceCylinder, 0xa5b71844)
TYPEDEF_CLASS_BUILDS(GameSurfaceCylinder, GameSurface)

void CGameSurfaceCylinder::SetupFromTransform(const CTransform4f& xf, const CVector3f& size) {
  mSurface =
      CCylinderSurface(CCylinder(xf.GetColumn(3), GetAxis(xf, 1), size.GetX() * 0.5f), size.GetY(), GetAxis(xf, 2));
}

CVector3f CGameSurfaceCylinder::GetClosestPoint(const CVector3f& point) const {
  return mSurface.GetClosestPoint(point);
}

CVector3f CGameSurfaceCylinder::GetClosestPointWithNormalizedOffset(const CVector3f& point,
                                                                    const CVector2f& offset) const {
  return mSurface.GetClosestPointWithNormalizedOffset(point, offset);
}

bool CGameSurfaceCylinder::IsFacing(const CVector3f& point) const { return mSurface.IsFacing(point); }

CVector3f CGameSurfaceCylinder::GetWorldSpacePoint(const CVector2f& at) const {
  return mSurface.GetWorldSpacePoint(at);
}
