#include "GuiSys/CGuiCamera.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CGuiWidget* CGuiCamera::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CGuiCamera(in, frame);
}

void CGuiCamera::PutTo_Perspective(COutputStream& out, float fov, float aspect) {
  out.WriteInt32(kProjection_Perspective);
  out.WriteReal32(fov);
  out.WriteReal32(aspect);
}

void CGuiCamera::PutTo_Orthogonal(COutputStream& out, float left, float right, float top,
                                  float bottom) {
  out.WriteInt32(kProjection_Orthographic);
  out.WriteReal32(left);
  out.WriteReal32(right);
  out.WriteReal32(top);
  out.WriteReal32(bottom);
}

CGuiCamera::CGuiCamera(CInputStream& in, CGuiFrame* frame)
: CGuiWidget(in, frame)
, mProjection(static_cast< EProjection >(in.ReadInt32()))
, mOrthographic() {
  switch (mProjection) {
  case kProjection_Perspective:
    mPerspective.mFov = in.Get< float >();
    mPerspective.mAspect = in.Get< float >();
    mPerspective.mNear = 1.f;
    mPerspective.mFar = 4096.f;
    break;
  case kProjection_Orthographic:
    mOrthographic.mLeft = in.Get< float >();
    mOrthographic.mRight = in.Get< float >();
    mOrthographic.mTop = in.Get< float >();
    mOrthographic.mBottom = in.Get< float >();
    mOrthographic.mNear = 1.f;
    mOrthographic.mFar = 4096.f;
    break;
  }
  frame->SetFrameCamera(this);
}

CGuiCamera::~CGuiCamera() {}

void CGuiCamera::Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
                      const CGuiWidgetDrawParms& parms) const {
  if (frame.GetSceneNodeProxy() == nullptr) {
    return;
  }
  const CMatrix4f projection = CGraphicsMath::BuildProjectionMatrix(GetProjectionState());
  const CVector3f position = GetWorldPosition() + parms.GetCameraOffset();
  const CVector3f target = position - GetWorldTransform().GetColumn(2);
  frame.GetSceneNodeProxy()->QueueCamera(state, projection, position, target);
}

SProjectionState CGuiCamera::GetProjectionState() const {
  switch (mProjection) {
  case kProjection_Perspective:
    return SProjectionState::BuildPerspective(CAbsAngle::FromDegrees(mPerspective.mFov),
                                              mPerspective.mAspect, mPerspective.mNear,
                                              mPerspective.mFar);
  case kProjection_Orthographic:
    return SProjectionState::BuildOrthographic(mOrthographic.mLeft, mOrthographic.mRight,
                                               mOrthographic.mBottom, mOrthographic.mTop,
                                               mOrthographic.mNear, mOrthographic.mFar);
  }
  return SProjectionState();
}

CVector3f CGuiCamera::ConvertToScreenSpace(const CVector3f& point) const {
  const CVector3f rotated = RotateTranslateW2O(point);
  if (rotated.GetZ() == 0.f && rotated.GetX() == 0.f && rotated.GetY() == 0.f) {
    return CVector3f(-1.f, -1.f, 1.f);
  }
  return CGraphicsMath::BuildProjectionMatrix(GetProjectionState()).MultiplyOneOverW(rotated);
}

CTransform4f CGuiCamera::GetViewToWorldTransform() const {
  const CVector3f position = GetWorldPosition();
  return CTransform4f::LookAt(position, position - GetWorldTransform().GetColumn(2),
                              CVector3f::skUpVector, 1.9073486e-06f);
}

CGuiWidget::EWidgetType CGuiCamera::GetWidgetType() const { return kWT_Camera; }
