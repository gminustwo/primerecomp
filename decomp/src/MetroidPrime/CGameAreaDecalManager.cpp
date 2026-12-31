#include "MetroidPrime/CGameAreaDecalManager.hpp"

#include "Kyoto/Graphics/CDecalContextSceneNodeProxy.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

static const uint skNoDecal = uint(-1);

CGameAreaDecalManager::CGameAreaDecalManager() : mDecals(kMaxDecals, SDecal()), mNext(0) {}

CGameAreaDecalManager::~CGameAreaDecalManager() {}

void CGameAreaDecalManager::Update(CStateManager& mgr, float dt) {
  if (!mgr.SceneManager()->HasDecalManager()) {
    return;
  }
  CDecalContextSceneNodeProxy* const node = mgr.SceneManager()->DecalManager();
  if (node == nullptr) {
    return;
  }
  for (SDecal& decal : mDecals) {
    if (decal.mId == skNoDecal) {
      continue;
    }
    decal.mTime += dt;
    if (decal.mTime > decal.mSeconds + decal.mFadeSeconds) {
      node->RemoveDecal(decal.mId);
      decal = SDecal();
    } else if (decal.mTime > decal.mSeconds) {
      decal.mColor.SetAlpha(decal.mFadeSeconds > 0.f
                                ? CMath::Clamp(0.f, 1.f - (decal.mTime - decal.mSeconds) / decal.mFadeSeconds, 1.f)
                                : 0.f);
      node->SetDecalAlbedo(decal.mId, decal.mColor);
    }
  }
}

void CGameAreaDecalManager::Shutdown(CStateManager& mgr) {
  for (SDecal& decal : mDecals) {
    if (decal.mId != skNoDecal) {
      if (CDecalContextSceneNodeProxy* const node = mgr.SceneManager()->DecalManager()) {
        node->RemoveDecal(decal.mId);
      }
      decal = SDecal();
    }
  }
}

void CGameAreaDecalManager::AddDecal(CStateManager& mgr, const SDecalDesc& desc, const CColor4f& color, float seconds,
                                     float fadeSeconds) {
  CDecalContextSceneNodeProxy* const node = mgr.SceneManager()->DecalManager();
  if (node == nullptr) {
    return;
  }
  SDecal& decal = mDecals.data()[mNext];
  if (decal.mId != skNoDecal) {
    node->RemoveDecal(decal.mId);
  }
  decal = SDecal();
  decal.mId = node->AddDecal(desc);
  decal.mColor = color;
  if (decal.mId != skNoDecal) {
    node->SetDecalAlbedo(decal.mId, decal.mColor);
  }
  decal.mSeconds = seconds;
  decal.mFadeSeconds = fadeSeconds;
  mNext = (mNext + 1) % kMaxDecals;
}
