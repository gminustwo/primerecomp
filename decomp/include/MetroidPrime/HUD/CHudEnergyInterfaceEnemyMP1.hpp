#pragma once

#include "rstl/string.hpp"
#include "types.h"

class CAuiEnergyBarT01;
class CGuiFrame;
class CGuiTextPane;
class CGuiWidget;

// The energy bar of a boss: the old game's CHudBossEnergyInterface.
class CHudEnergyInterfaceEnemyMP1 {
public:
  CHudEnergyInterfaceEnemyMP1(CGuiFrame& frame);
  ~CHudEnergyInterfaceEnemyMP1();

  void SetEnemyEnergyBarParms(bool visible, float energy, float maxEnergy,
                              const rstl::u16string& name, bool followAlpha);
  void SetAlpha(float alpha);
  void Update(float dt, float alpha);

  inline float GetFader() const { return mFader; }

private:
  float mAlpha;
  float mFader;
  float mEnergy;
  float mMaxEnergy;
  bool mVisible : 1;
  bool mFollowsAlpha : 1; // the name is a guess
  CGuiWidget* mBaseWidget;
  CAuiEnergyBarT01* mEnergyBar;
  CGuiTextPane* mName;
};
CHECK_SIZEOF(CHudEnergyInterfaceEnemyMP1, 0x30);
