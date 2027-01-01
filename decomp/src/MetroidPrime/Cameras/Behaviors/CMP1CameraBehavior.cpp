#include "MetroidPrime/Cameras/Behaviors/CMP1CameraBehavior.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Cameras/SCameraState.hpp"

CMP1CameraBehavior::CMP1CameraBehavior(const SLdrMP1CameraBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_MP1), mData(data) {}

CMP1CameraBehavior::~CMP1CameraBehavior() {}

void CMP1CameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) {
  Update(mgr, 0.f, camera, state);
}

void CMP1CameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                   const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CMP1CameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                SCameraState& state) {
  const CCameraManagerMP1* cameras =
      static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetCameraManager();
  const CGameCameraMP1& current = cameras->GetCurrentCamera(mgr);
  state.mTransform = cameras->GetCurrentCameraTransform(mgr);
  state.mVerticalFov = CAbsAngle::FromDegrees(current.GetFov());
  state.mClipNear = current.GetNearClipDistance();
  state.mClipFar = current.GetFarClipDistance();
}
