#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CModelSceneNodeProxyMP1;

class CSeedlingMP1 : public CWallCrawlerMP1 {
public:
  CSeedlingMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
               const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms,
               const CObjectId& needleModel, const CObjectId& weaponId,
               const CDamageInfoMP1& projectileDamage, const CDamageInfoMP1& deathDamage,
               float advanceWpRadius, float alignAngVel, float collisionCloseMargin,
               float playerObstructionMinDist);
  ~CSeedlingMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Active(CStateManager& mgr, EStateMsg msg, float arg) override;
  void ProjectileAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Enraged(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  void MassiveDeath(CStateManager& mgr, CPatternedMP1::EPlaySound playSound) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;
  CProjectileInfoMP1* ProjectileInfo() override;
  void CollisionActorDamaged(CStateManager& mgr, uchar set, CCollisionActorMP1& actor,
                             EScriptObjectMessage msg, TUniqueId sender, float magnitude,
                             const CDamageInfoMP1& info, bool p8) override;

  void CreateSpikeRenderProxies(int p1);
  void SetupCollisionManager(CStateManager& mgr);
  void FireSpikes(CStateManager& mgr);
  void UpdateTouchBounds();

private:
  CPathFindSearchAdapterMP1 mSearchPath;
  uchar mBodySet; // new: the collision set around it
  CObjectId mSpikeModel;
  CProjectileInfoMP1 mProjectileInfo;
  CDamageInfoMP1 mDeathDamage;
  CAABox mModelBounds;
  float mAttackCoolOff;
  TUniqueId mPrevObj;
  bool mRenderOnlyClusterA : 1;
  bool mCurNeedleCluster : 1;
  rstl::vector< rstl::ncrc_ptr< CModelSceneNodeProxyMP1 > > mSpikes; // six on each side

  static const char* const skSpikeLocators[12];

  friend struct SSeedlingMP1Layout;
};
CHECK_SIZEOF(CSeedlingMP1, 0xa80);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SSeedlingMP1Layout {};
#pragma clang diagnostic pop
