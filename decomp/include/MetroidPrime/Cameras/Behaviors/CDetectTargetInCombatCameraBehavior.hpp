#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "rstl/optional_object.hpp"

class CVector3f;
struct SLdrDetectTargetInCombatBehaviorData;

class CDetectTargetInCombatCameraBehavior : public CCameraBehavior {
public:
  CDetectTargetInCombatCameraBehavior(const SLdrDetectTargetInCombatBehaviorData& data);
  ~CDetectTargetInCombatCameraBehavior() override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

  // The game inlines these; the names are guesses.
  inline bool HasCenter() const { return mCenter.valid(); }
  inline const CVector3f& GetCenter() const { return *mCenter; }

private:
  bool CheckIsTargetInCombat(const CStateManager& mgr, const TUniqueId& watched,
                             rstl::optional_object< CVector3f >& center) const;

  const SLdrDetectTargetInCombatBehaviorData& mData;
  rstl::optional_object< CVector3f > mCenter; // of the targets
  float mTime; // since there was one
  bool mInCombat;
};
CHECK_SIZEOF(CDetectTargetInCombatCameraBehavior, 0x30);
