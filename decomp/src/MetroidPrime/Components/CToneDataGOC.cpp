#include "MetroidPrime/Components/CToneDataGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrToneData.hpp"

COMPONENT_CASTS_SOURCE(CToneDataGOC, 0x67598be)

CToneDataGOC::CToneDataGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CToneDataGOC, 0x67598be)

COMPONENT_INTERFACE_SOURCE(CToneDataGOC, 0x67598be)

void CToneDataGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CToneDataGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CToneDataGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CToneDataGOC::~CToneDataGOC() {}

void CToneDataGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const CObjectId area = EntityGOC()->GetAreaAssetId();
  const TSLdrVector< SLdrToneTapHoldPair >& tones = Properties< SLdrToneData >().x8_;
  mTapSounds.reserve(tones.size());
  mHoldSounds.reserve(tones.size());
  for (const SLdrToneTapHoldPair& tone : tones) {
    { // copied, and gone before the next one is asked for
      const rstl::optional_object< TLockedToken< CAudioSoundEffect > > tap =
          TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, tone.x0_, area);
      mTapSounds.push_back(tap);
    }
    {
      const rstl::optional_object< TLockedToken< CAudioSoundEffect > > hold =
          TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, tone.x10_, area);
      mHoldSounds.push_back(hold);
    }
  }
}

ulong CToneDataGOC::GetToneCount() const { return Properties< SLdrToneData >().x8_.size(); }

bool CToneDataGOC::TryGetToneStoppedFadeOut(float& time) const {
  if (Properties< SLdrToneData >().x34_) {
    time = Properties< SLdrToneData >().x30_;
    return true;
  }
  return false;
}

CAudioHandle CToneDataGOC::PlayTapAtIndex(ulong index, const CVector3f& position) {
  CAudioHandle handle = CAudioHandle::NullHandle();
  const SLdrToneData& properties = Properties< SLdrToneData >();
  if (index < ulong(properties.x8_.size()) && mTapSounds[int(index)].valid()) {
    NAudioManager::SSoundParameters parms;
    parms.mAreaAssetId = EntityGOC()->GetAreaAssetId();
    parms.mOwnerId = GetEntityUniqueId().GetRaw();
    if (!properties.x35_) {
      parms.mRoutingMode = NAudioManager::kRM_Unknown4;
      parms.mTransform = CTransform4f::Translate(position);
    }
    handle = (*mTapSounds[int(index)])->Play(parms);
  }
  return handle;
}

CAudioHandle CToneDataGOC::PlayHoldAtIndex(ulong index, const CVector3f& position) {
  CAudioHandle handle = CAudioHandle::NullHandle();
  const SLdrToneData& properties = Properties< SLdrToneData >();
  if (index < ulong(properties.x8_.size()) && mHoldSounds[int(index)].valid()) {
    NAudioManager::SSoundParameters parms;
    parms.mAreaAssetId = EntityGOC()->GetAreaAssetId();
    parms.mOwnerId = GetEntityUniqueId().GetRaw();
    if (!properties.x35_) {
      parms.mRoutingMode = NAudioManager::kRM_Unknown4;
      parms.mTransform = CTransform4f::Translate(position);
    }
    handle = (*mHoldSounds[int(index)])->Play(parms);
  }
  return handle;
}

COMPONENT_CONSTRUCT(CToneDataGOC)
COMPONENT_SIZE(CToneDataGOC)
