#include "GuiSys/CGuiWidgetCameraParams.hpp"

#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"

CGuiWidgetCameraParams::CGuiWidgetCameraParams(const CGuiWidgetDrawParms& parms,
                                               const CGuiCamera& camera,
                                               const CVector2f& depthRange)
: mProjection(camera.GetProjectionState())
, mPosition(camera.GetWorldPosition() + parms.GetCameraOffset())
, mDirection(-camera.GetWorldTransform().GetColumn(2))
, mDepthRange(depthRange) {}

const SProjectionState& CGuiWidgetCameraParams::GetProjectionState() const { return mProjection; }

const CVector3f& CGuiWidgetCameraParams::GetCameraPosition() const { return mPosition; }

const CVector3f& CGuiWidgetCameraParams::GetCameraDirection() const { return mDirection; }

const CVector2f& CGuiWidgetCameraParams::GetDepthRange() const { return mDepthRange; }
