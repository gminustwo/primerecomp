#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Where the arm cannon aims.
class CReticleCombatAiming : public NGuiReticlesMP1::CReticle {
public:
  CReticleCombatAiming();
  void Touch(IObjectStore& store, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data) override;
  void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
            const NGuiReticlesMP1::SUpdateData& data) const override;

private:
  NGuiReticlesMP1::SModelData mCenter;
  NGuiReticlesMP1::SModelData mArm;
  float mScale;
  float mOnTarget; // from 0 to 1, how far it has the colors for an enemy
  rstl::vector< CTransform4f > mRotations;
};
CHECK_SIZEOF(CReticleCombatAiming, 0xf8);
