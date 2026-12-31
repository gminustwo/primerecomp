#include "MetroidPrime/ScriptObjects/CScriptSpawnPointMP1.hpp"

#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDockMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptSpawnPointMP1::CScriptSpawnPointMP1(const CEntityInfoMP1& info,
                                           rstl::reserved_vector< int, 41 > itemCounts, bool firstSpawn,
                                           bool morphed, bool useCurrentArea)
: CEntityMP1(info)
, mSpawnItems(itemCounts)
, mFirstSpawn(firstSpawn)
, mMorphed(morphed)
, mUseCurrentArea(useCurrentArea) {}

CScriptSpawnPointMP1::~CScriptSpawnPointMP1() {}

void* CScriptSpawnPointMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptSpawnPointMP1) {
    return const_cast< CScriptSpawnPointMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

const CTransform4f& CScriptSpawnPointMP1::GetTransform() const {
  return GetOwnerGOC()->EntityGOC()->GetTransform();
}

int CScriptSpawnPointMP1::GetPowerup(const CPlayerStateMP1::EItemType& item) const {
  if (item >= 41 || item < 0) {
    return mSpawnItems[0];
  }
  return mSpawnItems[item];
}

void CScriptSpawnPointMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);

  switch (msg) {
  case kSM_Reset: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (int i = 0; i < 41; ++i) {
      const CPlayerStateMP1::EItemType item = static_cast< CPlayerStateMP1::EItemType >(i);
      logic.PlayerState()->SetPowerUp(item, GetPowerup(item));
      logic.PlayerState()->SetPickup(item, GetPowerup(item));
    }
  }
  case kSM_SetToZero:
    if (GetActive()) {
      CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      CPlayerMP1* player = logic.GetPlayer();
      const TAreaId area = mUseCurrentArea ? logic.GetCurrentAreaId() : GetAreaId();
      const TAreaId current = logic.GetCurrentAreaId();
      if (area != current) {
        rstl::ncrc_ptr< CGameArea > gameArea = mgr.AreaManager()->Area(area);
        rstl::ncrc_ptr< CAreaGameLogicMP1 > areaLogic = gameArea->GameLogicMP1();
        const NGameAreaMP1::EOcclusionState occlusion = areaLogic->GetOcclusionState();
        if (occlusion == NGameAreaMP1::kOS_Occluded) {
          CScriptDockMP1::SetAreaOcclusionState(mgr, NGameAreaMP1::kOS_Visible, *gameArea);
        }
        logic.SetCurrentAreaId(gameArea->GetAssetId(), area);
        logic.SetEntityAreaId(*player, area);
        player->Teleport(GetTransform(), mgr, true);
        player->SetSpawnedMorphBallState(mMorphed ? CPlayerMP1::kMS_Morphed : CPlayerMP1::kMS_Unmorphed, mgr);
        if (occlusion == NGameAreaMP1::kOS_Occluded) {
          CScriptDockMP1::SetAreaOcclusionState(mgr, NGameAreaMP1::kOS_Occluded,
                                                *mgr.AreaManager()->Area(current));
        }
      } else {
        player->Teleport(GetTransform(), mgr, true);
        player->SetSpawnedMorphBallState(mMorphed ? CPlayerMP1::kMS_Morphed : CPlayerMP1::kMS_Unmorphed, mgr);
      }
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
    }
  default:
    break;
  }
}
