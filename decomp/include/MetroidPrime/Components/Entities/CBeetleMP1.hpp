#pragma once

#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CDamageVulnerabilityMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;
class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CBeetleMP1 : public CEntityMP1 {
public:
  enum EEntranceType { kET_Unknown0 }; // its values are not known yet

  CBeetleMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
             const CPatternedInfoMP1& patterned, CPatternedMP1::EFlavorType flavor, EEntranceType entranceType,
             float initialAttackDelay, float retreatTime, const CDamageInfoMP1& touchDamage,
             const CDamageVulnerabilityMP1& platingVulnerability, const CVector3f& tailAimReference, float f,
             const CDamageVulnerabilityMP1& tailVulnerability, bool b, const CActorParametersMP1& actor,
             const rstl::optional_object< CStaticResMPT >& tailModel);
  ~CBeetleMP1() override;

private:
  char x20_[0xb60];
};
CHECK_SIZEOF(CBeetleMP1, 0xb80);
