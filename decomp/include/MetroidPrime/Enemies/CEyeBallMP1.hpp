#pragma once
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CBoneTrackingMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "types.h"

class CPlasmaProjectileMP1;

class CEyeBallMP1 : public CPatternedMP1 {
public:
  CEyeBallMP1(CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info, const CTransform4f& xf,
              const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo, float attackDelay,
              float attackStartTime, CObjectId wpscId, const CDamageInfoMP1& dInfo,
              CObjectId beamContactFxId, CObjectId beamPulseFxId, CObjectId beamTextureId,
              CObjectId beamGlowTextureId, CObjectId electricBeamId, const rstl::string& anim0,
              const rstl::string& anim1, const rstl::string& anim2, const rstl::string& anim3,
              CObjectId beamSfx, bool attackDisabled, const CActorParametersMP1& actParams);
  ~CEyeBallMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  void Touch(CActorMP1& p1, CStateManager& mgr) override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType event,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void Active(CStateManager& mgr, EStateMsg msg, float arg) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flinch(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float p2) override;
  bool ShouldFire(CStateManager& mgr, float arg) override;

  void CreateBeam(CStateManager& mgr);
  void TurnLaserOn(CStateManager& mgr, const CTransform4f& xf);
  void TurnLaserOff(CStateManager& mgr);
  void UpdateCycleAnimations(float dt);
  void TryFlinch(CStateManager& mgr, int arg);

private:
  float GetAttackDelay() const { return mAttackDelay; }
  float GetAttackStartTime() const { return mAttackStartTime; }

  float mAttackDelay;
  float mAttackStartTime;
  CBoneTrackingMP1 mBoneTracking;
  CVector3f mTargetPosition;
  CProjectileInfoMP1 mProjectileInfo;
  CObjectId mBeamContactFxId;
  CObjectId mBeamPulseFxId;
  CObjectId mBeamTextureId;
  CObjectId mBeamGlowTextureId;
  CObjectId mElectricBeamId;
  TUniqueId mProjectileId;
  int mCurrentAnim;
  CStringHashedCase mAnims[4];
  CObjectId mBeamSfxId;
  CAudioHandle mBeamSfx;
  bool mCanAttack : 1;
  bool mPlayerInRange : 1;
  bool mAlert : 1;
  bool mAttackDisabled : 1;
  bool mFiringBeam : 1;

  static const char* skEyeLocator;

  friend struct SEyeBallMP1Layout;
};
CHECK_SIZEOF(CEyeBallMP1, 0x980);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SEyeBallMP1Layout {
  CHECK_OFFSETOF(CEyeBallMP1, mBoneTracking, 0x7f8);
  CHECK_OFFSETOF(CEyeBallMP1, mProjectileId, 0x8d8);
  CHECK_OFFSETOF(CEyeBallMP1, mBeamSfx, 0x970);
};
#pragma clang diagnostic pop
