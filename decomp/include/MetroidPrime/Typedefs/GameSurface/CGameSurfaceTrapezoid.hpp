#pragma once

#include "Kyoto/Math/CTrapezoidSurface.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameSurfaceTrapezoid.hpp"
#include "MetroidPrime/Typedefs/GameSurface/IGameSurface.hpp"

class CGameSurfaceTrapezoid : public IGameSurface {
public:
  CGameSurfaceTrapezoid(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGameSurfaceTrapezoid() override;

  TYPEDEF_CLASS(GameSurfaceTrapezoid);

  void SetupFromTransform(const CTransform4f& xf, const CVector3f& size) override;
  CVector3f GetClosestPoint(const CVector3f& point) const override;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const override;
  bool IsFacing(const CVector3f& point) const override;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const override;

private:
  const SLdrGameSurfaceTrapezoid& GetData() const {
    return static_cast< const SLdrGameSurfaceTrapezoid& >(*mProperties);
  }

  CTrapezoidSurface mSurface;
};
CHECK_SIZEOF(CGameSurfaceTrapezoid, 0x60);
