#include "MetroidPrime/HUD/CHudRadarInterfaceMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiWidget.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"

static const char skReticlePaintTextureName[] = "TXTR_RadarPaint";
static const char skRadarGroupWidgetName[] = "basewidget_radarstuff";

static inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha * color.GetAlpha());
}

CHudRadarInterfaceMP1::CHudRadarInterfaceMP1(CGuiFrame& frame, const CStateManager&)
: mRadarPaint(gpResourceStore->GetObj(skReticlePaintTextureName))
, mRadarStuffXf(CTransform4f::skIdentity)
, mVisibleGame(true)
, mVisibleDebug(true)
, mRadarStuff(nullptr)
, mCamera(nullptr) {
  mRadarStuff = frame.FindWidget(rstl::string_l(skRadarGroupWidgetName));
  mCamera = frame.GetFrameCamera();
  mRadarStuffXf = mRadarStuff->GetO2PTransform();
  mRadarStuff->SetColor(gpTweakGuiColors->GetRadarStuffColor());
  mRadarPaint.Lock();
}

void CHudRadarInterfaceMP1::SetIsVisibleGame(bool visible) {
  mVisibleGame = visible;
  mRadarStuff->SetVisibility(mVisibleDebug && mVisibleGame, NGuiUtils::kTM_Children);
}

void CHudRadarInterfaceMP1::Update(float, const CStateManager& mgr, float alpha) {
  const CPlayerStateMP1& playerState = *GameLogicMP1(mgr).GetPlayerState();
  const float visorAlpha =
      playerState.GetCurrentVisor() == CPlayerStateMP1::kPV_Combat ? playerState.GetVisorTransitionFactor() : 0.0f;
  mRadarStuff->SetColor(with_alpha(gpTweakGuiColors->GetRadarStuffColor(),
                                   visorAlpha * gpGameState->GetGameOptions().GetHudAlphaF() * alpha));
  const int mode = gpTweakGui->GetHudVisMode();
  const bool visible = mode == 3 || mode == 4;
  if (mVisibleDebug != visible) {
    mVisibleDebug = !mVisibleDebug;
    mRadarStuff->SetVisibility(mVisibleDebug && mVisibleGame, NGuiUtils::kTM_Children);
  }
  mRadarPaint.TryCache();
}

void CHudRadarInterfaceMP1::Touch(IObjectStore& store, const IFactory&, const CObjectId&,
                                  const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mSprites.get() != nullptr) {
    return;
  }
  const CGuiSpriteListSceneNodeCreateData createData(CRenderSceneNodeCreateData("CHudRadarInterfaceMP1-Radar Pips"),
                                                     store, rstl::string_l(skReticlePaintTextureName));
  mSprites.reset(CGuiSpriteListSceneNodeProxy::Build(scene, createData, true));
  mSprites->Set92(10);
  mSprites->SetActive(true);
}

void CHudRadarInterfaceMP1::Draw(const CStateManager& mgr, float alpha) const {
  if (mSprites.get() == nullptr) {
    return;
  }
  mSprites->ClearSpriteList();
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CGuiRenderCommandState& state = *logic.GuiRenderCommandState();
  const float radarAlpha = gpGameState->GetGameOptions().GetHudAlphaF() * alpha;
  if (gpTweakGui->GetHudVisMode() == 0 || !mVisibleGame) {
    return;
  }

  const CPlayerMP1& player = *logic.GetPlayer();
  const float xyRadius =
      player.IsOverrideRadarRadius() ? player.GetRadarXYRadiusOverride() : gpTweakGui->GetRadarXYRadius();
  const float zRadius =
      player.IsOverrideRadarRadius() ? player.GetRadarZRadiusOverride() : gpTweakGui->GetRadarZRadius();
  const float zCloseRadius = player.IsOverrideRadarRadius() ? 0.667f * player.GetRadarZRadiusOverride()
                                                            : gpTweakGui->GetRadarZCloseRadius();
  const float scopeRadius = gpTweakGui->GetRadarScopeCoordRadius();
  const float scopeScalar = scopeRadius / xyRadius;
  const float playerRadius = gpTweakGui->GetRadarPlayerPaintRadius() * 8.0f;
  const float enemyRadius = gpTweakGui->GetRadarEnemyPaintRadius() * 8.0f;

  const CTransform4f& cameraXf = logic.GetCameraManager()->GetCurrentCamera(mgr).GetTransform();
  const CVector3f forward(cameraXf.Get(0, 2), 0.0f, cameraXf.Get(2, 2));
  const CTransform4f preTranslate = CTransform4f::MakeRotationsBasedOnDir(
      forward.IsNormalizable() ? CUnitVector3f(forward)
                               : CUnitVector3f(CVector3f::skForwardVector.GetX(), CVector3f::skForwardVector.GetY(),
                                               CVector3f::skForwardVector.GetZ()));
  const CVector3f playerPos = player.GetTranslation();
  const CTransform4f postTranslate = mRadarStuff->GetWorldTransform();
  const SBlendModeState blend(kBM_Additive);
  const SDepthModeState depth(kDM_Always);
  mSprites->AddSprite(0.0f, 0.0f, playerRadius,
                      with_alpha(gpTweakGuiColors->GetRadarPlayerPaintColor(), radarAlpha));

  const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeIncludeExclude(
      CMaterialListMP1(kMT_Target, kMT_RadarObject), CMaterialListMP1(kMT_ExcludeFromRadar));
  CAABox bounds(CAABox::skInvertedBox);
  const CVector3f extent(xyRadius, zRadius, -xyRadius);
  bounds.AccumulateBounds(playerPos - extent);
  bounds.AccumulateBounds(playerPos + extent);
  TEntityList nearList;
  logic.BuildNearList(nearList, bounds, filter, nullptr);
  const SRadarPaintDrawParms parms(playerPos, preTranslate, postTranslate, scopeRadius, scopeScalar, radarAlpha,
                                   xyRadius, zRadius, zCloseRadius);
  for (const TUniqueId& id : nearList) {
    const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
    if (actor == nullptr || !actor->GetActive()) {
      continue;
    }
    if (const CWallCrawlerSwarmMP1* swarm = TCastToConstPtr< CWallCrawlerSwarmMP1 >(actor)) {
      const int count = swarm->GetBoidCount();
      for (int i = 0; i < count; ++i) {
        if (swarm->GetLockOnLocationValid(i)) {
          DrawRadarPaint(swarm->GetLockOnLocation(i), enemyRadius * 0.5f, 0.5f, parms);
        }
      }
    } else {
      DrawRadarPaint(actor->GetTranslation(), enemyRadius, 1.0f, parms);
    }
  }
  mSprites->QueueSpriteList_Render(state, postTranslate, depth, blend);
}

void CHudRadarInterfaceMP1::DrawRadarPaint(const CVector3f& enemyPos, float radius, float alpha,
                                           const SRadarPaintDrawParms& parms) const {
  const CVector2f delta(parms.mPlayerPos.GetX() - enemyPos.GetX(), enemyPos.GetZ() - parms.mPlayerPos.GetZ());
  if (delta.Magnitude() <= parms.mXYRadius) {
    const float zDelta = __builtin_fabsf(enemyPos.GetY() - parms.mPlayerPos.GetY());
    if (zDelta <= parms.mZRadius) {
      if (zDelta > parms.mZCloseRadius) {
        alpha *= 1.0f - (zDelta - parms.mZCloseRadius) / (parms.mZRadius - parms.mZCloseRadius);
      }
      const CVector2f scaled = delta * parms.mScopeScalar;
      const CVector3f position = parms.mPreTranslate.Rotate(CVector3f(scaled.GetX(), 0.0f, scaled.GetY()));
      mSprites->AddSprite(position.GetX(), position.GetZ() * 0.85f, radius,
                          with_alpha(gpTweakGuiColors->GetRadarEnemyPaintColor(), alpha * parms.mAlpha));
    }
  }
}
