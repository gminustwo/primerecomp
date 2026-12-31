#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/CActorModelParticlesMP1.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"
#include "MetroidPrime/CSortedListManagerMP1.hpp"
#include "MetroidPrime/CXRayHintManager.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponMgrMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The larger parts of the game's logic, in one static object. The names of the fields are the
// GameCube game's or guesses.
class CStateManagerContainer : public TOneStatic< CStateManagerContainer > {
public:
  typedef rstl::reserved_vector< TUniqueId, 20 > TRenderList;

  inline CStateManagerContainer() : mCameraManager(kInvalidUniqueId) {}

  CCameraManagerMP1 mCameraManager;
  SLMP1::CSortedListManagerMP1 mSortedListManager;
  CWeaponMgrMP1 mWeaponMgr;
  CFluidPlaneManagerMP1 mFluidPlaneManager;
  CEnvFxManagerMP1 mEnvFxManager;
  CActorModelParticlesMP1 mActorModelParticles;
  CXRayHintManager mXRayHintManager;
  TRenderList x5812c8_;
  TRenderList mRenderFirstSorted;
  TRenderList mRenderLast;
  TRenderList mRenderLastAfterCameraFilters;
};
CHECK_OFFSETOF(CStateManagerContainer, mSortedListManager, 0x5a8);
CHECK_OFFSETOF(CStateManagerContainer, mWeaponMgr, 0x580528);
CHECK_OFFSETOF(CStateManagerContainer, mFluidPlaneManager, 0x580548);
CHECK_OFFSETOF(CStateManagerContainer, mEnvFxManager, 0x580678);
CHECK_OFFSETOF(CStateManagerContainer, mActorModelParticles, 0x580850);
CHECK_OFFSETOF(CStateManagerContainer, mXRayHintManager, 0x580960);
CHECK_OFFSETOF(CStateManagerContainer, mRenderFirstSorted, 0x58131c);
CHECK_SIZEOF(CStateManagerContainer, 5772312);
