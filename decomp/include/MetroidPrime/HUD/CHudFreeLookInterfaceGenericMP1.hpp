#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/HUD/IHudFreeLookInterfaceMP1.hpp"
#include "MetroidPrime/HUD/NHudMP1.hpp"

class CGuiFrame;
class CGuiModel;
class CGuiWidget;

class CHudFreeLookInterfaceGenericMP1 : public IHudFreeLookInterfaceMP1 {
public:
  CHudFreeLookInterfaceGenericMP1(CGuiFrame& frame, NHudMP1::EHud hud, bool freeLook,
                                  bool controlHeld, bool lockedOn);

  void SetFreeLookState(bool freeLook, bool controlHeld, bool lockedOn, float angle) override;
  void SetIsVisibleDebug(bool visible) override;
  void SetIsVisibleGame(bool visible) override;
  void Update(float dt) override;

  void UpdateVisibility();

private:
  NHudMP1::EHud mHud;
  CTransform4f mFreeLookLeftXf;
  CTransform4f mFreeLookRightXf;
  float mFreeLookInterp;
  float mLockOnInterp;
  bool mInFreeLook : 1;
  bool mLookControlHeld : 1;
  bool mLockedOnObj : 1;
  bool mIsVisibleDebug : 1;
  bool mIsVisibleGame : 1;
  CGuiWidget* mLeft;
  CGuiModel* mShieldLeft;
  CGuiModel* mFreeLookLeft;
  CGuiWidget* mRight;
  CGuiModel* mShieldRight;
  CGuiModel* mFreeLookRight;
  CGuiWidget* mOutlines; // not in all of the HUDs
};
CHECK_SIZEOF(CHudFreeLookInterfaceGenericMP1, 0xb0);
