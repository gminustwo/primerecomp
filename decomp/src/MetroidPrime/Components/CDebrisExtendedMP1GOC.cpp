#include "MetroidPrime/Components/CDebrisExtendedMP1GOC.hpp"

#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDebrisExtendedMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CDebrisExtendedMP1GOC, 0x6665f6df)

CDebrisExtendedMP1GOC::CDebrisExtendedMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CDebrisExtendedMP1GOC::~CDebrisExtendedMP1GOC() {}

COMPONENT_TYPE_SOURCE(CDebrisExtendedMP1GOC, 0x6665f6df)

void CDebrisExtendedMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xac46750:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x1616cb02:
    OnAction_ToggleActive(mgr, msg);
    break;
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
  case 0xf086c296:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CDebrisExtendedMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xf086c296};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xac46750};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x1616cb02};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CDebrisExtendedMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xac46750:
    return kSM_Deactivate;
  case 0x1616cb02:
    return kSM_ToggleActive;
  case 0xf086c296:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CDebrisExtendedMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x8659821a};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0x6447fe25};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x2d0f835d};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x69c6e581};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xdc137c5a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CDebrisExtendedMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2d0f835d:
    return kSS_Inactive;
  case 0x6447fe25:
    return kSS_Arrived;
  case 0x69c6e581:
    return kSS_Zero;
  case 0x8659821a:
    return kSS_Active;
  case 0xdc137c5a:
    return kSS_Dead;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CDebrisExtendedMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
  case kSS_Zero:
  case kSS_Dead:
    return true;
  default:
    return false;
  }
}

void CDebrisExtendedMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDebrisExtendedMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CDebrisExtendedMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDebrisExtendedMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

static inline CScale3f ScaleOf(const CVector3f& scale) { return CScale3f(scale.GetX(), scale.GetY(), scale.GetZ()); }

void CDebrisExtendedMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrDebrisExtendedMP1& properties = Properties< SLdrDebrisExtendedMP1 >();
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const uint type = gpResourceFactory->GetTypeById(properties.mModel);
  // The third particle gets the second one's scale, in the game too; its own is never read.
  mEntity.emplace(
      mgr, CEntityInfoMP1(this, kST_DebrisExtended), EntityGOC()->Placement().mTransform,
      type == uint(-1) ? CModelDataMP1()
                       : CModelDataMP1(*this,
                                       CStaticResMPT(properties.mModel, ScaleOf(EntityGOC()->Placement().mScale)),
                                       CModelLightingDataMP1::FromParams(actor)),
      actor,
      properties.mLinConeAngle, properties.mLinMinMag, properties.mLinMaxMag, properties.mAngMinMag,
      properties.mAngMaxMag, properties.mMinDuration, properties.mMaxDuration, properties.mColorInT,
      properties.mColorOutT, NTypedefToMP1Type::SLdrColorToColor4f(properties.mColor),
      NTypedefToMP1Type::SLdrColorToColor4f(properties.mEndsColor), properties.mScaleOutStartT, EntityGOC()->Placement().mScale,
      NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mEndScale), properties.mSpline, properties.x20f_,
      properties.mRestitution, properties.mDownwardSpeed,
      NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mLocalOffset), properties.mParticle0,
      NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mParticle0Scale),
      properties.mParticle1GlobalTranslation, properties.mDeferDeleteTillParticle1Done,
      CScriptDebrisMP1::EOrientationType(properties.mParticleOr0), properties.mParticle1,
      NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mParticle1Scale),
      properties.mParticle2GlobalTranslation, properties.mDeferDeleteTillParticle2Done,
      CScriptDebrisMP1::EOrientationType(properties.mParticleOr1), properties.mParticle2,
      NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mParticle1Scale),
      CScriptDebrisMP1::EOrientationType(properties.mParticleOr2), properties.mSolid, properties.mDieOnProjectile,
      properties.mNoBounce, properties.x210_, properties.x204_);
}

COMPONENT_CONSTRUCT(CDebrisExtendedMP1GOC)
COMPONENT_SIZE(CDebrisExtendedMP1GOC)
