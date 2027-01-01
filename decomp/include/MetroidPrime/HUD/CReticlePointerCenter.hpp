#pragma once

#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The middle of the area in which the pointer doesn't turn the view, and how far away from it the
// pointer is.
class CReticlePointerCenter : public NGuiReticlesMP1::CReticle {
public:
  CReticlePointerCenter();
  void Touch(IObjectStore& store, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data) override;
  void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
            const NGuiReticlesMP1::SUpdateData& data) const override;

private:
  typedef rstl::reserved_vector< NGuiReticlesMP1::SModelData, 1 > TMeters;

  NGuiReticlesMP1::SModelData mCenter;
  TMeters mHorizontalMeters;
  TMeters mVerticalMeters;
  float mBlinkTime;
  float mOutsideTime;
  bool mBlinking;
};
CHECK_SIZEOF(CReticlePointerCenter, 0x168);
