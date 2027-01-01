#pragma once

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "types.h"

class CUser;

// A key of the keyboard; this build has none.
struct COsKeyState {
  explicit inline COsKeyState(int key) : mKey(key) {}

  int mKey;
};

struct COsMouseState {
  inline COsMouseState()
  : x0_(0), x4_(0), x8_(0), xc_(0), x10_0_(false), x10_1_(false), x10_2_(false) {}

  int x0_;
  int x4_;
  int x8_;
  int xc_;
  bool x10_0_ : 1;
  bool x10_1_ : 1;
  bool x10_2_ : 1;
};

// The console: how it is used (on its own screen or on a television), its language and its user.
class COsContext {
public:
  enum EProcessStatus {};
  enum ERegion {
    kRE_Japan,
    kRE_America,
    kRE_Europe,
    kRE_China = 4,
    kRE_Korea,
    kRE_Taiwan,
  };
  enum ELanguage {
    kLA_Japanese,
    kLA_English,
    kLA_French,
    kLA_German,
    kLA_Italian,
    kLA_Spanish,
    kLA_Dutch,
    kLA_Portuguese,
    kLA_Russian,
    kLA_Taiwanese,
    kLA_SimplifiedChinese,
    kLA_TraditionalChinese,
    kLA_Korean,
  };

  COsContext();
  virtual ~COsContext();
  void Shutdown();
  void Update();
  void BeginFrame();
  void EndFrame();
  void Quit();
  bool IsReadyToQuit() const;
  CUser& User();

  void SetHardwareMode(NHardwareContext::EMode mode);
  NHardwareContext::EMode GetHardwareMode() const;
  void SetPerformanceConfig(NHardwareContext::EMode mode,
                            NHardwareContext::EPerformanceConfig config);
  NHardwareContext::SClockRates GetHardwareClockRates() const;
  NHardwareContext::SHardwareCode GetHardwareCode() const;

  // What other systems have.
  COsMouseState GetOsMouseState() const;
  bool GetInFocus() const;
  void SetCaptureMouse(bool capture);
  void SetKeyDown(ushort key, bool down);
  void SetKeyUp(ushort key, bool up);
  COsKeyState GetOsKeyState(int key) const;
  bool EnumerateChangedKeys(const bool (*visit)(const COsKeyState&, void*), void* context) const;
  void ClrChangedKeys() const;
  uint SetTextColor(uint color);
  uint SetBkColor(uint color);

  static void BlockReleaseToBackground();
  static void UnblockReleaseToBackground();
  static void EnableHomeButtonMenu(bool enable);
  static bool IsDirtyShutdown();
  static bool IsDebuggerPresent();
  static void InstallForegroundStatusChangeCallback(void (*callback)(EProcessStatus));

  static ERegion GetRegion();
  static void SetRegion(ERegion region);
  static ELanguage GetLanguage();
  static void SetLanguage(ELanguage language);
  static int GetScreenWidth();
  static int GetScreenHeight();
  static int GetHandheldFullWidth();
  static int GetHandheldFullHeight();
  static int GetHandheldContentWidth();
  static int GetHandheldContentHeight();

private:
  void CheckHardwareMode();

  NHardwareContext::EMode mHardwareMode;
  bool mQuit;
  CUser* mUser; // null until it is asked for
};
CHECK_SIZEOF(COsContext, 0x18);

extern COsContext* gpOsContext;
