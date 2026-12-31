#include "MetroidPrime/CAudioListenerUpdateMP1.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"

CAudioListenerUpdateMP1::CAudioListenerUpdateMP1() : mTransform(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f) {}

CAudioListenerUpdateMP1::~CAudioListenerUpdateMP1() {}

const CTransform4f& CAudioListenerUpdateMP1::Update(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = *static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic());
  const CCameraManagerMP1& cameras = *logic.GetCameraManager();
  const CCameraManager& manager = *mgr.DisplayManager()->GetCameraManager();
  const bool inCinematic = cameras.IsInCinematicCamera();
  CTransform4f xf = mTransform;
  const CGameObjectComponent* const listener = mgr.ObjectManager().GetComponentById(manager.GetAudioListenerId());
  if (listener != nullptr && listener->EntityGOC() != nullptr) {
    xf = listener->EntityGOC()->GetTransform();
  } else {
    xf = cameras.GetCurrentCameraTransform(mgr);
    if (!cameras.IsInCinematicCamera()) {
      // Halfway between the camera and the player's depth, but at most 10 meters before the player.
      const CTransform4f& player = logic.GetPlayer()->GetTransform();
      const CVector3f forward = xf.GetColumn(2);
      const float lengthSquared = forward.MagSquared();
      const CVector3f toPlayer =
          lengthSquared != 0.f
              ? forward * (CVector3f::Dot(forward, player.GetTranslation() - xf.GetTranslation()) / lengthSquared)
              : CVector3f::skZeroVector;
      const float half = toPlayer.Magnitude() * 0.5f;
      const CVector3f target = xf.GetTranslation() + toPlayer;
      CVector3f position = xf.GetTranslation() + half * forward;
      if ((target - position).MagSquared() > 100.f) {
        position = target - forward * 10.f;
      }
      xf.SetTranslation(position);
    }
    if (!inCinematic) {
      xf.AddTranslation(xf.Rotate(CVector3f(0.f, 0.f, 0.f)));
    }
  }
  mTransform = xf;
  return mTransform;
}

const CTransform4f& CAudioListenerUpdateMP1::GetAudioListenerTransform() const { return mTransform; }
