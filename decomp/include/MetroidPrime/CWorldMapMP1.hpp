#pragma once

#include "MetroidPrime/IMapMP1.hpp"
#include "types.h"

// The map of a world on the whole screen.
class CWorldMapMP1 : public IMapMP1 {
public:
  CWorldMapMP1();
  ~CWorldMapMP1() override;

  void Init(const CStateManager& mgr, const CAutoMapControllerMP1& controller, const CGuiCamera& camera) override;
  void BuildRenderState() override;
  void Update(const CStateManager& mgr, const CAutoMapControllerMP1& controller, const CGuiCamera& camera, float dt,
              bool wholeScreen, NGuiMapFormat::CMapRenderState& out) override;
  void ProcessInput(const CStateManager& mgr, CAutoMapControllerMP1& controller, const CFinalInput& input) override;
  void TransitionFrom(const CGuiCamera& camera, NGuiMapFormat::EState state,
                      const NGuiMapFormat::CMapRenderState& from, float t,
                      NGuiMapFormat::CMapRenderState& out) override;
  float GetTransitionTime(const IMapMP1& from) const override;
  NGuiMapFormat::EState GetState() const override;
  const NGuiMapFormat::CMapRenderState& GetRenderState() const override;
  NGuiMapFormat::CMapRenderState& RenderState() override;

private:
  NGuiMapFormat::EState mState;
  NGuiMapFormat::CMapRenderState mRenderState;
};
CHECK_SIZEOF(CWorldMapMP1, 0xe8);
