#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Weapons/CBeamInfoMP1.hpp"
#include "types.h"

class CWeaponDescription;

// A beam that the script switches on and off; a plasma projectile does the work.
class CScriptBeamMP1 : public CActorMP1 {
public:
  CScriptBeamMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const TToken< CWeaponDescription >& weapon,
                 const CBeamInfoMP1& beamInfo, const CDamageInfoMP1& damage, const CObjectId& electricBeam);
  ~CScriptBeamMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  TLockedToken< CWeaponDescription > mWeaponDescription;
  CBeamInfoMP1 mBeamInfo;
  CDamageInfoMP1 mDamageInfo;
  TUniqueId mProjectileId;
  CObjectId mElectricBeam;

  friend struct SScriptBeamMP1Layout;
};
CHECK_SIZEOF(CScriptBeamMP1, 0x300);

struct SScriptBeamMP1Layout {
  CHECK_OFFSETOF(CScriptBeamMP1, mWeaponDescription, 0x1e8);
  CHECK_OFFSETOF(CScriptBeamMP1, mBeamInfo, 0x200);
  CHECK_OFFSETOF(CScriptBeamMP1, mDamageInfo, 0x28c);
  CHECK_OFFSETOF(CScriptBeamMP1, mProjectileId, 0x2bc);
  CHECK_OFFSETOF(CScriptBeamMP1, mElectricBeam, 0x2c0);
};
