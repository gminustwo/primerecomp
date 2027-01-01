#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CScriptGrapplePointMP1;

// Marks the grapple points that can be seen.
class CReticleGrapple : public NGuiReticlesMP1::CReticle {
public:
  struct SGrappleInstance {
    SGrappleInstance();

    TUniqueId mId;
    CColor4f mColor;
    CVector3f mPosition;
    float mScale;
    float mVisibility; // from 0 to 1
    bool x28_;
  };

  CReticleGrapple();
  ~CReticleGrapple() override;
  void Touch(IObjectStore& store, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data) override;
  void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
            const NGuiReticlesMP1::SUpdateData& data) const override;

private:
  typedef rstl::reserved_vector< SGrappleInstance, 16 > TInstances;

  void ResetGrappleInstances();
  void AddGrappleInstance(const CStateManager& mgr, const CScriptGrapplePointMP1& point,
                          float selection, float alpha, bool visible, float dt);
  bool FindGrappleInstance(TUniqueId id, SGrappleInstance& instance) const;

  NGuiReticlesMP1::SModelData mModel;
  TInstances mInstances;
  TInstances mLastInstances;
  TUniqueId mSelected;
  TUniqueId mLastSelected;
  float mSelection; // how far it has changed to the selected look
  float mLastSelection;
};
CHECK_SIZEOF(CReticleGrapple::SGrappleInstance, 0x2c);
CHECK_SIZEOF(CReticleGrapple, 0x610);
