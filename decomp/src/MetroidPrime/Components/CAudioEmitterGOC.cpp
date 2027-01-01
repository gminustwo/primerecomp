#include "MetroidPrime/Components/CAudioEmitterGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioEmitter.hpp"

COMPONENT_CASTS_SOURCE(CAudioEmitterGOC, 0xeea718b9)

CAudioEmitterGOC::CAudioEmitterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mTransformChangedCallbackSlot(*this, &CAudioEmitterGOC::TransformChangedCallback) {}

CAudioEmitterGOC::~CAudioEmitterGOC() {}

COMPONENT_TYPE_SOURCE(CAudioEmitterGOC, 0xeea718b9)

COMPONENT_INTERFACE_SOURCE(CAudioEmitterGOC, 0xeea718b9)

void CAudioEmitterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAudioEmitterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAudioEmitterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  UnregisterEmitter();
  mTransformChangedCallbackSlot.Disconnect();
}

void CAudioEmitterGOC::TransformChangedCallback(const CEntityGOC& entity) {
  CAudioManager::UpdateLeafEmitter(entity.GetUniqueId().GetRaw(), entity.GetAreaAssetId(), entity.Placement().mTransform);
}

void CAudioEmitterGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RegisterEmitter();
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  mTransformChangedCallbackSlot.SetActive(true);
}

void CAudioEmitterGOC::RegisterEmitter() {
  const SLdrAudioEmitter& properties = Properties< SLdrAudioEmitter >();

  const float radius = properties.xc_ ? EntityGOC()->Placement().mScale.Magnitude()
                                      : AsReal(properties.x8_);
  CAudioManager::RegisterLeafEmitter(NAudioManager::EEmitterCategory(2), GetEntityUniqueId().GetRaw(),
                                     EntityGOC()->GetAreaAssetId(), EntityGOC()->Placement().mTransform, radius);
}

void CAudioEmitterGOC::UnregisterEmitter() {
  CAudioManager::UnregisterLeafEmitter(GetEntityUniqueId().GetRaw(), EntityGOC()->GetAreaAssetId());
}

COMPONENT_CONSTRUCT(CAudioEmitterGOC)
COMPONENT_SIZE(CAudioEmitterGOC)
