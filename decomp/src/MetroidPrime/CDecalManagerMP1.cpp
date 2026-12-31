#include "MetroidPrime/CDecalManagerMP1.hpp"

#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/CDecalContextSceneNodeMPT.hpp"
#include "MetroidPrime/CDecalContextSceneNodeMPTProxy.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"

bool CDecalManagerMP1::mbPoolInitialized = false;
rstl::reserved_vector< CDecalManagerMP1::SDecal, 64 > CDecalManagerMP1::mDecalPool;
rstl::reserved_vector< int, 64 > CDecalManagerMP1::mActiveIndexList;
int CDecalManagerMP1::mFreeIndex;
float CDecalManagerMP1::mDeltaTimeSinceLastDecalCreation;
int CDecalManagerMP1::mLastDecalCreatedIndex;
CObjectId CDecalManagerMP1::mLastDecalCreatedAssetId;

CDecalManagerMP1::CDecalManagerMP1() {}

void CDecalManagerMP1::Initialize() {
  if (mbPoolInitialized) {
    return;
  }
  mDecalPool.clear();
  for (int i = 0; i < mDecalPool.capacity(); ++i) {
    mDecalPool.push_back(SDecal(rstl::optional_object< CDecal >(), i - 1, false));
  }
  mFreeIndex = mDecalPool.capacity() - 1;
  mbPoolInitialized = true;
  mDeltaTimeSinceLastDecalCreation = 0.f;
  mLastDecalCreatedIndex = -1;
  mLastDecalCreatedAssetId = CObjectId::Invalid();
}

void CDecalManagerMP1::ShutDown(CStateManager& mgr) {
  ClearActiveList(mgr);
  mDecalPool.clear();
  mbPoolInitialized = false;
}

void CDecalManagerMP1::ClearActiveList(CStateManager& mgr) {
  while (!mActiveIndexList.empty()) {
    const int idx = mActiveIndexList[0];
    RemoveDecalRenderable(mgr, mDecalPool[idx].mRenderable);
    RemoveFromActiveList(mActiveIndexList.begin(), idx);
  }
  mActiveIndexList.clear();
}

void CDecalManagerMP1::Reinitialize(CStateManager& mgr) {
  if (!mbPoolInitialized) {
    Initialize();
  }
  ClearActiveList(mgr);
  for (int i = 0; i < mDecalPool.capacity(); ++i) {
    mDecalPool[i] = SDecal(rstl::optional_object< CDecal >(), i - 1, false);
  }
  mFreeIndex = mDecalPool.capacity() - 1;
}

void CDecalManagerMP1::AddDecal(const TToken< CDecalDescription >& desc, const CTransform4f& xf,
                                const CVector3f& velocity, EThermalHeat heat, CStateManager& mgr) {
  const CObjectId assetId = desc.GetObjectTag().GetId();
  if (mLastDecalCreatedIndex != -1 && mDeltaTimeSinceLastDecalCreation < 3.f &&
      mLastDecalCreatedAssetId == assetId) {
    const SDecal& existing = mDecalPool[mLastDecalCreatedIndex];
    if ((existing.mDecal->GetPictureTransform().GetTranslation() - xf.GetTranslation()).MagSquared() < 0.31f) {
      return;
    }
  }

  if (mFreeIndex == -1) {
    const int idx = mActiveIndexList[0];
    RemoveDecalRenderable(mgr, mDecalPool[idx].mRenderable);
    RemoveFromActiveList(mActiveIndexList.begin(), mActiveIndexList[0]);
  }

  const int index = mFreeIndex;
  SDecal& decal = mDecalPool[index];
  mFreeIndex = decal.mNextFreeIndex;
  decal.mDecal.clear();
  decal.mDecal.assign(CDecal(desc, mgr.AreaManager()->CurrentArea()->Random().Next(), xf,
                             static_cast< const CUnitVector3f& >(CVector3f::skForwardVector)));
  mDeltaTimeSinceLastDecalCreation = 0.f;
  mLastDecalCreatedIndex = index;
  mLastDecalCreatedAssetId = assetId;
  decal.mNotIce = heat == kTH_Hot;
  mActiveIndexList.push_back(index);
  const TLockedToken< CDecalDescription > description(desc);
  decal.mRenderable = AddDecalRenderable(mgr, *decal.mDecal, **description, velocity);
}

void CDecalManagerMP1::RemoveDecalRenderable(CStateManager& mgr, const uint& renderable) {
  if (CDecalContextSceneNodeMPTProxy* const proxy = GameLogicMP1(mgr).GetDecalManagerMP1().get()) {
    proxy->RemoveCollisionDecal(renderable);
  }
}

int* CDecalManagerMP1::RemoveFromActiveList(int* it, int idx) {
  int* const next = mActiveIndexList.erase(it, it + 1);
  mDecalPool[idx].mNextFreeIndex = static_cast< signed char >(mFreeIndex);
  mFreeIndex = idx;
  if (mLastDecalCreatedIndex == mFreeIndex) {
    mLastDecalCreatedIndex = -1;
  }
  return next;
}

uint CDecalManagerMP1::AddDecalRenderable(CStateManager& mgr, const CDecal& decal, const CDecalDescription& desc,
                                          const CVector3f& velocity) {
  const CObjectId area = mgr.AreaManager()->GetCurrentArea()->GetAssetId();
  const CVector3f position = decal.GetPictureTransform().GetTranslation();
  const float distance = NParticle::get_decal_trace_distance();
  const CFixedLengthRay ray(position, CUnitVector3f(velocity), distance);
  const SCollisionDecalDesc collisionDecal(decal.GetPictureTransform(), decal.GetPictureSize(), decal.GetRotation(),
                                           ray, gpResourceStore->GetStoreId(), area, desc.mLayers[0].mMaterialId,
                                           desc.mLayers[1].mMaterialId, true);
  if (CDecalContextSceneNodeMPTProxy* const proxy = GameLogicMP1(mgr).GetDecalManagerMP1().get()) {
    return proxy->AddCollisionDecal(collisionDecal);
  }
  return uint(-1);
}

void CDecalManagerMP1::Update(float dt, CStateManager& mgr) {
  static const float skMaxRenderTime = 0.18f;      // the names are guesses, like the unit
  static const float skNearDistanceSquared = 12.25f;
  static const float skMaxSpeed = 2.f;

  mDeltaTimeSinceLastDecalCreation += dt;
  const CGameCamera* const camera = mgr.GetDisplayManager()->GetCameraManager()->GetCurrentCameraEvenDebug(mgr);
  const CEntityGOC::SPlacement& placement = camera->Placement();
  const CDecalContextSceneNodeMPTProxy* const proxy = GameLogicMP1(mgr).GetDecalManagerMP1().get();
  const float renderTime = proxy != nullptr ? proxy->GetRenderTime() : 0.f;

  for (int* it = mActiveIndexList.begin(); it != mActiveIndexList.end();) {
    const int idx = *it;
    SDecal& decal = mDecalPool[idx];
    if (decal.mDecal->IsDone()) {
      RemoveDecalRenderable(mgr, decal.mRenderable);
      decal.mDecal.clear();
      it = RemoveFromActiveList(it, idx);
    } else {
      ++it;
    }
  }

  // When there are too many, the oldest ones go faster.
  float speed = 1.f;
  float step = 0.f;
  if (renderTime > skMaxRenderTime) {
    step = (renderTime - skMaxRenderTime + 1.f) * 0.5f;
    speed = step * float(uint(mActiveIndexList.size() - 1)) + 1.f;
  }
  for (int* it = mActiveIndexList.begin(); it != mActiveIndexList.end(); ++it) {
    SDecal& decal = mDecalPool[*it];
    const float distanceSquared =
        (decal.mDecal->GetPictureTransform().GetTranslation() - placement.mTranslation).MagSquared();
    const float scale = distanceSquared < skNearDistanceSquared ? 2.f : 1.f;
    decal.mDecal->Update(CMath::FastMin(speed * scale, skMaxSpeed) * dt);
    speed -= step;
  }
}

void CDecalManagerMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& gameLogic = GameLogicMP1(mgr);
  CDecalContextSceneNodeMPTProxy* const proxy = gameLogic.GetDecalManagerMP1().get();
  if (proxy == nullptr) {
    return;
  }
  for (const int idx : mActiveIndexList) {
    SDecal& decal = mDecalPool[idx];
    if (decal.mNotIce || gameLogic.GetThermalFlag() != 0) {
      UpdateDecalRenderable(proxy, decal);
    }
  }
}

void CDecalManagerMP1::UpdateDecalRenderable(CDecalContextSceneNodeMPTProxy* proxy, SDecal& decal) {
  const uint flags = decal.mNotIce ? 2 : 1;
  CDecal::TOverrides overrides;
  decal.mDecal->UpdateMaterialData(overrides);
  const CCollisionDecalTransferInfo info(rstl::move(overrides[0]), rstl::move(overrides[1]), flags);
  proxy->SetCollisionDecalData(decal.mRenderable, info);
}
