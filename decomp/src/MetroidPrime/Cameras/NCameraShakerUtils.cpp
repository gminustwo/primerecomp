#include "MetroidPrime/Cameras/NCameraShakerUtils.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCameraShakerData.hpp"
#include "MetroidPrime/Cameras/IHUDCameraShakerManager.hpp"

namespace NCameraShakerUtils {
CCameraShakerTracker::CCameraShakerTracker() : mShakerId(-1), mTarget(kT_Camera), mAccumulator(0) {}

CCameraShakerTracker::~CCameraShakerTracker() {}

inline void CCameraShakerTracker::Remove(CStateManager& mgr) {
  if (mShakerId != -1) {
    CCameraManager& cameras = *mgr.DisplayManager()->CameraManager();
    if (mTarget == kT_Camera) {
      cameras.RemoveCameraShaker(mShakerId);
    } else {
      cameras.HUDCameraShakerUser().RemoveHUDCameraShaker(mShakerId);
    }
  }
}

void CCameraShakerTracker::StartCameraShake(CStateManager& mgr, const CEntityGOC& entity, CCameraShakerData& data,
                                            const NScriptMsg::SOriginator& originator) {
  if (entity.IsReallyActive()) {
    data.SetPosition(entity.Placement().mTranslation);
    if (data.Is(CCameraShakerData::kF_AtOriginator)) {
      if (originator.mTransform.valid()) {
        data.SetPosition(originator.mTransform->GetTranslation());
      } else if (const CGameObjectComponent* const source =
                     mgr.GetObjectManager().GetComponentById(originator.mId)) {
        if (const CEntityGOC* const sourceEntity = source->EntityGOC()) {
          data.SetPosition(sourceEntity->Placement().mTranslation);
        }
      }
    }
    Remove(mgr);
    CCameraManager& cameras = *mgr.DisplayManager()->CameraManager();
    mShakerId = mTarget == kT_Camera ? cameras.AddCameraShaker(mgr, data, mAccumulator)
                                     : cameras.HUDCameraShakerUser().AddHUDCameraShaker(mgr, data);
  }
}

void CCameraShakerTracker::StopCameraShake(CStateManager& mgr, const CEntityGOC& entity) {
  if (entity.IsReallyActive()) {
    Remove(mgr);
    mShakerId = -1;
  }
}

NScriptMsg::SOriginator GetOriginatorFromAnimEventSource(CStateManager& mgr, TUniqueId id) {
  NScriptMsg::SOriginator originator(id);
  if (const CGameObjectComponent* const source = mgr.GetObjectManager().GetComponentById(id)) {
    if (const CEntityGOC* const entity = source->EntityGOC()) {
      originator.mTransform = entity->Placement().mTransform;
    }
  }
  return originator;
}
} // namespace NCameraShakerUtils
