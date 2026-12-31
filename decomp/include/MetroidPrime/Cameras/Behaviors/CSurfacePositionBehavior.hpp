#pragma once

#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"

class CPathControlGOC;
class ICameraTargetGOC;
struct SLdrSurfacePositionBehaviorData;

class CSurfacePositionBehavior : public CCameraBehavior {
public:
  CSurfacePositionBehavior(const SLdrSurfacePositionBehaviorData& data);
  ~CSurfacePositionBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  CVector3f CalculateTargetOffset(CStateManager& mgr, const CGameCamera& camera,
                                  const ICameraTargetGOC& target,
                                  const CPathControlGOC* path) const;
  CVector2f CalculateNormalizedSurfaceOffset(const CPathControlGOC* path) const;

  const SLdrSurfacePositionBehaviorData& mData;
  rstl::optional_object< CVector3f > mPosition; // where it wants to be
  rstl::single_ptr< CConvergence > mConvergence;
  float mPathLength; // how far along the path the target is
};
CHECK_SIZEOF(CSurfacePositionBehavior, 0x38);
