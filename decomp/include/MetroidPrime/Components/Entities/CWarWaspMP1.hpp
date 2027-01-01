#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CWarWaspMP1 : public CEntityMP1 {
public:
  CWarWaspMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
              const CPatternedInfoMP1& patterned, CPatternedMP1::EFlavorType flavor,
              CPatternedMP1::EColliderType collider, const CDamageInfoMP1& damage, const CActorParametersMP1& actor,
              CObjectId weapon, const CDamageInfoMP1& projectileDamage, CObjectId visorParticle, CObjectId visorSound);
  ~CWarWaspMP1() override;

private:
  char x20_[0xa20];
};
CHECK_SIZEOF(CWarWaspMP1, 0xa40);
