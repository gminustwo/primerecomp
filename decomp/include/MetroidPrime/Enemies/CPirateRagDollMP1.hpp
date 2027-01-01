#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CRagDollMP1.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAnimDataMP1;
class CCharSolver;
class CModelDataMP1;
class CSpacePirateMP1;
class CStateManager;
class CTransform4f;

class CPirateRagDollMP1 : public CRagDollMP1 {
public:
  CPirateRagDollMP1(const rstl::intrusive_ptr< CCharSolver >& solver, CStateManager& mgr, CSpacePirateMP1* pirate,
                    CObjectId thudSfx, uint flags);
  ~CPirateRagDollMP1() override;
  void Prime(CStateManager& mgr, const CTransform4f& xf, CModelDataMP1& modelData) override;
  void Update(CStateManager& mgr, float dt, float waterTop) override;
  void PreRender(const CVector3f& pos, CModelDataMP1& modelData) override;

  void RS14_SetConstrainMovementToVerticalAxis(bool constrain);

  inline CVector3f& TorsoImpulse() { return mTorsoImpulse; }

private:
  void AlignSpineToChest(CAnimDataMP1& animData, const CVector3f& up);

  CSpacePirateMP1* mSpacePirate;
  CObjectId mThudSfx;
  float mSfxTimer;
  CVector3f mLastSfxPos;
  CVector3f mTorsoImpulse;
  rstl::reserved_vector< TUniqueId, 4 > mWaypoints;
  rstl::reserved_vector< int, 4 > mWaypointParticles;
  bool mInitSfx : 1;
  bool mOnlyVertical : 1;
  CVector3f mChestPos; // where the three were when only vertical movement was left
  CVector3f mRightHipPos;
  CVector3f mLeftHipPos;
};
CHECK_SIZEOF(CPirateRagDollMP1, 0x100);
