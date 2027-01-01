#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Closes around what the player has locked on to.
class CReticleOrbitLock : public NGuiReticlesMP1::CReticle {
public:
  struct SOrbitLockTargetData {
    SOrbitLockTargetData();
    void Update(const CStateManager& mgr, const NGuiReticlesMP1::SUpdateData& data, float dt);

    TUniqueId mTarget;
    CVector3f mPosition;
    float x10_; // runs down, slower while the player isn't a ball
    float mTime;
    float x18_;
    float mStartAngle; // in degrees
    CRelAngle mAngle;
    float x24_;
    bool x28_0_ : 1;
    bool mHasTarget : 1;
    bool mShouldRender : 1;
    bool x28_3_ : 1; // never set
  };

  CReticleOrbitLock();
  void Touch(IObjectStore& store, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data) override;
  void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
            const NGuiReticlesMP1::SUpdateData& data) const override;

private:
  void UpdateOrbitLock(float dt, const CStateManager& mgr,
                       const NGuiReticlesMP1::SUpdateData& data);

  rstl::vector< CTransform4f > mRotations;
  NGuiReticlesMP1::SModelData mArm;
  NGuiReticlesMP1::SModelData mBase;
  NGuiReticlesMP1::SModelData mBrackets;
  NGuiReticlesMP1::SModelData mTech;
  SOrbitLockTargetData mTarget;
};
CHECK_SIZEOF(CReticleOrbitLock::SOrbitLockTargetData, 0x2c);
CHECK_SIZEOF(CReticleOrbitLock, 0x1f0);
