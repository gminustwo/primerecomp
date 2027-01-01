#include "MetroidPrime/Cameras/Behaviors/CFollowLocatorCameraBehavior.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFollowLocatorCameraBehaviorData.hpp"

CFollowLocatorCameraBehavior::CFollowLocatorCameraBehavior(
    const SLdrFollowLocatorCameraBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_FollowLocator), mData(data) {}

CFollowLocatorCameraBehavior::~CFollowLocatorCameraBehavior() {}

void CFollowLocatorCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                         SCameraState& state) {
  UpdateCameraTransform(mgr, camera, state);
}

void CFollowLocatorCameraBehavior::UpdateCameraTransform(CStateManager& mgr,
                                                         const CGameCamera& camera,
                                                         SCameraState& state) const {
  const rstl::optional_object< CTransform4f > xf = GetLocatorTransform(mgr, state.mWatchedObject);
  if (xf.valid()) {
    state.mTransform = *xf;
  }
}

void CFollowLocatorCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                             const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CFollowLocatorCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                          SCameraState& state) {
  UpdateCameraTransform(mgr, camera, state);
}

rstl::optional_object< CTransform4f >
CFollowLocatorCameraBehavior::GetLocatorTransform(const CStateManager& mgr, TUniqueId id) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
  if (component != nullptr &&
      component->GetInterfaceType() == EComponentInterfaceType(0x7aa90231)) {
    if (const CChar* character =
            NEntityUtils::GetCharacterFromEntity(mgr, *component->EntityGOC())) {
      return character->GetTransform(character->GetNodeId(mData.mLocatorName, NAnim::kAS_Any))
          .AsOrthonormalized();
    }
  }
  return rstl::optional_object< CTransform4f >();
}
