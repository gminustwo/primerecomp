#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/HUD/IHudFreeLookInterfaceMP1.hpp"

class CGuiFrame;
class CGuiModel;
class CGuiWidget;

class CHudFreeLookInterfaceXRayMP1 : public IHudFreeLookInterfaceMP1 {
public:
  CHudFreeLookInterfaceXRayMP1(CGuiFrame& frame, bool freeLook, bool controlHeld, bool lockedOn);

  void SetFreeLookState(bool freeLook, bool controlHeld, bool lockedOn, float angle) override;
  void SetIsVisibleDebug(bool visible) override;
  void SetIsVisibleGame(bool visible) override;
  void Update(float dt) override;

  void UpdateVisibility();

private:
  CVector3f mFreeLookLeftPos;
  CVector3f mFreeLookRightPos;
  float mFreeLookInterp;
  bool mInFreeLook;
  bool mLookControlHeld;
  bool mIsVisibleDebug : 1;
  bool mIsVisibleGame : 1;
  CGuiWidget* mFreeLook;
  CGuiModel* mShield;
  CGuiModel* mFreeLookLeft;
  CGuiModel* mFreeLookRight;
};
CHECK_SIZEOF(CHudFreeLookInterfaceXRayMP1, 0x48);
