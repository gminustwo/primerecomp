#include "MetroidPrime/Components/CVoiceEffectGOC.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVoiceEffect.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skUsageBoundsLink = {0x530279ad};

static NAxal::SVoiceEffectSettings SettingsOf(const SLdrAudioEffectSettings& data) {
  NAxal::SVoiceEffectSettings settings;
  settings.mVoiceFilter = NAxal::ConvertFilterString(data.x0_);
  if (settings.mVoiceFilter.mType == NAxal::kFT_None) {
    settings.mVoiceFilter = data.x30_ != -1 ? NAxal::SFilterSettings(NAxal::kFT_LowPassOnePole, data.x30_, 0.f, 0.f)
                                            : NAxal::SFilterSettings();
  }
  settings.mAuxFilter = NAxal::ConvertFilterString(data.x18_);
  settings.mVolumeScale = NAxal::ConvertDbToScale(data.x34_);
  settings.mEffectSend = data.x38_;
  return settings;
}

static NAxal::SVoiceEffectModulation ModulationOf(const SLdrVoiceEffect& properties) {
  if (properties.mVoiceSpatialParameter == 0) {
    return NAxal::SVoiceEffectModulation();
  }
  return NAxal::SVoiceEffectModulation(NAxal::EVoiceSpatialParameter(properties.mVoiceSpatialParameter),
                                       rstl::optional_object< CMayaSpline >(properties.x78_));
}

COMPONENT_CASTS_SOURCE(CVoiceEffectGOC, 0x24d9d323)

CVoiceEffectGOC::CVoiceEffectGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CVoiceEffectGOC::Think)
, mModulation(ModulationOf(Properties< SLdrVoiceEffect >()))
, mSettings(SettingsOf(Properties< SLdrVoiceEffect >().x18_[0]))
, mSettingsIndex(0)
, mStarted(false)
, mInstalled(false) {}

COMPONENT_TYPE_SOURCE(CVoiceEffectGOC, 0x24d9d323)

COMPONENT_INTERFACE_SOURCE(CVoiceEffectGOC, 0x24d9d323)

void CVoiceEffectGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3294dcd1:
    OnAction_SwitchToSettings3(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x42380a78:
    OnAction_SwitchToSettings2(mgr, msg);
    break;
  case 0x45c0afb0:
    OnAction_SwitchToSettings6(mgr, msg);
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
  case 0x5c513708:
    OnAction_SwitchToSettings8(mgr, msg);
    break;
  case 0x688d055e:
    OnAction_SwitchToSettings0(mgr, msg);
    break;
  case 0x707a15c2:
    OnAction_SwitchToSettings9(mgr, msg);
    break;
  case 0x73eeac64:
    OnAction_StopEffect(mgr, msg);
    break;
  case 0x9e40ebb9:
    OnAction_StartEffect(mgr, msg);
    break;
  case 0xb68069f0:
    OnAction_SwitchToSettings4(mgr, msg);
    break;
  case 0xda32d02b:
    OnAction_SwitchToSettings7(mgr, msg);
    break;
  case 0xec59863c:
    OnAction_SwitchToSettings5(mgr, msg);
    break;
  case 0xfe7f5281:
    OnAction_SwitchToSettings1(mgr, msg);
    break;
  }
}

static inline NAxal::SAcousticShape ShapeOf(const CEntityGOC::SPlacement& placement) {
  return NAxal::SAcousticShape(COBBox(placement.mTransform, HalfExtentsOf(placement)));
}

CVoiceEffectGOC::~CVoiceEffectGOC() {}

void CVoiceEffectGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  StopEffect(mgr);
}

void CVoiceEffectGOC::OnAction_StartEffect(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StartEffect(mgr);
    mThinkSlot.SetActive(ShouldThink());
  }
}

void CVoiceEffectGOC::OnAction_StopEffect(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopEffect(mgr);
    mThinkSlot.SetActive(ShouldThink());
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings0(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(0);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings1(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(1);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings2(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(2);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings3(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(3);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings4(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(4);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings5(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(5);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings6(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(6);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings7(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(7);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings8(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(8);
  }
}

void CVoiceEffectGOC::OnAction_SwitchToSettings9(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SwitchToSettings(9);
  }
}

void CVoiceEffectGOC::Think(CStateManager& mgr, float dt) {
  if (Properties< SLdrVoiceEffect >().xbd_ && !mStarted) {
    const CVector3f listener = CAudioManager::GetListenerTransform().GetTranslation();
    if (mBounds.FindCollisionShape(listener) != nullptr) {
      StartEffect(mgr);
    }
  }
  if (Properties< SLdrVoiceEffect >().xbe_ && mStarted) {
    const CVector3f listener = CAudioManager::GetListenerTransform().GetTranslation();
    if (mBounds.FindCollisionShape(listener) == nullptr) {
      StopEffect(mgr);
    }
  }
}

void CVoiceEffectGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(ShouldThink());
}

bool CVoiceEffectGOC::ShouldThink() const {
  const SLdrVoiceEffect& properties = Properties< SLdrVoiceEffect >();
  return IsReallyActive() && properties.mAcousticBounds.mAcousticBoundsType == 0 &&
         (properties.xbd_ || properties.xbe_);
}

void CVoiceEffectGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  Init(mgr);
  if (Properties< SLdrVoiceEffect >().xbc_) {
    StartEffect(mgr);
  }
}

void CVoiceEffectGOC::Init(const CStateManager& mgr) {
  const NAxal::SAcousticShape collisionShape = ShapeOf(EntityGOC()->Placement());
  NAxal::SAcousticShape usageShape = collisionShape;
  const SLdrVoiceEffect& properties = Properties< SLdrVoiceEffect >();
  const TUniqueId id = properties.xbf_ ? FindLinkedObject(mgr.GetObjectManager(), skUsageBoundsLink) : kInvalidUniqueId;
  if (id != kInvalidUniqueId) {
    const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
    const CEntityGOC* entity = component != nullptr ? component->EntityGOC() : nullptr;
    usageShape = ShapeOf(entity->Placement());
    mBounds = NAxal::SAcousticBounds(NAxal::SBoundsFadeSpline(
        NAxal::EBoundsSplineType(properties.mBoundsSplineType), properties.x40_));
  } else {
    mBounds = NAxal::SAcousticBounds(NAxal::SAcousticBounds::EMode(properties.mAcousticBounds.mAcousticBoundsType),
                                     properties.mAcousticBounds.x0_);
  }
  mBounds.AddCollisionShape(collisionShape);
  mBounds.AddUsageShape(usageShape);
}

void CVoiceEffectGOC::StartEffect(CStateManager& mgr) {
  InstallEffect();
  mStarted = true;
}

void CVoiceEffectGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (!mInstalled && mStarted) {
      InstallEffect();
    }
  } else if (mInstalled) {
    UninstallEffect();
  }
  mThinkSlot.SetActive(ShouldThink());
}

void CVoiceEffectGOC::InstallEffect() {
  CAudioManager::AddVoiceEffect(ushort(GetUniqueId().GetRaw()), mBounds, mModulation, mSettings,
                                NAxal::kAEST_AlongLeft);
  mInstalled = true;
}

void CVoiceEffectGOC::UninstallEffect() {
  CAudioManager::RemoveVoiceEffect(ushort(GetUniqueId().GetRaw()));
  mInstalled = false;
}

void CVoiceEffectGOC::StopEffect(CStateManager& mgr) {
  UninstallEffect();
  mStarted = false;
}

void CVoiceEffectGOC::SwitchToSettings(int index) {
  const SLdrVoiceEffect& properties = Properties< SLdrVoiceEffect >();
  if (index >= int(properties.x18_.size()) || mSettingsIndex == index) {
    return;
  }
  mSettings = SettingsOf(properties.x18_[index]);
  if (mInstalled) {
    CAudioManager::UpdateVoiceEffect(ushort(GetUniqueId().GetRaw()), mSettings, properties.xb0_);
  }
  mSettingsIndex = index;
}

COMPONENT_CONSTRUCT(CVoiceEffectGOC)
COMPONENT_SIZE(CVoiceEffectGOC)
