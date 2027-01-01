#pragma once

#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "types.h"

// The cross in the middle while the player aims freely.
class CReticleCrosshair : public NGuiReticlesMP1::CReticle {
public:
  CReticleCrosshair();
  ~CReticleCrosshair() override;
  void Touch(IObjectStore& store, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data) override;
  void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
            const NGuiReticlesMP1::SUpdateData& data) const override;

private:
  NGuiReticlesMP1::SModelData mModel;
};
CHECK_SIZEOF(CReticleCrosshair, 0x78);
