#include "MetroidPrime/CChozoArtifactsMP1.hpp"

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"

extern "C" float sinf(float x);
extern "C" float cosf(float x);

namespace {

const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

const char* const skArtifactPieceModels[] = {
    "CMDL_Piece1", // Truth
    "CMDL_Piece2", // Strength
    "CMDL_Piece3", // Elder
    "CMDL_Piece4", // Wild
    "CMDL_Piece5", // Lifegiver
    "CMDL_Piece6", // Warrior
    "CMDL_Piece7", // Chozo
    "CMDL_Piece8", // Nature
    "CMDL_Piece9", // Sun
    "CMDL_Piece10", // World
    "CMDL_Piece11", // Spirit
    "CMDL_Piece12", // Newborn
};

// The GameCube game's numbers of what the log book says about them.
const uint skArtifactScanIds[] = {
    0x32c9ddce, // Truth
    0xb45daf60, // Strength
    0x7f017cc5, // Elder
    0x62044c7d, // Wild
    0xa9589fd8, // Lifegiver
    0x2fcced76, // Warrior
    0xe4903ed3, // Chozo
    0x15c68c06, // Nature
    0xde9a5fa3, // Sun
    0xfbbe9d9a, // World
    0x30e24e3f, // Spirit
    0xb6763c91, // Newborn
};

} // namespace

// Looked up the first time somebody asks.
[[gnu::noinline]] static const CObjectId& GetArtifactScanId(int artifact) {
  static CObjectId sArtifactScanIds[] = {
      CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
      CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(),
      CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid(), CObjectId::Invalid()};
  if (static_cast< uint >(artifact) >= CChozoArtifactsMP1::kNumArtifacts) {
    return gkInvalidAssetId;
  }
  CObjectId& id = sArtifactScanIds[artifact];
  if (id == gkInvalidAssetId) {
    id = CTrilogyUtilMPT::BuildObjectIdFromLegacyId(CTrilogyUtilMPT::kPG_MP1,
                                                    skArtifactScanIds[artifact], 0);
  }
  return id;
}

CChozoArtifactsMP1::CChozoArtifactsMP1() : mFader(0.f), mLoaded(false), mTouched(false) {
  for (int i = 0; i < kNumArtifacts; ++i) {
    CToken model = gpResourceStore->GetObj(skArtifactPieceModels[i]);
    model.Lock();
    mModels.push_back(model);
  }
}

CChozoArtifactsMP1::~CChozoArtifactsMP1() {
  for (auto& node : mNodes) {
    node.reset();
  }
}

void CChozoArtifactsMP1::Touch(const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mTouched || !TryFinishLoad()) {
    return;
  }
  for (int i = 0; i < kNumArtifacts; ++i) {
    if (i < mNodes.size()) {
      continue;
    }
    IObjectStore* const store = gpResourceStore;
    const CObjectId& model = mModels[i].GetObjectTag().GetId();
    if (model == CObjectId::Invalid()) {
      return;
    }
    const CModelSceneNodeCreateData data(
        CRenderSceneNodeCreateData("ArtifactModel"), store, model, CObjectId::Invalid(),
        CModelLightingData::Default(), NBakedLighting::SAtlasLookup(),
        SRenderMaterialOverrideData(), SRenderDepthBiasOverrideData(), NModelSceneNode::TFlags(),
        0.f, uint(-1));
    CModelSceneNodeProxyMP1* const node =
        CModelSceneNodeProxyMP1::Build(scene, data, CTransform4f::skIdentity, true);
    node->Set92(1000);
    if (node == nullptr) {
      return;
    }
    mNodes.emplace_back(node);
  }
  mTouched = true;
}

bool CChozoArtifactsMP1::TryFinishLoad() {
  if (mLoaded) {
    return true;
  }
  for (const CToken& model : mModels) {
    if (!model.HasLoaded()) {
      return false;
    }
  }
  mLoaded = true;
  return true;
}

void CChozoArtifactsMP1::Update(CStateManager& mgr, float dt) {
  if (!TryFinishLoad()) {
    return;
  }
  mFader = CMath::NeonMin(dt * 2.f + mFader, 1.f);
  if (__builtin_fabsf(mFader - 1.f) < 1e-05f) {
    IncrementScanTime(mgr, dt * 0.5f * 0.5f);
  }
}

void CChozoArtifactsMP1::IncrementScanTime(CStateManager& mgr, float delta) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (int i = 0; i < kNumArtifacts; ++i) {
    if (logic.GetPlayerState()->HasPowerUp(
            CPlayerStateMP1::EItemType(CPlayerStateMP1::kIT_Truth + i))) {
      const CObjectId scan = GetArtifactScanId(i);
      const float time =
          CMath::NeonMin(logic.GetPlayerState()->GetScanFraction(scan) + delta, 1.f);
      logic.PlayerState()->SetScanFraction(scan, time);
    }
  }
}

void CChozoArtifactsMP1::PreRender() {}

void CChozoArtifactsMP1::Draw(CGameRenderCommandState& state, const CStateManager& mgr,
                              bool inArtifactCategory, int selectedArtifact, float alpha) const {
  if (!mTouched) {
    return;
  }
  const float fader = mFader;
  const CPlayerStateMP1* const playerState = GameLogicMP1(mgr).GetPlayerState();
  const float angle = NRenderUtilMPT::GetSecondsMod900() * CMath::skPi * 2.f * 0.25f;
  const float xAngle = sinf(angle) * 8.f;
  const float yAngle = cosf(angle) * 8.f;
  const CTransform4f xf = CTransform4f::RotateX(CRelAngle::FromDegrees(xAngle)) *
                          CTransform4f::RotateY(CRelAngle::FromDegrees(yAngle));
  for (int i = 0; i < mNodes.size(); ++i) {
    CColor4f color = gpTweakGuiColors->GetArtifactMissingColor();
    if (playerState->HasPowerUp(CPlayerStateMP1::EItemType(CPlayerStateMP1::kIT_Truth + i))) {
      const CObjectId& scan = GetArtifactScanId(i);
      if (scan == gkInvalidAssetId) {
        color = gpTweakGuiColors->GetArtifactFoundColor();
      } else {
        const float time =
            CMath::FastMax((playerState->GetScanFraction(scan) - 0.5f) * 2.f, 0.f);
        if (time < 0.5f) {
          color = CColor4f::Lerp(gpTweakGuiColors->GetArtifactMissingColor(), skWhite, time * 2.f);
        } else {
          color = CColor4f::Lerp(skWhite, gpTweakGuiColors->GetArtifactFoundColor(),
                                 (time - 0.5f) * 2.f);
        }
      }
    }
    if (i == selectedArtifact && inArtifactCategory) {
      const float pulse =
          (sinf(NRenderUtilMPT::GetSecondsMod900() * CMath::skPi * 2.f) + 1.f) * 0.5f;
      color = CColor4f::Lerp(skWhite, color, pulse);
      color.SetAlpha(color.GetAlpha() * CMath::Clamp(0.f, 1.25f - pulse, 1.f));
    }
    color = CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(),
                     fader * alpha * color.GetAlpha());
    const CModelFlagsMPT flags =
        CModelFlagsMPT::AlphaBlended(color).DepthCompareUpdate(true, false).CullModeOff();
    const CModelFlagsMPT additive = CModelFlagsMPT::Additive(0.f);
    mNodes[i]->SetTransform(xf);
    mNodes[i]->QueueRenderPauseScreenModel(state, flags, additive);
  }
}

void CChozoArtifactsMP1::FinishArtifactTransition(CStateManager& mgr) {
  IncrementScanTime(mgr, 1.f);
}

CObjectId CChozoArtifactsMP1::GetArtifactHintAssetId(CPlayerStateMP1::EItemType type) {
  if (type >= CPlayerStateMP1::kIT_Truth && type <= CPlayerStateMP1::kIT_Newborn) {
    return GetArtifactScanId(type - CPlayerStateMP1::kIT_Truth);
  }
  return gkInvalidAssetId;
}

int CChozoArtifactsMP1::GetArtifactIndex(CObjectId scan) {
  for (int i = 0; i < kNumArtifacts; ++i) {
    if (GetArtifactScanId(i) == scan) {
      return i;
    }
  }
  return -1;
}
