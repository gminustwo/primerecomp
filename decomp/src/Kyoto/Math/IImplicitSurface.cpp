#include "Kyoto/Math/IImplicitSurface.hpp"

IImplicitSurface::IImplicitSurface() {}

IImplicitSurface::~IImplicitSurface() {}

CVector3f IImplicitSurface::GetWorldSpacePoint(const CVector2f& at) const { return CVector3f::skZeroVector; }
