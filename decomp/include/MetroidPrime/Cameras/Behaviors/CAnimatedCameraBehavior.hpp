#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraBehaviorData.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"

class CAnimatedCameraBehavior : public CCameraBehavior {
public:
  CAnimatedCameraBehavior(const SLdrAnimatedCameraBehaviorData& data);
  ~CAnimatedCameraBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;
  void AfterUpdate(CStateManager& mgr, float dt, const CGameCamera& camera) override;
  void Cleanup(CStateManager& mgr, const CGameCamera& camera) override;
  // False unless the camera ends with the animation.
  bool TryGetRemainingTime(float& time) const;

  // The game inlines this; the name is a guess.
  inline const rstl::string& GetAnimName() const { return mData.x18_; }

private:
  void SetupCinematicActors(CStateManager& mgr, const CGameCamera& camera);

  const SLdrAnimatedCameraBehaviorData& mData;
  rstl::intrusive_ptr< NGame::SObjectInfo > mObjectInfo; // where the character is, seen from mOrigin
  rstl::ncrc_ptr< CChar > mCharacter;                    // the animation is its
  CTransform4f mOrigin;                                  // the area's, or the camera hint's
  bool mStarted; // the actors haven't been put in their places since
  int mWorldRootNode;
  int mRootNode;
  int mFovValue;
};
CHECK_SIZEOF(CAnimatedCameraBehavior, 0x70);
