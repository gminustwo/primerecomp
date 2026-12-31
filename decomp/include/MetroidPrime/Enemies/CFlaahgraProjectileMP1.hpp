#pragma once
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"

class CGameArea;

// What Flaahgra spits; the big one makes it act when it hits the player.
class CFlaahgraProjectileMP1 : public CEnergyProjectileMP1 {
public:
  CFlaahgraProjectileMP1(const CStateManager& mgr, const CEntityInfoMP1& info, bool bigStrike,
                         const TToken< CWeaponDescription >& desc, CGameArea& area,
                         const CTransform4f& xf, const CDamageInfoMP1& damage, TUniqueId owner);

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

private:
  bool mBigStrike;
};
CHECK_SIZEOF(CFlaahgraProjectileMP1, 0x540);
