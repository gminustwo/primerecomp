#include "MetroidPrime/ScriptObjects/CScriptCameraWaterStateProxyMP1.hpp"

CScriptCameraWaterStateProxyMP1::CScriptCameraWaterStateProxyMP1(const CEntityInfoMP1& info) : CEntityMP1(info) {}

CScriptCameraWaterStateProxyMP1::~CScriptCameraWaterStateProxyMP1() {}

void CScriptCameraWaterStateProxyMP1::EnteredWater(CStateManager& mgr) {
  if (GetActive()) {
    SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
  }
}

void CScriptCameraWaterStateProxyMP1::ExitedWater(CStateManager& mgr) {
  if (GetActive()) {
    SendScriptMsgs(kSS_Zero, mgr, kSM_None);
  }
}
