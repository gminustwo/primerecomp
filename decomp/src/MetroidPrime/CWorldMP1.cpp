#include "MetroidPrime/CWorldMP1.hpp"

#include "GuiSys/CGuiMap.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptObjects/CScriptRoomAcousticsMP1.hpp"

IWorldMP1::~IWorldMP1() {}

CWorldMP1::CWorldMP1(IObjectStore& store, CObjectId world)
: mPhase(kP_Loading), mWorldAssetId(world), x30_(CObjectId::Invalid()), mStore(&store), mQuitReason(NGameInstanceState::kQR_None) {}

CWorldMP1::~CWorldMP1() {
  StopPersistentSounds();
  if (mQuitReason == NGameInstanceState::kQR_FadeOut) {
    NMP1AudioUtils::CStreamAudioManager::StopForegroundAudio();
  } else if (mQuitReason != NGameInstanceState::kQR_FadeOutPicture) {
    NMP1AudioUtils::CStreamAudioManager::StopAudio();
  }
  CScriptRoomAcousticsMP1::DisableAuxCallbacks();
}

void CWorldMP1::StopPersistentSounds() {
  for (SPersistentSound& sound : mPersistentSounds) {
    sound.mHandle.ForceStop();
    sound.mHandle.SetNull();
  }
  mPersistentSounds.clear();
}

void CWorldMP1::SetQuitReason(const CStateManager& mgr) {
  mQuitReason = mgr.GetGameState().GameInstanceState()->GetQuitReason();
}

void CWorldMP1::TravelToArea(const TAreaId& area, CStateManager& mgr, EAreaTravelType) {
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = GameLogicMP1(mgr).AreaGameLogic(area);
  if (logic.get() != nullptr) {
    mgr.AreaManager()->SetCurrentArea(mgr, area);
    logic->SetOcclusionState(mgr, NGameAreaMP1::kOS_Visible);
  }
}

const CMapWorldMP1* CWorldMP1::GetMapWorld() const { return mMapWorld.get(); }

const CObjectId& CWorldMP1::IGetWorldAssetId() const { return mWorldAssetId; }

const rstl::string& CWorldMP1::IGetStringTableEntry() const { return GetMapWorld()->GetName(); }

const CMapWorldMP1* CWorldMP1::IGetMapWorld() const { return mMapWorld.get(); }

CMapWorldMP1* CWorldMP1::IMapWorld() { return mMapWorld.get(); }

bool CWorldMP1::ICheckWorldComplete(const CStateManager& mgr) {
  return CheckWorldComplete(mgr, CObjectId::Invalid(), CObjectId::Invalid());
}

// Loads the map, a step at a time.
bool CWorldMP1::CheckWorldComplete(const CStateManager& mgr, const CObjectId& area, const CObjectId& x) {
  if (x30_ == CObjectId::Invalid()) {
    x30_ = x == CObjectId::Invalid() ? area : x;
  }
  switch (mPhase) {
  case kP_Loading: {
    const CAreaInfo* const info = mgr.GetGameState().GetUniverseInfo()->GetAreaInfo(mWorldAssetId);
    if (info != nullptr) {
      const CObjectId map(info->GetX30());
      if (map != CObjectId::Invalid()) {
        mGuiMap.reset(NEW TCachedToken< CGuiMap >(mStore->GetObj(CObjectTag('CMAP', map, mWorldAssetId, nullptr))));
        mGuiMap->Lock();
      }
    }
    mPhase = kP_LoadingMap;
  }
  case kP_LoadingMap:
    if (!mGuiMap->TryToCache()) {
      return false;
    }
    mMapWorld.reset(NEW CMapWorldMP1(mGuiMap->GetLast()));
    mPhase = kP_Unknown2;
  case kP_Unknown2:
    mPhase = kP_Unknown3;
  case kP_Unknown3:
    mPhase = kP_Done;
  case kP_Done:
    return true;
  }
  return false;
}

CGuiMap* CWorldMP1::IGetGuiMapPtr() { return mGuiMap->GetLast(); }

void CWorldMP1::PreRender(CStateManager& mgr) {
  for (const rstl::ncrc_ptr< CGameArea >& area : mgr.AreaManager()->GetLoadedAreas()) {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
    logic->PreRender();
  }
}

bool CWorldMP1::IsPersistentSound(CObjectId sound) const {
  for (const SPersistentSound& persistent : mPersistentSounds) {
    if (persistent.mSound == sound) {
      return true;
    }
  }
  return false;
}

void CWorldMP1::AddPersistentSound(CObjectId sound, CAudioHandle handle) {
  if (mPersistentSounds.size() < mPersistentSounds.capacity()) {
    mPersistentSounds.push_back(SPersistentSound(sound, handle));
  }
}

void CWorldMP1::StopPersistentSound(CObjectId sound) {
  for (rstl::reserved_vector< SPersistentSound, 10 >::iterator it = mPersistentSounds.begin();
       it != mPersistentSounds.end(); ++it) {
    if (it->mSound == sound) {
      it->mHandle.Stop();
      it->mHandle.SetNull();
      mPersistentSounds.erase(it, it + 1);
      return;
    }
  }
}

bool CWorldMP1::IHasMapWorld() const { return mMapWorld.get() != nullptr; }
