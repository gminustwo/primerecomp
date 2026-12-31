#pragma once

#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CGuiCamera;
class CGuiWidgetDrawParms;

// The frame's camera, for what is drawn later.
class CGuiWidgetCameraParams {
public:
  CGuiWidgetCameraParams(const CGuiWidgetDrawParms& parms, const CGuiCamera& camera,
                         const CVector2f& depthRange);

  const SProjectionState& GetProjectionState() const;
  const CVector3f& GetCameraPosition() const;
  const CVector3f& GetCameraDirection() const;
  const CVector2f& GetDepthRange() const;

private:
  SProjectionState mProjection;
  CVector3f mPosition;
  CVector3f mDirection;
  CVector2f mDepthRange;
};
CHECK_SIZEOF(CGuiWidgetCameraParams, 0x44);
