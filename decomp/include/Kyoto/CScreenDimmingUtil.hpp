#pragma once

// Keeps the console from dimming its screen.
class CScreenDimmingUtil {
public:
  static void ForceEnableScreenDimmingOverrideRefCount(bool enable);
  static void DisableScreenDimming();
  static void EnableScreenDimming();
};
