#pragma once

#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrMixStateData;
struct SLdrMusicDataTracks;

// The music of a room: up to 20 tracks that play together, and how loud each is in the different mixes.
class CMusicDataGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMusicDataGOC);

  CMusicDataGOC(SGOComponentInfo& info);
  ~CMusicDataGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  int CalcNumTracks() const;

  const SLdrMusicDataTracks& GetTrackList() const;

  const SLdrMixStateData* GetMixStateData(NMusicManager::EMixState state) const;

  const SLdrMixStateData* GetMixStateDataRequired(NMusicManager::EMixState state) const;

  inline int GetNumTracks() const { return mNumTracks; } // the game inlines it; the name is a guess

private:
  int mNumTracks;
};
CHECK_SIZEOF(CMusicDataGOC, 0x80);
