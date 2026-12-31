#include "Kyoto/CScreenDimmingUtil.hpp"

static bool sIsDimmingDisabled;
static int sDisableCount;

void CScreenDimmingUtil::ForceEnableScreenDimmingOverrideRefCount(bool) {}

void CScreenDimmingUtil::DisableScreenDimming() {
  if (sDisableCount++ >= 0 && !sIsDimmingDisabled) {
    sIsDimmingDisabled = true;
  }
}

void CScreenDimmingUtil::EnableScreenDimming() {
  if (--sDisableCount <= 0 && sIsDimmingDisabled) {
    sIsDimmingDisabled = false;
  }
}
