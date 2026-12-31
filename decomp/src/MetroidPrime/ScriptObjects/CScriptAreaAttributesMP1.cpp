#include "MetroidPrime/ScriptObjects/CScriptAreaAttributesMP1.hpp"

#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/TSignal.hpp"

CScriptAreaAttributesMP1::CScriptAreaAttributesMP1(const CEntityInfoMP1& info, bool showSkybox,
                                                   NGameAreaMP1::EEnvFxType envFx, float envFxDensity,
                                                   float envFxOpacity, float thermalHeat, float xrayLight,
                                                   float worldLightingLevel, const CObjectId& skybox,
                                                   EPhazonDamageType phazon)
: CEntityMP1(info)
, mShowSkybox(showSkybox)
, mEnvFx(envFx)
, mEnvFxDensity(envFxDensity)
, mEnvFxOpacity(envFxOpacity)
, mThermalHeat(thermalHeat)
, mXrayLight(xrayLight)
, mWorldLightingLevel(worldLightingLevel)
, mSkybox(skybox)
, mPhazon(phazon) {}

void CScriptAreaAttributesMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
  if (mAreaId == kInvalidAreaUniqueId) {
    return;
  }
  switch (msg) {
  case kSM_InitializedInArea: {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = GameLogicMP1(mgr).AreaGameLogic(GetAreaId());
    if (logic.get() != nullptr) {
      logic->SetAreaAttributes(this);
    }
    GetOwnerGOC()->EntityGOC()->GetArea()->AddStateNotificationCallback(
        CGameArea::TStateCallback(this, &CScriptAreaAttributesMP1::AreaStateChangedCallback));
    const TAreaId area = mAreaId;
    if (area == mgr.AreaManager()->GetCurrentAreaId()) {
      SetEnvFX(mgr);
    }
    break;
  }
  case kSM_Deleted: {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = GameLogicMP1(mgr).AreaGameLogic(GetAreaId());
    if (logic.get() != nullptr) {
      logic->SetAreaAttributes(nullptr);
    }
    GetOwnerGOC()->EntityGOC()->GetArea()->RemoveStateNotificationCallback(
        CGameArea::TStateCallback(this, &CScriptAreaAttributesMP1::AreaStateChangedCallback));
    break;
  }
  default:
    break;
  }
}

void CScriptAreaAttributesMP1::AreaStateChangedCallback(CStateManager& mgr, CGameArea&,
                                                        const NGameArea::EAreaStateChange change) {
  if (change == NGameArea::kASC_SetAsCurrent) {
    SetEnvFX(mgr);
  }
}

void CScriptAreaAttributesMP1::SetEnvFX(CStateManager& mgr) {
  CEnvFxManagerMP1* effects = GameLogicMP1(mgr).GetEnvFxManager();
  effects->FadeDensity(mEnvFxDensity, 500);
  effects->FadeOpacity(mEnvFxOpacity, 0.5f);
}
