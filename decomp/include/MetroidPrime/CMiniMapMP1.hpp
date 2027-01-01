#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/IMapMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The map in the corner of the head-up display.
class CMiniMapMP1 : public IMapMP1 {
public:
  CMiniMapMP1();
  ~CMiniMapMP1() override;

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

  void SetMapWindow(const rstl::vector< CVector3f >& corners);

private:
  void UpdateAreaOfInterest(const CAutoMapControllerMP1& controller);

  NGuiMapFormat::EState mState;
  NGuiMapFormat::CMapRenderState mRenderState;
  rstl::optional_object< rstl::vector< CVector3f > > mMapWindow;
  CObjectId mAreaOfInterest;
  CVector3f mPointOfInterest;
  CVector3f mLastPointOfInterest;
  NGuiMapFormat::CInterpolator mPointInterpolator;
};
CHECK_SIZEOF(CMiniMapMP1, 0x130);
