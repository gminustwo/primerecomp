#include "MetroidPrime/Enemies/CFlaahgraProjectileMP1.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CWeaponDescription.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "rstl/optional_object.hpp"

CFlaahgraProjectileMP1::CFlaahgraProjectileMP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                                               bool bigStrike,
                                               const TToken< CWeaponDescription >& desc,
                                               CGameArea& area, const CTransform4f& xf,
                                               const CDamageInfoMP1& damage, TUniqueId owner)
: CEnergyProjectileMP1(mgr, info, desc, area, kWT_AI, xf, kMT_Character, damage, owner,
                       kInvalidUniqueId, kPA_BigProjectile, false, CVector3f(1.f, 1.f, 1.f),
                       rstl::optional_object< TLockedToken< CGenDescription > >(),
                       rstl::optional_object< TLockedToken< CParticleElectric2Description > >(),
                       CObjectId::Invalid(), false, 1.f)
, mBigStrike(bigStrike) {
  if (mBigStrike) {
    SetDamageDuration(2.f);
  }
}

void CFlaahgraProjectileMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                             CStateManager& mgr) {
  CEnergyProjectileMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_Deleted && mBigStrike) {
    if (GameLogicMP1(mgr).GetPlayer()->GetUniqueId() == GetLastObjectId()) {
      if (CEntityMP1* owner = GameLogicMP1(mgr).ObjectById(GetOwnerId())) {
        GameLogicMP1(mgr).DeliverScriptMsg(owner, GetUniqueId(), kSM_Action);
      }
    }
  }
}
