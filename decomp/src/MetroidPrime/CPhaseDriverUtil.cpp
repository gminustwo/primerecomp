#include "MetroidPrime/CPhaseDriverUtil.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorKeyframeGOC.hpp"
#include "MetroidPrime/Components/CColorModifierGOC.hpp"
#include "MetroidPrime/Components/CContextInteractionGOC.hpp"
#include "MetroidPrime/Components/CEffectVariableDriverGOC.hpp"
#include "MetroidPrime/Components/CFogVolumeGOC.hpp"
#include "MetroidPrime/Components/CLightDynamicGOC.hpp"
#include "MetroidPrime/Components/CObjectFollowGOC.hpp"
#include "MetroidPrime/Components/CSoundVolumeModifierGOC.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/Components/CUVTransformGOC.hpp"
#include "MetroidPrime/Components/IMaterialVariableDriverGOC.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseDriverLinkData.hpp"
#include "rstl/reserve_more.hpp"

// The interfaces' names are guesses.
static const EComponentInterfaceType kColorModifier = EComponentInterfaceType(0xb85d6790);
static const EComponentInterfaceType kSplineMotion = EComponentInterfaceType(0x2c4f2d31);
static const EComponentInterfaceType kLightDynamic = EComponentInterfaceType(0x9ee5541d);
static const EComponentInterfaceType kContextInteraction = EComponentInterfaceType(0x59cfbbd7);
static const EComponentInterfaceType kUVTransform = EComponentInterfaceType(0x6302bbb3);
static const EComponentInterfaceType kActorKeyframe = EComponentInterfaceType(0x1fb9af22);
static const EComponentInterfaceType kFogVolume = EComponentInterfaceType(0x73aecd92);
static const EComponentInterfaceType kSoundVolumeModifier = EComponentInterfaceType(0xc03cd39d);
static const EComponentInterfaceType kPhaseResponder = EComponentInterfaceType(0x25d40ac3);
static const EComponentInterfaceType kObjectFollow = EComponentInterfaceType(0x10ea9ec8);
static const EComponentInterfaceType kEffectVariableDriver = EComponentInterfaceType(0xfd5075f3);
static const EComponentInterfaceType kMaterialVariableDriver = EComponentInterfaceType(0xe1684060);

// What a phase can drive.
static const EComponentInterfaceType kDrivenInterfaces[] = {
    kColorModifier,  kSplineMotion,        kLightDynamic,   kContextInteraction, kUVTransform,          kActorKeyframe,
    kFogVolume,      kSoundVolumeModifier, kPhaseResponder, kObjectFollow,       kEffectVariableDriver, kMaterialVariableDriver};

template < typename T >
static inline T* CastToInterface(CGameObjectComponent* component, EComponentInterfaceType type) {
  return component->GetInterfaceType() == type ? static_cast< T* >(component) : nullptr;
}

static inline CScriptMsg ActionMsg(NScriptMsg::EScriptAction action, const CGameObjectComponent& owner,
                                   const CGameObjectComponent& target) {
  return CScriptMsg::Create(action, owner.GetUniqueId(), target.GetUniqueId(),
                            rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent);
}

CPhaseDriverUtil::CPhaseDriverUtil() {}

void CPhaseDriverUtil::ClearCachedEntries() { mEntries.clear(); }

void CPhaseDriverUtil::AddCacheEntriesByLink(const CStateManager& mgr, const CGameObjectComponent& owner,
                                             NScriptMsg::EScriptLink link) {
  for (int i = 0; i < int(sizeof(kDrivenInterfaces) / sizeof(kDrivenInterfaces[0])); ++i) {
    NGOCIter::TRangeWrapper< NGOCIter::CLinkedComponentRange > range =
        owner.LinkedComponentRangeWithData(mgr.GetObjectManager(), link, kDrivenInterfaces[i], nullptr);
    for (const auto& linked : range) {
      CDataEnumValue tag = CDataEnumValue::Invalid();
      const STypedefInterfaceProperties* const data = linked.mItem->mData.get();
      if (data != nullptr && data->GetTypedefInterfaceType() == ETypedefInterfaceType(0x13e7569a)) {
        const SLdrPhaseDriverLinkData& phase = *static_cast< const SLdrPhaseDriverLinkData* >(data);
        if (phase.xc_) {
          tag = phase.x8_;
        }
      }
      const SCachedEntity entity = {*linked.mId, tag};
      rstl::reserve_more(mEntries, 1);
      mEntries.push_back(entity);
    }
  }
}

void CPhaseDriverUtil::ResetCachedEntries(CStateManager& mgr, CGameObjectComponent& owner, const TTags& tags) {
  for (int i = 0; i < mEntries.size(); ++i) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mEntries[i].mId);
    if (component == nullptr) {
      continue;
    }
    switch (uint(component->GetInterfaceType())) {
    case 0xb85d6790: {
      const CScriptMsg msg = ActionMsg(CColorModifierGOC::GetResetAction(), owner, *component);
      CColorModifierGOC::CastToPtr(component)->CColorModifierGOC::AcceptScriptMsg(mgr, msg);
      break;
    }
    case 0xc03cd39d: {
      const CScriptMsg msg = ActionMsg(CSoundVolumeModifierGOC::GetResetAction(), owner, *component);
      CSoundVolumeModifierGOC::CastToPtr(component)->CSoundVolumeModifierGOC::AcceptScriptMsg(mgr, msg);
      break;
    }
    case 0x2c4f2d31: {
      const CScriptMsg msg = ActionMsg(CSplineMotionGOC::GetResetToInitialTimeAndStartAction(), owner, *component);
      CSplineMotionGOC::CastToPtr(component)->CSplineMotionGOC::AcceptScriptMsg(mgr, msg);
      break;
    }
    case 0x9ee5541d: {
      const CScriptMsg msg = ActionMsg(CLightDynamicGOC::GetResetAction(), owner, *component);
      CLightDynamicGOC::CastToPtr(component)->CLightDynamicGOC::AcceptScriptMsg(mgr, msg);
      break;
    }
    case 0x25d40ac3:
      CastToInterface< IPhaseResponderGOC >(component, kPhaseResponder)->ResetPhase(mgr, mEntries[i].mTag, tags);
      break;
    case 0x10ea9ec8:
      CObjectFollowGOC::CastToPtr(component)->SetUnwindingPhase(0.f);
      break;
    }
  }
}

void CPhaseDriverUtil::SetUseExternalTimeOnCachedEntries(CStateManager& mgr, CGameObjectComponent& owner, bool use,
                                                         int index, const TTags& tags) {
  for (int i = 0; i < mEntries.size(); ++i) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mEntries[i].mId);
    if (component == nullptr) {
      continue;
    }
    switch (uint(component->GetInterfaceType())) {
    case 0xb85d6790:
      CColorModifierGOC::CastToPtr(component)->SetUseExternalTime(use);
      break;
    case 0xc03cd39d:
      CSoundVolumeModifierGOC::CastToPtr(component)->SetUseExternalTime(mgr, use);
      break;
    case 0x2c4f2d31:
      CSplineMotionGOC::CastToPtr(component)->SetUseExternalTime(mgr, use);
      break;
    case 0x9ee5541d:
      CLightDynamicGOC::CastToPtr(component)->SetUseExternalTime(mgr, use);
      break;
    case 0x25d40ac3:
      CastToInterface< IPhaseResponderGOC >(component, kPhaseResponder)
          ->SetExternallyDriven(mgr, IPhaseResponderGOC::EExternallyDriven(use), mEntries[i].mTag, index, tags);
      break;
    }
  }
}

void CPhaseDriverUtil::SetPhaseOnCachedEntries(CStateManager& mgr, CGameObjectComponent& owner, float phase,
                                               const NScriptMsg::SOriginator& originator, int index,
                                               const TTags& tags) {
  const float clamped = CMath::FastMin(CMath::FastMax(0.f, phase), 1.f);
  for (int i = 0; i < mEntries.size(); ++i) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mEntries[i].mId);
    if (component == nullptr) {
      continue;
    }
    switch (uint(component->GetInterfaceType())) {
    case 0xb85d6790:
      CColorModifierGOC::CastToPtr(component)->SetPhase(mgr, clamped);
      break;
    case 0xc03cd39d:
      CSoundVolumeModifierGOC::CastToPtr(component)->SetPhase(mgr, clamped);
      break;
    case 0x2c4f2d31:
      CSplineMotionGOC::CastToPtr(component)->SetTimePercentage(mgr, clamped, CSplineMotionGOC::kSTMD_FromChange,
                                                                CSplineMotionGOC::kSTFTU_No);
      break;
    case 0x9ee5541d:
      CLightDynamicGOC::CastToPtr(component)->SetPhase(mgr, clamped);
      break;
    case 0x73aecd92:
      CFogVolumeGOC::CastToPtr(component)->SetPhase(mgr, clamped);
      break;
    case 0x59cfbbd7:
      CContextInteractionGOC::CastToPtr(component)->SetInteractionGridPhase(clamped);
      break;
    case 0x6302bbb3:
      CUVTransformGOC::CastToPtr(component)->SetPhaseExternal(mgr, clamped);
      break;
    case 0x1fb9af22:
      CActorKeyframeGOC::CastToPtr(component)->SetPhaseForCurrentAnimation(mgr, clamped);
      break;
    case 0x25d40ac3:
      CastToInterface< IPhaseResponderGOC >(component, kPhaseResponder)
          ->SetPhase(mgr, clamped, originator, mEntries[i].mTag, index, tags);
      break;
    case 0x10ea9ec8:
      CObjectFollowGOC::CastToPtr(component)->SetUnwindingPhase(clamped);
      break;
    case 0xfd5075f3:
      CEffectVariableDriverGOC::CastToPtr(component)->ApplyFloat(mgr, clamped);
      break;
    case 0xe1684060:
      CastToInterface< IMaterialVariableDriverGOC >(component, kMaterialVariableDriver)->SetPhase(mgr, clamped);
      break;
    }
  }
}
