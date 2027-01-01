#include "MetroidPrime/Components/CMetroidPrimeMP1GOC.hpp"

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NUtilMP1GOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

MP1GOC_PROPERTIES(CMetroidPrimeMP1GOC, SLdrMetroidPrimeMP1);

COMPONENT_CASTS_SOURCE(CMetroidPrimeMP1GOC, 0xae757b71)

CMetroidPrimeMP1GOC::CMetroidPrimeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CMetroidPrimeMP1GOC::~CMetroidPrimeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CMetroidPrimeMP1GOC, 0xae757b71)

void CMetroidPrimeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

NScriptMsg::EScriptAction CMetroidPrimeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
}

EScriptObjectMessage CMetroidPrimeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
}

NScriptMsg::EScriptEvent CMetroidPrimeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
}

EScriptObjectState CMetroidPrimeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
}

bool CMetroidPrimeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  return IMP1EntityBaseGOC::CanTranslateScriptStateToEvent(state);
}

void CMetroidPrimeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMetroidPrimeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  if (mData.valid() && mScale.valid()) {
    const CAnimationParametersMP1& animation = mData->mPatternedInfo.GetAnimationParameters();
    const CModelDataMP1 model(mgr, *this,
                              CAnimResMPT(animation.GetACSFile(),
                                          CScale3f(mScale->GetX(), mScale->GetY(), mScale->GetZ()),
                                          animation.GetCharacter(), animation.GetInitialAnimation(), true),
                              CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::Default());
    const CMetroidPrimeDataMP1& data = *mData;
    mEntity.emplace(mgr, CEntityInfoMP1(this, EScriptObjectType(0x80)), EntityGOC()->Placement().mTransform, model,
                    data.mPatternedInfo, data.mActorParms, data.mStage, data.mShakeData1, data.mShakeData2,
                    data.mShakeData3, data.mIceAttack, data.mParticle1, data.mBeams, data.mBeamSound,
                    data.mBeamSoundVolume, data.mWeapon1, data.mDamage1, data.mShakeData4, data.mWeapon2,
                    data.mDamage2, data.mShakeData5, data.mPoisonInfo, data.mDamage3, data.mShakeData6,
                    data.mParticle2, data.mSwoosh, data.mParticle3, data.mParticle4, data.mShadowSize,
                    data.mShadowOpacity, data.mVulnerabilities);
    mData.clear();
    mScale.clear();
  }
}

TUniqueId CMetroidPrimeMP1GOC::CreateMetroidPrimeGameObject(CStateManager& mgr, bool active, TAreaId areaId,
                                                            const CTransform4f& xf, const CVector3f& scale,
                                                            const CMetroidPrimeDataMP1& data) {
  CMetroidPrimeMP1GOC* const component =
      NUtilMP1GOC::CreateMP1GOC< CMetroidPrimeMP1GOC >(mgr, active, areaId, NUtilMP1GOC::TConnections());
  if (component == nullptr) {
    return kInvalidUniqueId;
  }
  component->mData = data;
  component->mScale = scale;
  NUtilMP1GOC::CreateEntityGOC(mgr, component->GetInstanceData().mEditorId, component->GetUniqueId(), areaId, active,
                               xf, NUtilMP1GOC::TConnections());
  return component->GetUniqueId();
}

COMPONENT_CONSTRUCT(CMetroidPrimeMP1GOC)
COMPONENT_SIZE(CMetroidPrimeMP1GOC)
