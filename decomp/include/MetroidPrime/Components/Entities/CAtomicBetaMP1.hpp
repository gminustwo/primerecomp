#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CDamageVulnerabilityMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CAtomicBetaMP1 : public CEntityMP1 {
public:
  CAtomicBetaMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                 const CActorParametersMP1& actor, const CPatternedInfoMP1& patterned,
                 CObjectId electricId, CObjectId weaponId, const CDamageInfoMP1& projectileDamage,
                 CObjectId particleId, float beamFadeSpeed, float beamRadius,
                 float beamDamageInterval, float moveSpeed,
                 const CDamageVulnerabilityMP1& vulnerability, float minSpeed, float maxSpeed,
                 float speedStep, CObjectId x330, CObjectId x340, CObjectId x350);
  ~CAtomicBetaMP1() override;

private:
  char x20_[0x960];
};
CHECK_SIZEOF(CAtomicBetaMP1, 0x980);
