#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CDamageInfoMP1;
class CEntityInfoMP1;
class CObjectId;
class CTransform4f;
class CWeaponAssetInfoMP1;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CNewFlameThrowerMP1 : public CEntityMP1 {
public:
  CNewFlameThrowerMP1(const CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& weapon,
                      CGameArea& area, const CObjectId& areaId, const rstl::string& name, EWeaponType type,
                      const CWeaponAssetInfoMP1& assetInfo, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                      const CDamageInfoMP1& damage, TUniqueId owner, uint flags);
  ~CNewFlameThrowerMP1() override;

private:
  char x20_[0x5e0];
};
CHECK_SIZEOF(CNewFlameThrowerMP1, 0x600);
