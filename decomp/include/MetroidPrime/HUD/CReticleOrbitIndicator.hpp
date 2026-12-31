#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Turns around what the player would lock on to.
class CReticleOrbitIndicator : public NGuiReticlesMP1::CReticle {
public:
  struct SIndicatorTargetData {
    SIndicatorTargetData();
    void Update(const CStateManager& mgr, const NGuiReticlesMP1::SUpdateData& data, float dt);

    TUniqueId mTarget;
    CVector3f mStartPosition;
    CVector3f mPosition;
    CVector3f mTargetPosition;
    float mMoveTime;
    float x2c_;
    bool mMoving : 1;
    bool mVisible : 1;
  };

  CReticleOrbitIndicator();
  void Touch(IObjectStore& store, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data) override;
  void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
            const NGuiReticlesMP1::SUpdateData& data) const override;

private:
  void UpdateIndicator(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data);

  rstl::vector< CTransform4f > mRotations;
  NGuiReticlesMP1::SModelData mArm;
  SIndicatorTargetData mTarget;
};
CHECK_SIZEOF(CReticleOrbitIndicator::SIndicatorTargetData, 0x34);
CHECK_SIZEOF(CReticleOrbitIndicator, 0xc0);
