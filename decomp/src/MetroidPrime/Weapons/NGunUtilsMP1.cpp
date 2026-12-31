#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"

namespace NGunUtilsMP1 {

static inline CAudioHandle SetUpSfx(CAudioHandle handle, bool underwater) {
  if (!(handle == CAudioHandle())) {
    handle.SetSurroundPan(1.f);
    handle.SetSpatialUserFactor(NMP1AudioUtils::kUserFactor_UnderWater.GetId(), underwater ? 1.f : 0.f);
  }
  return handle;
}

CObjectId get_asset_id_from_name(const char* name) {
  const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName(name);
  return tag != nullptr ? tag->GetId() : CObjectId::Invalid();
}

float get_rate_of_fire(int fps) { return fps > 0 ? 1.f / float(fps) : 1.f; }

CAudioHandle PlaySfx(const CObjectId& sfx, const CObjectId& area, TUniqueId id, bool underwater, bool looped,
                     short pan) {
  return SetUpSfx(NMP1AudioUtils::CSfxManager::SfxStart(sfx, area, id, 0x7f, pan, true, 0xff, looped, 0), underwater);
}

CAudioHandle PlaySfx(const CObjectId& sfx, const IMP1EntityBaseGOC& source, bool underwater, bool looped, short pan) {
  return SetUpSfx(NMP1AudioUtils::CSfxManager::SfxStart(sfx, source, 0x7f, pan, true, 0xff, looped, 0), underwater);
}

CAudioHandle PlaySfx(const CObjectId& sfx, bool underwater, bool looped, short pan) {
  return SetUpSfx(NMP1AudioUtils::CSfxManager::SfxStart(sfx, 0x7f, pan, true, 0xff, looped, 0), underwater);
}

CDamageInfoMP1 ModifyDamageInfo(const CDamageInfoMP1& info, CStateManager&) {
  CDamageInfoMP1 modified(info);
  const float factor = gpGameState->GetWeaponMultiplier();
  modified.SetDamage(factor * modified.GetDamage());
  modified.SetRadiusDamage(factor * modified.GetRadiusDamage());
  modified.SetKnockBackPower(factor * modified.GetKnockBackPower());
  return modified;
}

int GetRenderSuit(CStateManager& mgr) {
  const CPlayerStateMP1& state = *GameLogicMP1(mgr).GetPlayerState();
  int suit = state.GetRenderSuit();
  if (uint(suit) > 5) {
    suit = 0;
  }
  return suit == 4 ? state.GetCurrentSuitRaw() + 4 : suit;
}

} // namespace NGunUtilsMP1
