#pragma once
#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollidableSphereMP1.hpp"
#include "Collision/CCollisionTriangle.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CWallCrawlerMP1 : public CPatternedMP1 {
public:
  enum EType {
    kWT_Parasite = 0,
    kWT_Oculus = 1,
    kWT_Geemer = 2,
    kWT_IceZoomer = 3,
    kWT_Seedling = 4,
  };

  CWallCrawlerMP1(EPatternedAIMP1 chr, EFlavorType flavorType, const CEntityInfoMP1& info,
                  const CTransform4f& xf, const CModelDataMP1& mData,
                  const CPatternedInfoMP1& pInfo, EMovementType moveType, EColliderType colType,
                  CBodyStateInfoMP1::EBodyType bodyType, const CActorParametersMP1& actParms,
                  CKnockBackMgrMP1::ECreatureSize kbVariant, float collisionCloseMargin,
                  float alignAngVel, float advanceWpRadius, float playerObstructionMinDist,
                  EType walkerType, bool disableMove, float touchScale, float surfaceOffset);
  ~CWallCrawlerMP1() override = default;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  rstl::ncrc_ptr< CCollidableObject > GetCollisionPrimitive() const override;

  static CVector3f ProjectPointToPlane(const CVector3f& point, const CVector3f& planePoint,
                                       const CVector3f& normal);
  static CVector3f ProjectVectorToPlane(const CVector3f& vec, const CVector3f& planeDir);
  static bool PointOnSurface(const CCollisionTriangle& surface, const CVector3f& point);
  void AlignToPlane(CStateManager& mgr, const CUnitVector3f& p2, float p3);
  void AlignToFloor(CStateManager& mgr, float radius, const CVector3f& newPos, float dt);
  void UpdateWPDestination(CStateManager& mgr);

  inline const CCollidableSphere& GetColSphere() const {
    return static_cast< const CCollidableSphere& >(*mColSphere);
  }

protected:
  CCollisionTriangle mAlignSurface; // what it is on
  CPlane mAlignPlane;               // and its plane
  rstl::ncrc_ptr< CCollidableObject > mColSphere;
  float mCollisionCloseMargin;
  float mAlignAngVel;
  float mTumbleAngle;
  float mPatrolPauseRemTime;
  float mAdvanceWpRadius;
  float mPlayerObstructionMinDist;
  float mBendingHackWeight;
  int mBendingHackAnim;
  EType mWalkerType;
  short mThinkCounter;
  bool mAlignToFloor : 1;
  bool mHasAlignSurface : 1;
  bool mPlayerObstructed : 1;
  bool mDisableMove : 1;
  bool mAddBendingWeight : 1;
  bool mApplyBendingHack : 1;
  float mTouchScale;    // new; both names are guesses
  float mSurfaceOffset; // new: how far from what it is on

  friend struct SWallCrawlerMP1Layout;
};

CHECK_SIZEOF(CWallCrawlerMP1, 0x880);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SWallCrawlerMP1Layout {};
#pragma clang diagnostic pop
