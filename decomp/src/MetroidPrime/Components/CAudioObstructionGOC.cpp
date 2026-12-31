#include "MetroidPrime/Components/CAudioObstructionGOC.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioObstruction.hpp"

COMPONENT_CASTS_SOURCE(CAudioObstructionGOC, 0xece8e32e)

CAudioObstructionGOC::CAudioObstructionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mVolume(0)
, mTransformChangedCallbackSlot(*this, &CAudioObstructionGOC::TransformChangedCallback) {}

CAudioObstructionGOC::~CAudioObstructionGOC() {}

COMPONENT_TYPE_SOURCE(CAudioObstructionGOC, 0xece8e32e)

COMPONENT_INTERFACE_SOURCE(CAudioObstructionGOC, 0xece8e32e)

void CAudioObstructionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

inline void CAudioObstructionGOC::UpdateVolume(const CEntityGOC& entity) {
  const CEntityGOC::SPlacement& placement = entity.Placement();
  const CVector3f extents = HalfExtentsOf(placement);
  const COBBox box = COBBox::FromAABox(CAABox(-extents, extents), placement.mTransform);
  if (mVolume != 0) {
    CAudioManager::UpdateObstructionVolume(mVolume, box);
  } else {
    mVolume = CAudioManager::AddObstructionVolume(
        NAudioManager::EAudioObstructionType(Properties< SLdrAudioObstruction >().mAudioObstructionType), box);
  }
}

void CAudioObstructionGOC::RemoveObstruction() {
  if (mVolume != 0) {
    CAudioManager::RemoveObstructionVolume(mVolume);
    mTransformChangedCallbackSlot.SetActive(false);
    mVolume = 0;
  }
}

void CAudioObstructionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveObstruction();
  mTransformChangedCallbackSlot.Disconnect();
}

void CAudioObstructionGOC::TransformChangedCallback(const CEntityGOC& entity) { UpdateVolume(entity); }

void CAudioObstructionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    AddObstruction();
  }
}

void CAudioObstructionGOC::AddObstruction() {
  UpdateVolume(*EntityGOC());
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  mTransformChangedCallbackSlot.SetActive(true);
}

void CAudioObstructionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mVolume == 0) {
      AddObstruction();
    }
  } else {
    RemoveObstruction();
  }
}

COMPONENT_CONSTRUCT(CAudioObstructionGOC)
COMPONENT_SIZE(CAudioObstructionGOC)
