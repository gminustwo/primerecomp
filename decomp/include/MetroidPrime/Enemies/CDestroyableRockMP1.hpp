#pragma once
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "types.h"

// A rock of Thardus's, or of what it throws.
class CDestroyableRockMP1 : public CAiMP1 {
public:
  enum EOnThardus { kOT_Yes, kOT_No }; // the values' names are guesses

  CDestroyableRockMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                      const CModelDataMP1& modelData, float mass, const CHealthInfoMP1& health,
                      const CDamageVulnerabilityMP1& vulnerability,
                      const CMaterialListMP1& material, CObjectId stateMachine,
                      const CActorParametersMP1& params, const CModelDataMP1& phazonModel,
                      EOnThardus onThardus, rstl::string joint);
  ~CDestroyableRockMP1() override = default;

  void* TypesMatch(int type) const override;
  void PreThink(float dt, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void Render(const CStateManager& mgr) const override;
  bool CanRenderUnsorted(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void KnockBack(const CVector3f& backVec, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  void TakeDamage(const CVector3f& direction, float magnitude) override;

  void UsePhazonModel(CStateManager& mgr);

  // The game inlines these.
  inline void Set_x538(bool value) { x538_ = value; }
  inline void SetRockThermalHeat(float heat) { mRockThermalHeat = heat; }
  inline bool IsUsingPhazonModel() const { return mUsePhazonModel; }
  inline float GetDamageTime() const { return mDamageTime; }

private:
  rstl::optional_object< CModelDataMP1 > mPhazonModel;
  float mDamageTime;
  float x510_;
  float mRockThermalHeat;
  CColor4f mDamageColor;
  bool mCold;
  bool mUsePhazonModel;
  CHealthInfoMP1 mRockHealthInfo;
  bool x538_;
  bool mOnThardus;
  CStringHashedCase mJoint;

  friend struct SDestroyableRockMP1Layout;
};
CHECK_SIZEOF(CDestroyableRockMP1, 0x580);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SDestroyableRockMP1Layout {
  CHECK_OFFSETOF(CDestroyableRockMP1, mPhazonModel, 0x440);
  CHECK_OFFSETOF(CDestroyableRockMP1, mRockThermalHeat, 0x514);
  CHECK_OFFSETOF(CDestroyableRockMP1, x538_, 0x538);
  CHECK_OFFSETOF(CDestroyableRockMP1, mJoint, 0x540);
};
#pragma clang diagnostic pop
