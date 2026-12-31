#pragma once

#include "MetroidPrime/HUD/NHudMP1.hpp"
#include "types.h"

class CAuiEnergyBarT01;
class CAuiMeter;
class CColor4f;
class CGuiFrame;
class CGuiTextPane;
class CGuiWidget;

// The energy bar with its tanks and digits.
class CHudEnergyInterfaceGenericMP1 {
public:
  CHudEnergyInterfaceGenericMP1(CGuiFrame& frame, float energy, int totalTanks, int filledTanks,
                                bool energyLow, NHudMP1::EHud hud);
  ~CHudEnergyInterfaceGenericMP1();

  void SetWarningOffsetEnabled(bool enabled);
  void SetWarningBaseAlpha(float alpha);
  void SetCurrEnergy(float energy, bool wrapped, bool instant);
  void SetNumTotalEnergyTanks(int tanks);
  void SetNumFilledEnergyTanks(int tanks);
  void SetFlashMagnitude(float magnitude);
  void SetIsEnergyLow(bool low);
  void SetIsVisibleDebug(bool visible);
  void UpdateVisibility();
  void SetIsVisibleGame(bool visible);
  void Update(float dt, float energyLowPulse, float alpha);
  void ReinitializeStrings();

private:
  friend struct SHudEnergyInterfaceGenericMP1Check;

  void SetTankColors(const CColor4f& filled, const CColor4f& empty);

  NHudMP1::EHud mHud;
  float mWarningBaseAlpha;
  float mWarningAlpha;
  float mFlashMagnitude;
  float mTankEnergy;
  int mTotalEnergyTanks;
  int mFilledEnergyTanks;
  float mShownEnergy; // what the digits say, with the tanks
  bool mIsVisibleDebug : 1;
  bool mIsVisibleGame : 1;
  bool mNeedsUpdate : 1;
  bool mEnergyLow : 1;
  CGuiWidget* mBaseWidget;
  CGuiTextPane* mEnergyDigits;
  CAuiMeter* mEnergyTanks;
  CGuiTextPane* mEnergyWarning; // not in all of the HUDs
  CAuiEnergyBarT01* mEnergyBar;
  CGuiWidget* mBarModel; // not in all of the HUDs
};
CHECK_SIZEOF(CHudEnergyInterfaceGenericMP1, 0x58);
