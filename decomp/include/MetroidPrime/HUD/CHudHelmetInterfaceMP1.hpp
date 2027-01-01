#pragma once

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CGuiCamera;
class CGuiFrame;
class CGuiWidget;

// The helmet around everything, with its light.
class CHudHelmetInterfaceMP1 {
public:
  CHudHelmetInterfaceMP1(CGuiFrame& frame);

  void SetIsVisibleDebug(bool helmet, bool glow);
  void UpdateVisibility();
  void SetIsVisibleGame(bool helmet, bool glow);
  void ApplyHudOptions();
  void SetCameraDebugOptions(float fov, float y, float z);
  void SetFlashMagnitude(float magnitude);
  void SetOrientation(const CMatrix3f& orientation);
  void SetOffset(const CVector3f& offset);
  void Update(float dt);

private:
  CMatrix3f mOrientation;
  CVector3f mPivotPosition;
  CVector3f mOffset;
  bool mHelmetVisibleDebug : 1;
  bool mHelmetVisibleGame : 1;
  bool mGlowVisibleDebug : 1;
  bool mGlowVisibleGame : 1;
  bool mMoved : 1;
  CGuiCamera* mCamera;
  CGuiWidget* mPivot;
  CGuiWidget* mHelmet;
  CGuiWidget* mGlow;
  CGuiWidget* mHelmetLight;
};
CHECK_SIZEOF(CHudHelmetInterfaceMP1, 0x68);
