#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Particles/CDecal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CDecalContextSceneNodeMPTProxy;
class CFrustumPlanes;
class CStateManager;

// The marks that shots leave.
class CDecalManagerMP1 {
public:
  enum EThermalHeat { kTH_Cold, kTH_Hot };

  struct SDecal {
    inline SDecal(const rstl::optional_object< CDecal >& decal, int nextFreeIndex, bool notIce)
    : mDecal(decal)
    , mNextFreeIndex(static_cast< signed char >(nextFreeIndex))
    , mNotIce(notIce)
    , mRenderable(uint(-1)) {}

    rstl::optional_object< CDecal > mDecal;
    signed char mNextFreeIndex;
    bool mNotIce : 1;
    uint mRenderable; // the name is a guess
  };

  CDecalManagerMP1();

  static void Initialize();
  static void ShutDown(CStateManager& mgr);
  static void ClearActiveList(CStateManager& mgr);
  static void Reinitialize(CStateManager& mgr);
  static void AddDecal(const TToken< CDecalDescription >& desc, const CTransform4f& xf,
                       const CVector3f& velocity, EThermalHeat heat, CStateManager& mgr);
  static void Update(float dt, CStateManager& mgr);
  static void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr);

private:
  static void RemoveDecalRenderable(CStateManager& mgr, const uint& renderable);
  static int* RemoveFromActiveList(int* it, int idx);
  static uint AddDecalRenderable(CStateManager& mgr, const CDecal& decal, const CDecalDescription& desc,
                                 const CVector3f& velocity);
  static void UpdateDecalRenderable(CDecalContextSceneNodeMPTProxy* proxy, SDecal& decal);

  static bool mbPoolInitialized;
  static rstl::reserved_vector< SDecal, 64 > mDecalPool;
  static rstl::reserved_vector< int, 64 > mActiveIndexList;
  static int mFreeIndex;
  static float mDeltaTimeSinceLastDecalCreation;
  static int mLastDecalCreatedIndex;
  static CObjectId mLastDecalCreatedAssetId;
};
CHECK_SIZEOF(CDecalManagerMP1::SDecal, 0x1a4);
