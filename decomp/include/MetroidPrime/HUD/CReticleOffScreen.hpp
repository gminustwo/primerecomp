#pragma once

#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "types.h"

// Stands for the pointer while it isn't on the screen.
class CReticleOffScreen : public NGuiReticlesMP1::CReticle {
public:
  CReticleOffScreen();
  ~CReticleOffScreen() override;
  void Touch(IObjectStore& store, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data) override;
  void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
            const NGuiReticlesMP1::SUpdateData& data) const override;

private:
  NGuiReticlesMP1::SModelData mModel;
};
CHECK_SIZEOF(CReticleOffScreen, 0x78);
