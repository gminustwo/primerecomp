#pragma once

#include "Kyoto/Math/CSphereSurface.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameSurfaceSphere.hpp"
#include "MetroidPrime/Typedefs/GameSurface/IGameSurface.hpp"

class CGameSurfaceSphere : public IGameSurface {
public:
  CGameSurfaceSphere(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CGameSurfaceSphere() override;

  TYPEDEF_CLASS(GameSurfaceSphere);

  void SetupFromTransform(const CTransform4f& xf, const CVector3f& size) override;
  CVector3f GetClosestPoint(const CVector3f& point) const override;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const override;
  bool IsFacing(const CVector3f& point) const override;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const override;

private:
  CSphereSurface mSurface; // around the origin: a sphere can't hold the rotation that offsets count from
  CTransform4f mTransform;
};
CHECK_SIZEOF(CGameSurfaceSphere, 0x60);
