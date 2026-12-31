#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CDamageInfoMP1;
class CEntityInfoMP1;
class CPoisonInfoMP1;
class CTransform4f;
class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CPoisonProjectileMP1 : public CEntityMP1 {
public:
  CPoisonProjectileMP1(const CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& weapon,
                       CGameArea& area, EWeaponType type, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                       const CDamageInfoMP1& damage, TUniqueId owner, const CPoisonInfoMP1& poison,
                       TUniqueId homingTarget, uint flags, const CVector3f& scale,
                       const rstl::optional_object< TLockedToken< CGenDescription > >& visorParticle,
                       CObjectId visorSfx, bool b);
  ~CPoisonProjectileMP1() override;

private:
  char x20_[0x5e0];
};
CHECK_SIZEOF(CPoisonProjectileMP1, 0x600);
