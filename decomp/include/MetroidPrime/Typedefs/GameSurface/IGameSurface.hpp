#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameSurface.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CTransform4f;

// A surface placed in a room, such as one a camera moves on.
class IGameSurface : public ITypedefInterface {
public:
  IGameSurface(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IGameSurface() override;

  TYPEDEF_INTERFACE(GameSurface);

  virtual void SetupFromTransform(const CTransform4f& xf, const CVector3f& size) = 0;
  virtual CVector3f GetClosestPoint(const CVector3f& point) const = 0;
  virtual CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const = 0;
  virtual bool IsFacing(const CVector3f& point) const = 0;
  virtual CVector3f GetWorldSpacePoint(const CVector2f& at) const = 0;
};
CHECK_SIZEOF(IGameSurface, 0x18);
