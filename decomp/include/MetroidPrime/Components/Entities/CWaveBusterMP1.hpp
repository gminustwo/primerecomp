#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "types.h"

class CDamageInfoMP1;
class CGameArea;
class CTransform4f;
class CWeaponDescription;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CWaveBusterMP1 : public CEntityMP1 {
public:
  CWaveBusterMP1(CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
                 CGameArea& area, EWeaponType type, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                 const CDamageInfoMP1& damage, TUniqueId owner, TUniqueId homingTarget, uint attribs);
  ~CWaveBusterMP1() override;

private:
  char x20_[0x560];
};
CHECK_SIZEOF(CWaveBusterMP1, 0x580);
