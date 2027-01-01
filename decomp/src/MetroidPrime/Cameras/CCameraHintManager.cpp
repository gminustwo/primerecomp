#include "MetroidPrime/Cameras/CCameraHintManager.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/CCameraHintGOC.hpp"

CCameraHintManager::CCameraHintManager(const rstl::string& name) : CGameHintManager(name) {}

CCameraHintManager::~CCameraHintManager() {}

bool CCameraHintManager::UseHint(const CGameHint* hint, CStateManager& mgr) {
  CCameraHintGOC* const component =
      CCameraHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(hint->GetHintId()));
  if (component == nullptr || !CGameHintManager::UseHint(hint, mgr)) {
    return false;
  }
  const TUniqueId id = component->CreateCameraFromHint(mgr);
  if (id == kInvalidUniqueId) {
    return false;
  }
  mgr.DisplayManager()->CameraManager()->StartGameCamera(id, mgr);
  return true;
}

void CCameraHintManager::OnNoHintsLeft(CStateManager& mgr, IGameHintGOC*) {
  CCameraManager* const cameras = mgr.DisplayManager()->CameraManager();
  cameras->StartGameCamera(cameras->GetDefaultCameraId(), mgr);
}

bool CCameraHintManager::CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) {
  const bool different = mCurrentHintId != hint->GetHintId();
  if (different) {
    CCameraHintManager::UseHint(hint, mgr);
  }
  return different;
}

bool CCameraHintManager::GetOverridingCameraHintActive(const CStateManager& mgr) const {
  return IsHintActive(mgr) && GetCurrentHint(mgr) != nullptr;
}

void CCameraHintManager::OnHintAdded(IGameHintGOC*, CStateManager&) {}

void CCameraHintManager::OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr) {
  if (CCameraHintGOC* const component = CCameraHintGOC::CastToPtr(hint)) {
    component->DeleteGameCamera(mgr);
  }
}

void CCameraHintManager::OnHintInvalidated(CStateManager& mgr, TUniqueId id) {
  if (id != mCurrentHintId) {
    return;
  }
  CCameraManager* const cameras = mgr.DisplayManager()->CameraManager();
  if (cameras->GetGameCameraCreatorId(mgr) == id) {
    mgr.ObjectManager().DeleteComponentRequest(cameras->GetGameCameraId());
  }
  mgr.DisplayManager()->CameraManager()->NotifyCurrentHintInvalidated();
}

void CCameraHintManager::OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr) {
  if (CCameraHintGOC* const component = CCameraHintGOC::CastToPtr(hint)) {
    component->DeleteGameCamera(mgr);
  }
}

const CCameraHintGOC* CCameraHintManager::GetCurrentCameraHint(const CStateManager& mgr) const {
  return CCameraHintGOC::CastToConstPtr(GetCurrentHint(mgr));
}

void CCameraHintManager::GetActiveCameraHints(rstl::vector< TUniqueId >& ids) const {
  ids.clear();
  ids.reserve(ulong(mActiveHints.size()));
  for (rstl::vector< THint >::const_iterator it = mActiveHints.begin(); it != mActiveHints.end(); ++it) {
    ids.push_back(it->second.GetHintId());
  }
}
