#pragma once

#include "Kyoto/Math/CCylinderSurface.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameSurfaceCylinder.hpp"
#include "MetroidPrime/Typedefs/GameSurface/IGameSurface.hpp"

class CGameSurfaceCylinder : public IGameSurface {
public:
  CGameSurfaceCylinder(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGameSurfaceCylinder() override;

  TYPEDEF_CLASS(GameSurfaceCylinder);

  void SetupFromTransform(const CTransform4f& xf, const CVector3f& size) override;
  CVector3f GetClosestPoint(const CVector3f& point) const override;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const override;
  bool IsFacing(const CVector3f& point) const override;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const override;

private:
  CCylinderSurface mSurface;
};
CHECK_SIZEOF(CGameSurfaceCylinder, 0x50);
