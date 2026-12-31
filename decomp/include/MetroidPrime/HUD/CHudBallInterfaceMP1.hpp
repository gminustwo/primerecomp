#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CGuiCamera;
class CGuiFrame;
class CGuiModel;
class CGuiTextPane;
class CGuiWidget;

// The bombs, while Samus is a ball.
class CHudBallInterfaceMP1 {
public:
  CHudBallInterfaceMP1(CGuiFrame& frame, int powerBombs, int powerBombCapacity, int bombs,
                       bool hasBombs, bool hasPowerBombs);

  void Set(int powerBombs, int powerBombCapacity, int bombs, bool hasBombs, bool hasPowerBombs,
           bool init);
  void ApplyHudOptions();
  void UpdatePowerBombReadoutColors();
  void SetBallModeFactor(float factor);
  void Update(float dt);

private:
  static const int kMaxBombs = 3;

  CGuiCamera* mCamera;
  CGuiWidget* mBombStuff;
  CGuiWidget* mBombDeco;
  CGuiModel* mPowerBombIcon;
  CGuiTextPane* mPowerBombDigits;
  CGuiWidget* mPivot;
  CGuiWidget* mNonFunctional;
  rstl::reserved_vector< CGuiWidget*, kMaxBombs > mBombsFilled;
  rstl::reserved_vector< CGuiWidget*, kMaxBombs > mBombsEmpty;
  CVector3f mCameraPos;
  int mPowerBombs;
  int mPowerBombCapacity;
  int mBombs;
  bool mHasPowerBombs;
};
CHECK_SIZEOF(CHudBallInterfaceMP1, 0x98);
