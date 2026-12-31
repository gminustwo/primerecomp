#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/HUD/NHudMP1.hpp"
#include "types.h"

class CAuiEnergyBarT01;
class CGuiFrame;
class CGuiModel;
class CGuiTextPane;
class CGuiWidget;

// The bar that shows how near something harmful is.
class CHudThreatInterfaceGenericMP1 {
public:
  enum EThreatWarning { kTW_None, kTW_Proximity, kTW_Damage }; // the names are guesses

  CHudThreatInterfaceGenericMP1(CGuiFrame& frame, float distance, NHudMP1::EHud hud);
  ~CHudThreatInterfaceGenericMP1();

  void SetThreatDistance(float distance);
  void SetIsVisibleDebug(bool visible);
  void UpdateVisibility();
  void SetIsVisibleGame(bool visible);
  void Update(float dt);
  const char* BuildWarningStringId(EThreatWarning warning) const;
  void ReinitializeStrings();

private:
  NHudMP1::EHud mHud;
  float mDamagePulseTimer;
  float mDamagePulse;
  float mThreatDistance;
  float mArrowTimer; // above 0 while it comes nearer, below 0 while it goes away
  CTransform4f mThreatIconXf;
  float mWarningAlpha;
  EThreatWarning mThreatWarning;
  float mWarningColorLerp;
  bool mIsVisibleDebug : 1;
  bool mIsVisibleGame : 1;
  bool mHasArrows : 1;
  bool mIconMoves : 1; // along the bar
  CGuiWidget* mBaseWidget;
  CGuiWidget* mThreatIcon;
  CGuiModel* mArrowUp;
  CGuiModel* mArrowDown;
  CGuiTextPane* mWarning;
  CAuiEnergyBarT01* mThreatBar;
  CGuiTextPane* mThreatDigits;
};
CHECK_SIZEOF(CHudThreatInterfaceGenericMP1, 0x90);
