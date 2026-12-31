#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CDamageVulnerabilityMP1;
class CFlameInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CMagdoliteMP1 : public CEntityMP1 {
public:
  CMagdoliteMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                const CPatternedInfoMP1& patterned, const CActorParametersMP1& actor, float headTrackAngle,
                float losAngle, const CDamageInfoMP1& flameThrowerDamage, const CDamageInfoMP1& headContactDamage,
                const CDamageVulnerabilityMP1& headVulnerability, const CDamageVulnerabilityMP1& bodyVulnerability,
                CObjectId headlessModel, CObjectId headlessSkin, float minHp, float initialDelay, float minDelay,
                float maxDelay, const CFlameInfoMP1& flameInfo, float f1, float f2, float f3, bool b);
  ~CMagdoliteMP1() override;

private:
  char x20_[0xaa0];
};
CHECK_SIZEOF(CMagdoliteMP1, 0xac0);
