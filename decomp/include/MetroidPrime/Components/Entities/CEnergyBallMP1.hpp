#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;
struct SPlayerFrozenStateDataShip1;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CEnergyBallMP1 : public CEntityMP1 {
public:
  enum EBallType : int;

  CEnergyBallMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                 const CActorParametersMP1& actor, const CPatternedInfoMP1& patterned, EBallType type, float x3c4,
                 const CDamageInfoMP1& damage, float x3c8, const SPlayerFrozenStateDataShip1& frozen, CObjectId x340,
                 CObjectId x350, float x3cc, float x3d0, CObjectId x360, const CDamageInfoMP1& secondDamage,
                 float x3d4);
  ~CEnergyBallMP1() override;

private:
  char x20_[0x8e0];
};
CHECK_SIZEOF(CEnergyBallMP1, 0x900);
