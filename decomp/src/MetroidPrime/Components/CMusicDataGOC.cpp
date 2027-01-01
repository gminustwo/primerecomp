#include "MetroidPrime/Components/CMusicDataGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMusicData.hpp"

// The name is a guess.
static const NMusicManager::EMixState kMS_Default = NMusicManager::EMixState(5);

COMPONENT_CASTS_SOURCE(CMusicDataGOC, 0x25899782)

CMusicDataGOC::~CMusicDataGOC() {}

COMPONENT_TYPE_SOURCE(CMusicDataGOC, 0x25899782)

COMPONENT_INTERFACE_SOURCE(CMusicDataGOC, 0x25899782)

void CMusicDataGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CMusicDataGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CMusicDataGOC::CMusicDataGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mNumTracks(CalcNumTracks()) {}

void CMusicDataGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (CMusicManager* const music = mgr.MusicManager()) {
    music->UnregisterMusicData(mgr, GetUniqueId());
  }
}

int CMusicDataGOC::CalcNumTracks() const {
  const CObjectId* const tracks = &GetTrackList().x0_; // all 20 follow each other
  int count = 0;
  while (count < 20 && tracks[count] != gkInvalidAssetId) {
    ++count;
  }
  return count;
}

void CMusicDataGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mgr.MusicManager()->RegisterMusicData(mgr, GetUniqueId(), EntityGOC()->GetAreaAssetId(),
                                        Properties< SLdrMusicData >());
}

void CMusicDataGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (GetMixStateData(kMS_Default) != nullptr) {
    mgr.MusicManager()->PlayDefaultMusic(mgr);
  }
}

const SLdrMusicDataTracks& CMusicDataGOC::GetTrackList() const {
  return Properties< SLdrMusicData >().mMusicDataTracks;
}

const SLdrMixStateData* CMusicDataGOC::GetMixStateData(NMusicManager::EMixState state) const {
  for (const SLdrMixStateData& data : Properties< SLdrMusicData >().x150_) {
    if (NMusicManager::EMixState(data.mMixStateType) == state) {
      return &data;
    }
  }
  return nullptr;
}

const SLdrMixStateData* CMusicDataGOC::GetMixStateDataRequired(NMusicManager::EMixState state) const {
  return GetMixStateData(state);
}

COMPONENT_CONSTRUCT(CMusicDataGOC)
COMPONENT_SIZE(CMusicDataGOC)
