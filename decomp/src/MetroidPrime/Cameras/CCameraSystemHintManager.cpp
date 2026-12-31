#include "MetroidPrime/Cameras/CCameraSystemHintManager.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/CCameraSystemHintGOC.hpp"

CCameraSystemHintManager::CCameraSystemHintManager(const rstl::string& name) : CGameHintManager(name) {}

CCameraSystemHintManager::~CCameraSystemHintManager() {}

bool CCameraSystemHintManager::UseHint(const CGameHint* hint, CStateManager& mgr) {
  CCameraSystemHintGOC* const component =
      CCameraSystemHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(hint->GetHintId()));
  if (component == nullptr || !CGameHintManager::UseHint(hint, mgr)) {
    return false;
  }
  const TUniqueId id = component->CreateCameraSystemFromHint(mgr);
  if (id == kInvalidUniqueId) {
    return false;
  }
  mgr.DisplayManager()->CameraManager()->StartGameCameraSystem(id, mgr);
  return true;
}

void CCameraSystemHintManager::OnNoHintsLeft(CStateManager& mgr, IGameHintGOC*) {
  CCameraManager* const cameras = mgr.DisplayManager()->CameraManager();
  cameras->StartGameCameraSystem(cameras->GetDefaultCameraSystemId(), mgr);
}

bool CCameraSystemHintManager::CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) {
  const bool different = mCurrentHintId != hint->GetHintId();
  if (different) {
    CCameraSystemHintManager::UseHint(hint, mgr);
  }
  return different;
}

void CCameraSystemHintManager::OnHintAdded(IGameHintGOC*, CStateManager&) {}

void CCameraSystemHintManager::OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr) {
  if (CCameraSystemHintGOC* const component = CCameraSystemHintGOC::CastToPtr(hint)) {
    component->DeleteGameCameraSystem(mgr);
  }
}

void CCameraSystemHintManager::OnHintInvalidated(CStateManager& mgr, TUniqueId id) {
  if (id != mCurrentHintId) {
    return;
  }
  CCameraManager* const cameras = mgr.DisplayManager()->CameraManager();
  if (cameras->GetGameCameraSystemCreatorId(mgr) == id) {
    mgr.ObjectManager().DeleteComponentRequest(cameras->GetGameCameraSystemId());
  }
  mgr.DisplayManager()->CameraManager()->NotifyCurrentSystemHintInvalidated();
}

void CCameraSystemHintManager::OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr) {
  if (CCameraSystemHintGOC* const component = CCameraSystemHintGOC::CastToPtr(hint)) {
    component->DeleteGameCameraSystem(mgr);
  }
}

const CCameraSystemHintGOC* CCameraSystemHintManager::GetCurrentCameraSystemHint(const CStateManager& mgr) const {
  return CCameraSystemHintGOC::CastToConstPtr(GetCurrentHint(mgr));
}

void CCameraSystemHintManager::GetActiveCameraSystemHints(rstl::vector< TUniqueId >& ids) const {
  ids.clear();
  ids.reserve(ulong(mActiveHints.size()));
  for (rstl::vector< THint >::const_iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
    ids.push_back(it->second.GetHintId());
  }
}
