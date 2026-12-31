#include "MetroidPrime/ScriptObjects/CScriptDistanceFogMP1.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptDistanceFogMP1::CScriptDistanceFogMP1(const CEntityInfoMP1& info, float thermalTarget, float thermalSpeed,
                                             float xrayTarget, float xraySpeed, bool isExplicit)
: CEntityMP1(info)
, mThermalTarget(thermalTarget)
, mThermalSpeed(thermalSpeed)
, mXrayTarget(xrayTarget)
, mXraySpeed(xraySpeed)
, mExplicit(isExplicit) {}

void* CScriptDistanceFogMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptDistanceFogMP1) {
    return const_cast< CScriptDistanceFogMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

void CScriptDistanceFogMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);

  const TAreaId area = GetAreaId();
  if (area != kInvalidAreaUniqueId && GetActive()) {
    rstl::ncrc_ptr< CAreaGameLogicMP1 > areaLogic = GameLogicMP1(mgr).AreaGameLogic(area);
    switch (msg) {
    case kSM_Action:
      if (!close_enough(mThermalSpeed, 0.f)) {
        areaLogic->SetThermalHeatFade(mThermalSpeed, mThermalTarget);
      }
      if (!close_enough(mXraySpeed, 0.f)) {
        areaLogic->SetWorldLightFade(mXraySpeed, mXrayTarget);
      }
      break;
    default:
      break;
    }
  }
}
