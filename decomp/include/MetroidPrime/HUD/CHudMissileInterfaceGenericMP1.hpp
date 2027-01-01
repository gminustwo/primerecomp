#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/HUD/NHudMP1.hpp"
#include "types.h"

class CAuiEnergyBarT01;
class CGuiFrame;
class CGuiModel;
class CGuiTextPane;
class CGuiWidget;
class CStateManager;

// The missiles: their bar, how many there are of how many, and the icon that charges.
class CHudMissileInterfaceGenericMP1 {
public:
  enum EMissileWarning { kMW_None, kMW_Low, kMW_Depleted }; // the names are guesses

  CHudMissileInterfaceGenericMP1(CGuiFrame& frame, int capacity, int missiles, float chargeFactor,
                                 bool active, NHudMP1::EHud hud, const CStateManager& mgr);
  ~CHudMissileInterfaceGenericMP1();

  void SetNumMissiles(int missiles, const CStateManager& mgr);
  EMissileWarning GetDesiredMissileWarning() const;
  void SetMissileCapacity(int capacity);
  void SetChargeBeamFactor(float factor);
  void SetIsMissilesActive(bool active);
  void SetIsVisibleDebug(bool visible, const CStateManager& mgr);
  void UpdateVisibility(const CStateManager& mgr);
  void SetIsVisibleGame(bool visible, const CStateManager& mgr);
  void Update(float dt, const CStateManager& mgr);
  const char* BuildWarningStringId(EMissileWarning warning) const;
  void ReinitializeStrings();

  inline CGuiTextPane* GetMissileDigits() const { return mMissileDigits; }

private:
  NHudMP1::EHud mHud;
  int mCapacity;
  int mMissiles;
  float mArrowTimer; // above 0 after there are more, below 0 after there are fewer
  CTransform4f mMissileIconXf;
  float mWarningAlpha;
  EMissileWarning mMissileWarning;
  float mWarningPulse;
  float mChargeBeamFactor;
  float mIconAltDeplete;
  float mIconIncrement;
  bool mMissilesActive : 1;
  bool mIsVisibleDebug : 1;
  bool mIsVisibleGame : 1;
  bool mHasArrows : 1;
  bool mIconMoves : 1; // along the bar
  CGuiWidget* mBaseWidget;
  CGuiTextPane* mMissileDigits;
  CGuiTextPane* mCapacityDigits;
  CAuiEnergyBarT01* mMissileBar;
  CGuiTextPane* mWarning;
  CGuiModel* mArrowUp;
  CGuiModel* mArrowDown;
  CGuiWidget* mMissileIcon;
};
CHECK_SIZEOF(CHudMissileInterfaceGenericMP1, 0xa0);
