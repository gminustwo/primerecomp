#include "MetroidPrime/Cameras/CDefaultAudioListenerUpdate.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"

// How far the ears may be from the target; the name is a guess.
static const float kMaxTargetDistance = 10.f;

static inline CVector3f ProjectOnto(const CVector3f& v, const CVector3f& axis) {
  const float magSquared = axis.MagSquared();
  return magSquared == 0.f ? CVector3f::skZeroVector : axis * (CVector3f::Dot(axis, v) / magSquared);
}

static inline const CEntityGOC* EntityOf(const CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

CDefaultAudioListenerUpdate::CDefaultAudioListenerUpdate() : mTransform(CTransform4f::skIdentity) {}

CDefaultAudioListenerUpdate::~CDefaultAudioListenerUpdate() {}

const CTransform4f& CDefaultAudioListenerUpdate::Update(CStateManager& mgr) {
  const CCameraManager& cameras = *mgr.DisplayManager()->CameraManager();
  const bool atCinematic = cameras.IsInCinematicCamera() && cameras.GetCinematicCamera()->IsAudioListener();
  CTransform4f xf = mTransform;
  const CEntityGOC* const listener = EntityOf(mgr, cameras.GetAudioListenerId());
  if (listener != nullptr) {
    xf = listener->Placement().mTransform;
  } else {
    const CGameCamera& camera =
        atCinematic ? static_cast< const CGameCamera& >(*cameras.GetCinematicCamera())
                    : *cameras.GetCurrentNonCinematicCamera(mgr);
    const CEntityGOC* const entity = EntityOf(mgr, camera.GetAudioListenerId());
    if (entity == nullptr) {
      xf = camera.GetPlacement().mTransform;
      if (atCinematic) {
        if (cameras.GetCinematicCamera()->HasListenerOffset()) {
          xf.SetTranslation(xf.GetTranslation() + xf.Rotate(CVector3f(0.f, 0.f, 0.f)));
        }
      } else {
        // Halfway to what the camera follows, but never far from it.
        const ICameraTargetGOC* const target = cameras.GetCurrentCamera(mgr)->GetFirstPrimaryCameraTarget(mgr);
        if (target != nullptr) {
          const CVector3f forward = xf.GetColumn(2);
          const CVector3f position = xf.GetTranslation();
          const CVector3f toTarget =
              ProjectOnto(target->GetTransform(mgr).GetTranslation() - position, forward);
          const CVector3f end = position + toTarget;
          CVector3f result = position + toTarget.Magnitude() * 0.5f * forward;
          if ((end - result).MagSquared() > kMaxTargetDistance * kMaxTargetDistance) {
            result = end - forward * kMaxTargetDistance;
          }
          xf.SetTranslation(result);
        }
        xf.SetTranslation(xf.GetTranslation() + xf.Rotate(CVector3f(0.f, 0.f, 0.f)));
      }
    } else if (camera.GetAudioListenerMode() == CGameCamera::kALM_Position) {
      xf = camera.GetPlacement().mTransform;
      const CGameCamera& from = cameras.IsInInterpolationCamera() ? cameras.GetGameCamera(mgr) : camera;
      const CTransform4f toHere = camera.GetPlacement().mTransform * from.GetAreaTransform().GetQuickInverse();
      xf.SetTranslation(toHere * entity->GetAreaTransform().GetTranslation());
    } else if (camera.GetAudioListenerMode() == CGameCamera::kALM_Transform) {
      xf = entity->Placement().mTransform;
    }
  }
  mTransform = xf;
  return mTransform;
}

const CTransform4f& CDefaultAudioListenerUpdate::GetAudioListenerTransform() const { return mTransform; }
