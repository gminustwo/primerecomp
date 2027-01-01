#pragma once
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CModelSceneNodeProxyMP1;

class CAtomicAlphaMP1 : public CPatternedMP1 {
public:
  enum { kBombCount = 4 };
  struct SBomb {
    rstl::string mLocatorName;
    pas::ELocomotionType mLocomotionType;
    float mScaleTime;

    SBomb(const rstl::string& name, pas::ELocomotionType loco, float scale)
    : mLocatorName(name)
    , mLocomotionType(loco)
    , mScaleTime(scale) {}
  };

  CAtomicAlphaMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                  const CActorParametersMP1& actParms, const CPatternedInfoMP1& pInfo,
                  CObjectId bombWeapon, const CDamageInfoMP1& bombDamage, float bombDropDelay,
                  CObjectId cmdl, float bombReappearDelay, float bombRappearTime, bool invisible,
                  bool applyBeamAttraction);
  ~CAtomicAlphaMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& p2,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& wMode,
                                                         int attrib) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                    CStateManager& mgr) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Leash(CStateManager& mgr, float arg) override;
  bool AggressionCheck(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  CProjectileInfoMP1* ProjectileInfo() override;

  void CreateBombRenderProxies(int count);

public:
  bool CanDropBomb() const {
    return mBombTime >= mBombDropDelay &&
           mBombLocators[0].mScaleTime > (mBombReappearDelay + mBombRappearTime);
  }

private:
  bool mInRange : 1;
  bool mInvisible : 1;
  bool mApplyBeamAttraction : 1;
  float mBombDropDelay;
  float mBombReappearDelay;
  float mBombRappearTime;
  float mBombTime;
  int mCurBomb;
  CPathFindSearchAdapterMP1 mPathFind;
  CSteeringBehaviorsMP1 mSteeringBehaviors;
  CProjectileInfoMP1 mBombProjectile;
  CObjectId mBombModel;
  rstl::vector< rstl::ncrc_ptr< CModelSceneNodeProxyMP1 > > mBombs;
  rstl::reserved_vector< SBomb, kBombCount > mBombLocators;

  friend struct SAtomicAlphaMP1Layout;
};
CHECK_SIZEOF(CAtomicAlphaMP1, 0xa40);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SAtomicAlphaMP1Layout {};
#pragma clang diagnostic pop
