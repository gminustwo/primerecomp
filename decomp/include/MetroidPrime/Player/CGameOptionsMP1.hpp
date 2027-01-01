#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameOptions;
class CInputStream;
class COutputStream;

namespace NGalleryItemsMP1 {
enum EGalleryItemsMP1 { kGI_Max = 61 };
enum EGalleryItemState { kGIS_Invalid = -1 }; // above 0, it can be selected
} // namespace NGalleryItemsMP1

// What can be set in the options, as the old game's code asks for it. Many only exist for some of the ways to
// control the game; for the others the setters do nothing.
class CGameOptionsMP1 {
public:
  enum EControlScheme {
    kCS_Invalid = -1,
    kCS_DualStick,
    kCS_Pointer,
    kCS_Hybrid,
    kCS_Classic,
    kCS_Max
  };
  // The names of the values of the ones below are guesses, but for the ones that say what the console says.
  enum ENarrationMode {
    kNM_Invalid = -1,
    kNM_Off,
    kNM_On,
    kNM_Japanese,
    kNM_ForRegion,
  };
  enum ESubtitleMode { kSM_Invalid = -1, kSM_Off, kSM_On, kSM_ForLanguage };
  enum ECameraControl { kCC_Invalid = -1, kCC_StickOnly, kCC_GyroAndStick };
  enum ECursorLock { kCL_Invalid = -1, kCL_Off, kCL_Gyro, kCL_Stick, kCL_Both };
  enum ECameraPitchRecenter { kCPR_Invalid = -1, kCPR_Off, kCPR_Horizon, kCPR_Terrain };
  enum ELegacyMapButton { kLMB_Invalid = -1, kLMB_Off, kLMB_R, kLMB_ZR };
  enum ESensitivityType { kST_CameraStick, kST_CameraGyro, kST_CursorStick, kST_CursorGyro };

  CGameOptionsMP1();
  CGameOptionsMP1(CInputStream& in, uint version);
  CGameOptionsMP1& operator=(CGameOptionsMP1&& other) = default;
  void PutTo(COutputStream& out) const;

  void RestoreDefaults();
  void RestoreControlDefaults();
  void RestoreDisplayDefaults();
  void RestoreSoundDefaults();
  void ApplyOptions();
  void SyncWithBaseGameOptions(const CGameOptions& options);
  void PushToBaseGameOptions(CGameOptions& options);

  void SetSfxVolume(int volume);
  void SetMusicVolume(int volume);
  float GetSfxVolumeF() const;
  void SetSfxVolumeF(float volume);
  float GetMusicVolumeF() const;
  void SetMusicVolumeF(float volume);
  void SetNarrationMode(ENarrationMode mode);
  void SetSubtitleMode(ESubtitleMode mode);

  float GetHudAlphaF() const;
  void SetHudAlpha(int alpha);
  void SetHudAlphaF(float alpha);
  void SetIsHelmetOn(bool on);
  void SetIsHudLag(bool on);
  void SetIsRedundantHintSystem(bool on);
  void SetIsExtrasAlertsOn(bool on);
  void SetIsEnglishHud(bool on);
  bool IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1 item) const;
  void SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1 item,
                                NGalleryItemsMP1::EGalleryItemState state);
  void SetColorAssistMode(CTrilogyUtilMPT::EColorAssistMode mode);
  void SetColorAssistStrength(CTrilogyUtilMPT::EColorAssistStrength strength);

  void SetCurrentControllerScheme(EControlScheme scheme);
  bool GetIsSwitchVisorBeamControls(EControlScheme scheme) const;
  void SetIsSwitchVisorBeamControls(EControlScheme scheme, bool on);
  bool GetIsSwapBeamMissile(EControlScheme scheme) const;
  void SetIsSwapBeamMissile(EControlScheme scheme, bool on);
  ECameraControl GetCameraControl(EControlScheme scheme) const;
  void SetCameraControl(EControlScheme scheme, ECameraControl control);
  ECursorLock GetCursorLock(EControlScheme scheme) const;
  void SetCursorLock(EControlScheme scheme, ECursorLock lock);
  ECameraPitchRecenter GetCameraPitchRecenter(EControlScheme scheme) const;
  void SetCameraPitchRecenter(EControlScheme scheme, ECameraPitchRecenter recenter);
  bool GetIsJumpPitch(EControlScheme scheme) const;
  void SetIsJumpPitch(EControlScheme scheme, bool on);
  bool GetIsInvertX(EControlScheme scheme) const;
  void SetIsInvertX(EControlScheme scheme, bool on);
  bool GetIsInvertY(EControlScheme scheme) const;
  void SetIsInvertY(EControlScheme scheme, bool on);
  bool GetIsCursorLockReset(EControlScheme scheme) const;
  void SetIsCursorLockReset(EControlScheme scheme, bool on);
  bool GetIsSwapXY(EControlScheme scheme) const;
  void SetIsSwapXY(EControlScheme scheme, bool on);
  ELegacyMapButton GetLegacyMapButton(EControlScheme scheme) const;
  void SetLegacyMapButton(EControlScheme scheme, ELegacyMapButton button);

  const CVector2f& GetControlSensitivity(EControlScheme scheme, ESensitivityType type) const;
  const CVector2f& GetCameraStickSensitivity(EControlScheme scheme) const;
  const CVector2f& GetCameraGyroSensitivity(EControlScheme scheme) const;
  const CVector2f& GetCursorStickSensitivity(EControlScheme scheme) const;
  const CVector2f& GetCursorGyroSensitivity(EControlScheme scheme) const;
  void SetControlSensitivity(EControlScheme scheme, ESensitivityType type, int axis, float value);
  void SetCameraStickSensitivity(EControlScheme scheme, int axis, float value);
  void SetCameraGyroSensitivity(EControlScheme scheme, int axis, float value);
  void SetCursorStickSensitivity(EControlScheme scheme, int axis, float value);
  void SetCursorGyroSensitivity(EControlScheme scheme, int axis, float value);
  float GetSpringBallSensitivity(EControlScheme scheme) const;
  void SetSpringBallSensitivity(EControlScheme scheme, float value);
  float GetCameraSpeed() const;

  inline int GetSfxVolume() const { return mSfxVolume; }
  inline int GetMusicVolume() const { return mMusicVolume; }
  inline ENarrationMode GetNarrationMode() const { return mNarrationMode; }
  inline ESubtitleMode GetSubtitleMode() const { return mSubtitleMode; }
  inline int GetHudAlpha() const { return mHudAlpha; }
  inline bool GetIsHelmetOn() const { return mIsHelmetOn; }
  inline bool GetIsHudLag() const { return mIsHudLag; }
  inline bool GetIsRedundantHintSystem() const { return mIsRedundantHintSystem; }
  inline bool GetIsExtrasAlertsOn() const { return mIsExtrasAlertsOn; }
  inline bool GetIsEnglishHud() const { return mIsEnglishHud; }
  inline CTrilogyUtilMPT::EColorAssistMode GetColorAssistMode() const { return mColorAssistMode; }
  inline CTrilogyUtilMPT::EColorAssistStrength GetColorAssistStrength() const {
    return mColorAssistStrength;
  }
  inline EControlScheme GetCurrentControllerScheme() const { return mControlScheme; }

private:
  friend struct SGameOptionsMP1Check;
  typedef rstl::bit_vector< rstl::vector< uint > > TSchemeBits;
  typedef rstl::reserved_vector< CVector2f, kCS_Max > TSensitivities;

  rstl::reserved_vector< NGalleryItemsMP1::EGalleryItemState, NGalleryItemsMP1::kGI_Max >
      mGalleryItems;
  int mSfxVolume;   // in percent
  int mMusicVolume; // in percent
  ENarrationMode mNarrationMode;
  ESubtitleMode mSubtitleMode;
  int mHudAlpha; // up to 255
  bool mIsHelmetOn;
  bool mIsHudLag;
  bool mIsRedundantHintSystem;
  bool mIsExtrasAlertsOn;
  bool mIsEnglishHud;
  CTrilogyUtilMPT::EColorAssistMode mColorAssistMode;
  CTrilogyUtilMPT::EColorAssistStrength mColorAssistStrength;
  EControlScheme mControlScheme;
  TSchemeBits mIsSwitchVisorBeamControls;
  bool mIsSwapBeamMissile;
  ECameraControl mCameraControl;
  rstl::reserved_vector< ECursorLock, kCS_Max > mCursorLocks;
  rstl::reserved_vector< ECameraPitchRecenter, kCS_Max > mCameraPitchRecenters;
  TSchemeBits mIsJumpPitch;
  TSchemeBits mIsInvertX;
  TSchemeBits mIsInvertY;
  bool mIsCursorLockReset;
  bool mIsSwapXY;
  ELegacyMapButton mLegacyMapButton;
  TSensitivities mCameraStickSensitivities;
  TSensitivities mCameraGyroSensitivities;
  TSensitivities mCursorStickSensitivities;
  TSensitivities mCursorGyroSensitivities;
  rstl::reserved_vector< float, kCS_Max > mSpringBallSensitivities;
  bool mRestoreDisplayDefaults;
  bool mRestoreSoundDefaults;
  bool mRestoreControlDefaults;
  bool mChanged; // since the game's own options were told
};
CHECK_SIZEOF(CGameOptionsMP1, 0x260);
