#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CFrustumPlanes;
class CPlane;
class CRippleMP1;
class CRippleManagerMP1;
class CScriptWaterMP1;
class CStateManager;
class CTransform4f;

// The surface of water or lava.
class CFluidPlaneMP1 {
public:
  // The names are the GameCube game's.
  enum EFluidType : int {
    kFT_NormalWater,
    kFT_PoisonWater,
    kFT_Lava,
    kFT_PhazonFluid,
    kFT_Four,
    kFT_ThickLava
  };

  CFluidPlaneMP1(EFluidType type, float alpha, float rippleIntensity);
  virtual ~CFluidPlaneMP1();
  virtual void CreateRipple(TUniqueId id, const CVector3f& center, float mass,
                            const CScriptWaterMP1& water, CStateManager& mgr);
  virtual void CreateRipple(TUniqueId id, const CVector3f& center, float mass,
                            const CVector3f& velocity, const CScriptWaterMP1& water,
                            CStateManager& mgr, const CPlane& plane);
  virtual void CreateRipple(const CRippleMP1& ripple, const CScriptWaterMP1& water,
                            CStateManager& mgr);
  virtual void Update();
  // Does nothing: the names are the GameCube game's.
  virtual void Render(const CStateManager& mgr, const CAABox& bounds, const CTransform4f& xf,
                      const CTransform4f& areaXf, float alpha, bool noNormals,
                      const CFrustumPlanes& planes,
                      const rstl::optional_object< CRippleManagerMP1 >& ripples, TUniqueId water,
                      const char* gridFlags, int gridDimX, int gridDimY,
                      const CVector3f& areaCenter) const;

  float NormalizeRippleScale(float scale);
  static float GetRippleScaleFromKineticEnergy(float mass, float speed);

  inline EFluidType GetFluidType() const { return mType; }
  inline float GetAlpha() const { return mAlpha; }

private:
  float mAlpha;
  EFluidType mType;
  float mRippleIntensity;
};
CHECK_SIZEOF(CFluidPlaneMP1, 0x18);
