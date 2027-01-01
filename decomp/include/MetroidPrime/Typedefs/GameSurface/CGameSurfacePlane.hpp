#pragma once

#include "Kyoto/Math/CPlaneSurface.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameSurfacePlane.hpp"
#include "MetroidPrime/Typedefs/GameSurface/IGameSurface.hpp"

class CGameSurfacePlane : public IGameSurface {
public:
  CGameSurfacePlane(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGameSurfacePlane() override;

  TYPEDEF_CLASS(GameSurfacePlane);

  void SetupFromTransform(const CTransform4f& xf, const CVector3f& size) override;
  CVector3f GetClosestPoint(const CVector3f& point) const override;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const override;
  bool IsFacing(const CVector3f& point) const override;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const override;

private:
  CPlaneSurface mSurface;
};
CHECK_SIZEOF(CGameSurfacePlane, 0x60);
