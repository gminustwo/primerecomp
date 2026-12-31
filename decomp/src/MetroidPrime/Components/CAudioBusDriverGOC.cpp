#include "MetroidPrime/Components/CAudioBusDriverGOC.hpp"

#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/AudioBusDriverUtils.hpp"
#include "MetroidPrime/CComponentSpatialLookupManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriver.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"

static NScriptMsg::EScriptEvent skEnabled = {0x6f9c29ad};
static NScriptMsg::EScriptEvent skDisabled = {0x450bbfb9};
static NScriptMsg::EScriptEvent skEntered = {0x6b8b80d0};
static NScriptMsg::EScriptEvent skLeft = {0x9f180472};

static const CGuid skBusDriverLookup(0xf43b9daf, 0x2948, 0x4220, 0xad, 0x1f, 0x05, 0xc9, 0x6b, 0x2c, 0xdb, 0xd2);

COMPONENT_CASTS_SOURCE(CAudioBusDriverGOC, 0xd515e89d)

COMPONENT_TYPE_SOURCE(CAudioBusDriverGOC, 0xd515e89d)

COMPONENT_INTERFACE_SOURCE(CAudioBusDriverGOC, 0xd515e89d)

CAudioBusDriverGOC::CAudioBusDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mInteractorCount(0)
, mEnableCount(0)
, mFrame(0)
, mValue(-1.f)
, mTransformChangedCallbackSlot(*this, &CAudioBusDriverGOC::TransformChangedCallback) {
  BuildBoundingSphere();
}

CAudioBusDriverGOC::~CAudioBusDriverGOC() {}

void CAudioBusDriverGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  LoadAudioBusSets();
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (Properties< SLdrAudioBusDriver >().x30_) {
    mEnableCount = 1;
  }
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  mTransformChangedCallbackSlot.SetActive(false);
  if (mEnableCount > 0 && IsReallyActive()) {
    AddToSpatialLookup(mgr);
  }
}

void CAudioBusDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mInteractorCount > 0) {
    RemoveOverrides();
    mInteractorCount = 0;
    if (IsReallyActive()) {
      QueueScriptMsgs(skLeft, mgr, msg.GetOriginator());
    }
  }
  if (mEnableCount > 0) {
    RemoveFromSpatialLookup();
    mEnableCount = 0;
    if (IsReallyActive()) {
      QueueScriptMsgs(skDisabled, mgr, msg.GetOriginator());
    }
  }
  mTransformChangedCallbackSlot.Disconnect();
}

void CAudioBusDriverGOC::OnAction_Enable(CStateManager& mgr, const CScriptMsg& msg) {
  if (mEnableCount < 1 && IsReallyActive()) {
    AddToSpatialLookup(mgr);
    QueueScriptMsgs(skEnabled, mgr, msg.GetOriginator());
  }
  ++mEnableCount;
}

void CAudioBusDriverGOC::OnAction_Disable(CStateManager& mgr, const CScriptMsg& msg) {
  if (mEnableCount > 0 && --mEnableCount == 0 && IsReallyActive()) {
    RemoveFromSpatialLookup();
    QueueScriptMsgs(skDisabled, mgr, msg.GetOriginator());
  }
}

void CAudioBusDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mInteractorCount > 0) {
      InstallOverrides();
    }
    if (mEnableCount > 0) {
      AddToSpatialLookup(mgr);
    }
  } else {
    if (mInteractorCount > 0) {
      RemoveOverrides();
    }
    if (mEnableCount > 0) {
      RemoveFromSpatialLookup();
    }
  }
}

void CAudioBusDriverGOC::TransformChangedCallback(const CEntityGOC& entity) {
  if (mLookupHandle.valid()) {
    mLookupHandle->Update(&mShapes, entity.Placement().mTransform, entity.Placement().mScale);
  }
}

void CAudioBusDriverGOC::EnterRegion(CStateManager& mgr, TUniqueId interactor) {
  if (mInteractorCount < 1 && IsReallyActive()) {
    InstallOverrides();
    QueueScriptMsgs(skEntered, mgr, NScriptMsg::SOriginator(interactor));
  }
  ++mInteractorCount;
}

void CAudioBusDriverGOC::LeaveRegion(CStateManager& mgr, TUniqueId interactor) {
  if (mInteractorCount > 0 && --mInteractorCount == 0 && IsReallyActive()) {
    RemoveOverrides();
    QueueScriptMsgs(skLeft, mgr, NScriptMsg::SOriginator(interactor));
  }
}

void CAudioBusDriverGOC::DriveValue(const CStateManager& mgr, float value, TUniqueId interactor) {
  if (mgr.GetFrameCount() == mFrame && mValue >= 0.f && value >= mValue) {
    return;
  }
  mValue = value;
  mFrame = mgr.GetFrameCount();
  if (CAudioManager::HasAudioBusHierarchy()) {
    const int count = Properties< SLdrAudioBusDriver >().x8_.size();
    for (int i = 0; i < count; ++i) {
      SendAudioBusDriverSettings(Properties< SLdrAudioBusDriver >().x8_[i], GetUniqueId().Value(), mBusses[i], value);
    }
  }
}

void CAudioBusDriverGOC::BuildBoundingSphere() {
  float radius = 0.01f;
  for (const SLdrAudioBusDriverSettings& settings : Properties< SLdrAudioBusDriver >().x8_) {
    const float end = GetAudioBusDriverSettingsSpline(settings).GetMaxTime();
    radius = end < radius ? radius : end;
  }
  mShapes.clear();
  mShapes.reserve(1);
  mShapes.push_back(rstl::make_ncrc_ptr< CSphereShapeData >(CSphere(CVector3f::skZeroVector, radius)));
}

void CAudioBusDriverGOC::LoadAudioBusSets() {
  const TSLdrVector< SLdrAudioBusDriverSettings >& all = Properties< SLdrAudioBusDriver >().x8_;
  mBusses.clear();
  mOwnBusses.clear();
  mBusses.reserve(ulong(long(all.size())));
  mOwnBusses.reserve(ulong(long(all.size())));
  for (const SLdrAudioBusDriverSettings& settings : all) {
    CAudioManager::TBusses busses;
    CAudioManager::TBusses ownBusses;
    AddAudioBusDriverSettingsBuses(settings, busses, ownBusses);
    mBusses.push_back(busses);
    mOwnBusses.push_back(ownBusses);
  }
}

void CAudioBusDriverGOC::AddToSpatialLookup(CStateManager& mgr) {
  if (!mLookupHandle.valid()) {
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    mLookupHandle = mgr.GameData()->GetComponentSpatialLookupManager()->AddComponent(
        skBusDriverLookup, GetUniqueId(), EntityGOC()->GetAreaId(), &mShapes, placement.mTransform, placement.mScale);
  }
  mTransformChangedCallbackSlot.SetActive(true);
}

void CAudioBusDriverGOC::RemoveFromSpatialLookup() {
  mLookupHandle.clear();
  mTransformChangedCallbackSlot.SetActive(false);
}

void CAudioBusDriverGOC::InstallOverrides() {
  const int count = Properties< SLdrAudioBusDriver >().x8_.size();
  for (int i = 0; i < count; ++i) {
    const SLdrAudioBusDriverSettings& settings = Properties< SLdrAudioBusDriver >().x8_[i];
    CAudioManager::AddAudioBusOverride(GetUniqueId().Value(), uint(settings.x1fc_), settings.x1f0_, settings.x1f4_,
                                       NAxal::EAudioBusDriverPolicy(settings.mAudioBusDriverPolicy), mBusses[i],
                                       mOwnBusses[i], EntityGOC()->GetInstanceData().mEditorId, EntityGOC()->GetAreaAssetId());
  }
}

void CAudioBusDriverGOC::RemoveOverrides() {
  CAudioManager::RemoveAudioBusOverrides(GetUniqueId().Value());
}

void CAudioBusDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6e2fd7df:
    OnAction_Disable(mgr, msg);
    break;
  case 0x71dc7496:
    OnAction_Enable(mgr, msg);
    break;
  }
}

void CAudioBusDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

COMPONENT_CONSTRUCT(CAudioBusDriverGOC)
COMPONENT_SIZE(CAudioBusDriverGOC)
