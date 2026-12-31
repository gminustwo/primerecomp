#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "types.h"

struct SProjectionState;

class CGuiCamera : public CGuiWidget {
public:
  enum EProjection { kProjection_Perspective, kProjection_Orthographic };

  CGuiCamera(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo_Perspective(COutputStream& out, float fov, float aspect);
  static void PutTo_Orthogonal(COutputStream& out, float left, float right, float top,
                               float bottom);

  ~CGuiCamera() override;
  EWidgetType GetWidgetType() const override;
  void Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
            const CGuiWidgetDrawParms& parms) const override;

  SProjectionState GetProjectionState() const;
  CVector3f ConvertToScreenSpace(const CVector3f& point) const;
  CTransform4f GetViewToWorldTransform() const;

  inline float GetFov() const { return mPerspective.mFov; }
  inline void SetFov(float fov) { mPerspective.mFov = fov; }

private:
  struct SPerspective {
    float mFov; // in degrees
    float mAspect;
    float mNear;
    float mFar;
  };
  struct SOrthographic {
    float mLeft;
    float mRight;
    float mTop;
    float mBottom;
    float mNear;
    float mFar;
  };

  EProjection mProjection;
  union {
    SOrthographic mOrthographic;
    SPerspective mPerspective;
  };
};
CHECK_SIZEOF(CGuiCamera, 0x128);
