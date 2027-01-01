#pragma once

#include "GuiSys/NGuiMapFormat.hpp"
#include "types.h"

class CAutoMapControllerMP1;
class CFinalInput;
class CGuiCamera;
class CStateManager;

// One way to show the map: the corner of the head-up display, or the whole screen.
class IMapMP1 {
public:
  virtual ~IMapMP1() {}
  virtual void Init(const CStateManager& mgr, const CAutoMapControllerMP1& controller, const CGuiCamera& camera) = 0;
  virtual void BuildRenderState() = 0;
  virtual void Update(const CStateManager& mgr, const CAutoMapControllerMP1& controller, const CGuiCamera& camera,
                      float dt, bool wholeScreen, NGuiMapFormat::CMapRenderState& out) = 0;
  virtual void ProcessInput(const CStateManager& mgr, CAutoMapControllerMP1& controller, const CFinalInput& input) = 0;
  virtual void TransitionFrom(const CGuiCamera& camera, NGuiMapFormat::EState state,
                              const NGuiMapFormat::CMapRenderState& from, float t,
                              NGuiMapFormat::CMapRenderState& out) = 0;
  virtual float GetTransitionTime(const IMapMP1& from) const = 0;
  virtual NGuiMapFormat::EState GetState() const = 0;
  virtual const NGuiMapFormat::CMapRenderState& GetRenderState() const = 0;
  virtual NGuiMapFormat::CMapRenderState& RenderState() = 0;
};
