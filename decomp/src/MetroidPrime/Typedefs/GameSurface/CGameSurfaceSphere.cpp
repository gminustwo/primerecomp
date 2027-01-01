#include "MetroidPrime/Typedefs/GameSurface/CGameSurfaceSphere.hpp"

CGameSurfaceSphere::CGameSurfaceSphere(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameSurface(properties), mSurface(CSphere(CVector3f::skZeroVector, 0.5f)), mTransform(CTransform4f::skIdentity) {}

CGameSurfaceSphere::~CGameSurfaceSphere() {}

TYPEDEF_CLASS_SOURCE(GameSurfaceSphere, 0xb9a3ae53)
TYPEDEF_CLASS_BUILDS(GameSurfaceSphere, GameSurface)

void CGameSurfaceSphere::SetupFromTransform(const CTransform4f& xf, const CVector3f& size) {
  mSurface = CSphereSurface(CSphere(CVector3f::skZeroVector, size.GetX() * 0.5f));
  mTransform = xf;
}

CVector3f CGameSurfaceSphere::GetClosestPoint(const CVector3f& point) const {
  return mTransform * mSurface.GetClosestPoint(mTransform.TransposeRotate(point - mTransform.GetColumn(3)));
}

CVector3f CGameSurfaceSphere::GetClosestPointWithNormalizedOffset(const CVector3f& point,
                                                                  const CVector2f& offset) const {
  return mTransform * mSurface.GetClosestPointWithNormalizedOffset(
                          mTransform.TransposeRotate(point - mTransform.GetColumn(3)), offset);
}

bool CGameSurfaceSphere::IsFacing(const CVector3f& point) const {
  return mSurface.IsFacing(mTransform.TransposeRotate(point - mTransform.GetColumn(3)));
}

CVector3f CGameSurfaceSphere::GetWorldSpacePoint(const CVector2f& at) const {
  return mTransform * mSurface.GetWorldSpacePoint(at);
}
