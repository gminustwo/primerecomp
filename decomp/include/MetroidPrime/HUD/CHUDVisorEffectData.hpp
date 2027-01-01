#pragma once

#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Where the HUD's visor is and how it is seen, for the effects in front of it. The names of the fields are guesses.
class CHUDVisorEffectData {
public:
  CHUDVisorEffectData();

  void Initialize(const SProjectionState& projection, const CVector3f& cameraPosition,
                  const CVector3f& visorPosition);
  CVector3f GetHUDVisorEffectScale() const; // half of what is seen at the visor's distance
  const CVector3f& GetHUDVisorPosition() const;
  bool IsValid() const;

private:
  SProjectionState mProjection;
  CVector3f mCameraPosition;
  CVector3f mVisorPosition;
};
CHECK_SIZEOF(CHUDVisorEffectData, 0x3c);
