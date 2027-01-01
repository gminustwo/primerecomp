#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/Enemies/CEPGrenadeLauncherDataMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/SPerformanceHint.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// What the elite pirates' launcher fires: it bounces a few times before it explodes.
class CBouncyGrenadeMP1 : public CPhysicsActorMP1 {
public:
  CBouncyGrenadeMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                    const CActorParametersMP1& params, TUniqueId parentId, float velocity,
                    const CBouncyGrenadeDataMP1& data, float explodePlayerDistance);
  ~CBouncyGrenadeMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  void CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list, CStateManager& mgr) override;

private:
  void Explode(CStateManager& mgr, TUniqueId id);

  // Most names are the GameCube game's.
  NEffectUtils::SExternalDataHelper mParticleData;
  CBouncyGrenadeDataMP1 mData;
  uint mNumBounces; // that are left
  TUniqueId mParentId;
  float mElapsedTime;
  rstl::single_ptr< CElementGen > mElementGenCombat;
  rstl::single_ptr< CElementGen > mElementGenXRay;
  rstl::single_ptr< CElementGen > mElementGenThermal;
  rstl::single_ptr< CElementGen > mElementGenTrail;
  SPerformanceHint mPerformanceHint; // while one of the Omega Pirate's explodes
  float mExplodePlayerDistance;
  CTransform4f mLaunchXf;
  float mLaunchVelocity;
  bool mExploded : 1;
  bool x530_1_ : 1; // after 0.3 seconds; nobody reads it

  friend struct SBouncyGrenadeMP1Layout;
};
CHECK_SIZEOF(CBouncyGrenadeMP1, 0x540);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SBouncyGrenadeMP1Layout {
  CHECK_OFFSETOF(CBouncyGrenadeMP1, mParticleData, 0x3b8);
  CHECK_OFFSETOF(CBouncyGrenadeMP1, mData, 0x3f0);
  CHECK_OFFSETOF(CBouncyGrenadeMP1, mNumBounces, 0x490);
  CHECK_OFFSETOF(CBouncyGrenadeMP1, mElementGenCombat, 0x4a0);
  CHECK_OFFSETOF(CBouncyGrenadeMP1, mPerformanceHint, 0x4c0);
  CHECK_OFFSETOF(CBouncyGrenadeMP1, mLaunchXf, 0x4fc);
};
#pragma clang diagnostic pop
