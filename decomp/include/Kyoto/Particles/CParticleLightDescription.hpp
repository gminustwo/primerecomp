#pragma once

#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

namespace NParticle {
// As the files have them; the names are guesses.
enum ELightType : uchar { kLT_Ambient, kLT_Directional, kLT_Point, kLT_Spot };
enum ELightFalloff : uchar { kLF_Constant, kLF_Linear, kLF_Quadratic, kLF_Smooth };
} // namespace NParticle

// The light an effect gives. The names of the members are guesses.
class CParticleLightDescription : public IElement {
public:
  CParticleLightDescription();
  ~CParticleLightDescription() override;

  void Clear() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;
  bool Compile(CBuildContext& ctx, IElement* parent) override;

  bool SetLightType(ELightType type);
  bool SetAttenuationType(ELightDistanceAttn type);
  void SetApplyInverseExposure(bool apply);
  void FixAttenuationType();

  static ELightType DetermineLightType(NParticle::ELightType type);
  static ELightDistanceAttn DetermineAttenuationType(NParticle::ELightFalloff falloff);

  ELightType mType;
  ELightDistanceAttn mAttenuation;
  CElementTypeColor mColor;
  CElementTypeReal mIntensity;
  CElementTypeReal mRadius;
  CElementTypeReal mFalloffStart;
  CElementTypeReal mInnerAngle; // in degrees, like the next
  CElementTypeReal mOuterAngle;
  CElementTypeReal mFraction; // 0 to 1
  bool mApplyInverseExposure;
};
CHECK_SIZEOF(CParticleLightDescription, 0x60);
