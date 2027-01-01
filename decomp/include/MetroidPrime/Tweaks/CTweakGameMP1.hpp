#pragma once

#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/string.hpp"

struct SLdrTwk_Game_MP1Typedef;

class CTweakGameMP1 : public ITweakObjectMP1, public TOneStatic< CTweakGameMP1 > {
public:
  CTweakGameMP1(const SLdrTwk_Game_MP1Typedef& from);

  inline const rstl::string& GetDefaultRoom() const { return mDefaultRoom; }
  inline bool GetSplashScreensDisabled() const { return mSplashScreensDisabled; }
  inline float GetFirstPersonFOV() const { return mFov; }
  inline bool Get_x84() const { return x84_; }
  inline float GetPressStartDelay() const { return mPressStartDelay; }
  inline float GetWavecapIntensityNormal() const { return mWavecapIntensityNormal; }
  inline float GetWavecapIntensityPoison() const { return mWavecapIntensityPoison; }
  inline float GetWavecapIntensityLava() const { return mWavecapIntensityLava; }
  inline float GetRippleIntensityNormal() const { return mRippleIntensityNormal; }
  inline float GetRippleIntensityPoison() const { return mRippleIntensityPoison; }
  inline float GetRippleIntensityLava() const { return mRippleIntensityLava; }
  inline float GetFluidEnvBumpScale() const { return mFluidEnvBumpScale; }
  inline float GetWaterFogDistanceBase() const { return mWaterFogDistanceBase; }
  inline float GetWaterFogDistanceRange() const { return mWaterFogDistanceRange; }
  inline float GetGravityWaterFogDistanceBase() const { return mGravityWaterFogDistanceBase; }
  inline float GetGravityWaterFogDistanceRange() const { return mGravityWaterFogDistanceRange; }
  inline float GetHardModeDamageMultiplier() const { return mHardmodeDamageMult; }
  inline float GetHardModeWeaponMultiplier() const { return mHardmodeWeaponMult; }
  inline float GetCasualModeDamageMultiplier() const { return mCasualModeDamageMult; }
  inline float GetCasualModeWeaponMultiplier() const { return mCasualModeWeaponMult; }

  rstl::string mWorldPrefix;
  rstl::string mDefaultRoom;
  float mFov;
  bool mUnknown1;
  bool mUnknown2;
  bool mUnknown3;
  bool mSplashScreensDisabled;
  float mUnknown5;
  float mPressStartDelay;
  float mWavecapIntensityNormal;
  float mWavecapIntensityPoison;
  float mWavecapIntensityLava;
  float mRippleIntensityNormal;
  float mRippleIntensityPoison;
  float mRippleIntensityLava;
  float mFluidEnvBumpScale;
  float mWaterFogDistanceBase;
  float mWaterFogDistanceRange;
  float mGravityWaterFogDistanceBase;
  float mGravityWaterFogDistanceRange;
  float mHardmodeDamageMult;
  float mHardmodeWeaponMult;
  float mCasualModeDamageMult; // names from how the game state uses them
  float mCasualModeWeaponMult;
  bool x84_;
};

CHECK_OFFSETOF(CTweakGameMP1, mUnknown2, 0x3d);
CHECK_OFFSETOF(CTweakGameMP1, mPressStartDelay, 0x44);
CHECK_OFFSETOF(CTweakGameMP1, mRippleIntensityNormal, 0x54);
CHECK_OFFSETOF(CTweakGameMP1, mWaterFogDistanceBase, 0x64);
CHECK_OFFSETOF(CTweakGameMP1, mHardmodeDamageMult, 0x74);
CHECK_OFFSETOF(CTweakGameMP1, x84_, 0x84);
CHECK_SIZEOF(CTweakGameMP1, 0x88);

extern CTweakGameMP1* gpTweakGame;
