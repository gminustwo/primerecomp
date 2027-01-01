#include "MetroidPrime/HUD/CHudDecoInterfaceMP1.hpp"

#include "GuiSys/CAuiEnergyBarT01.hpp"
#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/HUD/NHudMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "rstl/algorithm.hpp"

static inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha);
}

static inline CMatrix3f scale_matrix(float x, float y, float z) {
  return CMatrix3f(x, 0.0f, 0.0f, 0.0f, y, 0.0f, 0.0f, 0.0f, z);
}

static inline void set_energy_word(CGuiTextPane* pane) {
  pane->TextSupport().SetX6cX(4);
  pane->TextSupport().SetTextByStringId("[0552A456]_Energy", false, CGuiTextSupport::kFR_No);
  pane->SetColor(gpTweakGuiColors->GetTickDecoColor());
}

CHudDecoInterfaceCombatMP1::CHudDecoInterfaceCombatMP1(CGuiFrame& frame)
: mOrientation(CQuaternion::sNoRotation)
, mPivotPosition(0.0f, 0.0f, 0.0f)
, mOffset(0.0f, 0.0f, 0.0f)
, mCameraPosition(0.0f, 0.0f, 0.0f)
, mBasePosition(0.0f, 0.0f, 0.0f)
, mBaseRotation(CMatrix3f::skIdentity)
, mVisibleDebug(true)
, mVisibleGame(true)
, mCamera(nullptr)
, mPivot(nullptr)
, mDeco(nullptr)
, mTickDeco(nullptr)
, mFrame(nullptr) {
  mCamera = frame.GetFrameCamera();
  mCameraPosition = mCamera->GetLocalPosition();
  mPivot = frame.FindWidget(rstl::string_l("basewidget_pivot"));
  mDeco = frame.FindWidget(rstl::string_l("basewidget_deco"));
  mTickDeco = frame.FindWidget(rstl::string_l("basewidget_tickdeco0"));
  mFrame = frame.FindWidget(rstl::string_l("basewidget_frame"));
  if (CGuiTextPane* word =
          static_cast< CGuiTextPane* >(frame.FindWidget(rstl::string_l("textpane_energyword")))) {
    set_energy_word(word);
  }
  mPivotPosition = mPivot->GetIdleXform().GetTranslation();
  mTickDeco->SetColor(gpTweakGuiColors->GetTickDecoColor());
  mFrame->SetColor(gpTweakGuiColors->GetHudFrameColor());
  mBasePosition = mFrame->GetO2PTransform().GetTranslation();
  mBaseRotation = mFrame->GetO2PTransform().BuildMatrix3f();
  ApplyHudOptions();
}

void CHudDecoInterfaceCombatMP1::SetIsVisibleDebug(bool visible) {
  mVisibleDebug = visible;
  UpdateVisibility();
}

void CHudDecoInterfaceCombatMP1::UpdateVisibility() {
  const bool visible = mVisibleDebug && mVisibleGame;
  mDeco->SetVisibility(visible, NGuiUtils::kTM_Children);
  mTickDeco->SetVisibility(visible, NGuiUtils::kTM_Children);
}

void CHudDecoInterfaceCombatMP1::SetIsVisibleGame(bool visible) {
  mVisibleGame = visible;
  UpdateVisibility();
}

void CHudDecoInterfaceCombatMP1::ApplyHudOptions() {
  mPivot->SetColor(
      CColor4f(1.0f, 1.0f, 1.0f, gpGameState->GetGameOptions().GetHudAlphaF()));
}

void CHudDecoInterfaceCombatMP1::SetHudOrientation(const CQuaternion& orientation) {
  mOrientation = orientation;
}

void CHudDecoInterfaceCombatMP1::SetHudOffset(const CVector3f& offset) { mOffset = offset; }

void CHudDecoInterfaceCombatMP1::SetDamageTransform(const CMatrix3f& rotation,
                                                    const CVector3f& position) {
  mFrame->SetO2PTransform(CTransform4f(rotation * mBaseRotation, mBasePosition + position));
}

void CHudDecoInterfaceCombatMP1::SetDamageFlashMagnitude(float magnitude) {
  const CColor4f color =
      magnitude > 0.0f ? CColor4f(1.0f, 1.0f, 1.0f, 1.0f) : gpTweakGuiColors->GetHudFrameColor();
  mFrame->SetColor(color);
}

void CHudDecoInterfaceCombatMP1::Update(float dt, const CStateManager& mgr) {
  mCamera->SetO2WTransform(NHudMP1::BuildFinalCameraTransform(
      mOrientation, mPivotPosition + mOffset, mCameraPosition));
}

void CHudDecoInterfaceCombatMP1::SetCameraDebugOptions(float fov, float y, float z) {
  mCamera->SetFov(fov);
  mCameraPosition = CVector3f(0.0f, z, -y);
}

CHudDecoInterfaceXRayMP1::CHudDecoInterfaceXRayMP1(CGuiFrame& frame)
: mSeekerScale(1.0f)
, mOrientation(CQuaternion::sNoRotation)
, mPivotPosition(0.0f, 0.0f, 0.0f)
, mOffset(0.0f, 0.0f, 0.0f)
, mCameraPosition(0.0f, 0.0f, 0.0f)
, mLeadOrientation(CMatrix3f::skIdentity)
, mSeekerPosition(0.0f, 0.0f, 0.0f)
, x70_(0.0f, 0.0f, 0.0f)
, x7c_(CMatrix3f::skIdentity)
, mVisibleDebug(true)
, mVisibleGame(true)
, mCamera(nullptr)
, mPivot(nullptr)
, mSeeker(nullptr)
, mRotate(nullptr) {
  mCamera = frame.GetFrameCamera();
  mCameraPosition = mCamera->GetLocalPosition();
  mPivot = frame.FindWidget(rstl::string_l("basewidget_pivot"));
  mSeeker = frame.FindWidget(rstl::string_l("basewidget_seeker"));
  mRotate = frame.FindWidget(rstl::string_l("basewidget_rotate"));
  mPivotPosition = mPivot->GetIdleXform().GetTranslation();
  mSeekerPosition = mSeeker->GetIdleXform().GetTranslation();
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_energydeco"))) {
    widget->SetColor(gpTweakGuiColors->GetXRayEnergyDecoColor());
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("model_frame"))) {
    widget->SetIsAlwaysDepthWrite(true);
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("model_frame1"))) {
    widget->SetIsAlwaysDepthWrite(true);
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("model_frame2"))) {
    widget->SetIsAlwaysDepthWrite(true);
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("model_frame3"))) {
    widget->SetIsAlwaysDepthWrite(true);
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("model_misslieslider"))) {
    widget->SetIsAlwaysDepthWrite(true);
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("model_threatslider"))) {
    widget->SetIsAlwaysDepthWrite(true);
  }
  ApplyHudOptions();
}

void CHudDecoInterfaceXRayMP1::ApplyHudOptions() {
  mPivot->SetColor(
      CColor4f(1.0f, 1.0f, 1.0f, gpGameState->GetGameOptions().GetHudAlphaF()));
}

void CHudDecoInterfaceXRayMP1::SetIsVisibleDebug(bool visible) {
  mVisibleDebug = visible;
  UpdateVisibility();
}

void CHudDecoInterfaceXRayMP1::UpdateVisibility() {}

void CHudDecoInterfaceXRayMP1::SetIsVisibleGame(bool visible) {
  mVisibleGame = visible;
  UpdateVisibility();
}

void CHudDecoInterfaceXRayMP1::SetHudOrientation(const CQuaternion& orientation) {
  mOrientation = orientation;
}

void CHudDecoInterfaceXRayMP1::SetLeadOrientation(const CMatrix3f& orientation) {
  mLeadOrientation = orientation;
}

void CHudDecoInterfaceXRayMP1::SetPlayerRotationYaw(float radians) {
  mRotate->SetO2PTransform(CTransform4f(CMatrix3f::RotateZ(CRelAngle::FromRadians(-radians)),
                                        mRotate->GetLocalPosition()));
}

void CHudDecoInterfaceXRayMP1::SetHudOffset(const CVector3f& offset) { mOffset = offset; }

void CHudDecoInterfaceXRayMP1::SetDamageTransform(const CMatrix3f& rotation,
                                                  const CVector3f& position) {}

void CHudDecoInterfaceXRayMP1::SetDamageFlashMagnitude(float magnitude) {}

void CHudDecoInterfaceXRayMP1::Update(float dt, const CStateManager& mgr) {
  if (GameLogicMP1(mgr).GetPlayer()->GetOrbitState() == CPlayerMP1::kOS_OrbitObject) {
    mSeekerScale = CMath::NeonMax(mSeekerScale - dt * 3.0f, 0.35f);
  } else {
    mSeekerScale = CMath::NeonMin(dt * 3.0f + mSeekerScale, 1.0f);
  }
  mCamera->SetO2WTransform(NHudMP1::BuildFinalCameraTransform(
      mOrientation, mPivotPosition + mOffset, mCameraPosition));
  mSeeker->SetO2PTransform(
      CTransform4f(scale_matrix(mSeekerScale, mSeekerScale, mSeekerScale) * mLeadOrientation,
                   mSeekerPosition));
}

void CHudDecoInterfaceXRayMP1::SetCameraDebugOptions(float fov, float y, float z) {
  mCamera->SetFov(fov);
  mCameraPosition = CVector3f(0.0f, z, -y);
}

CHudDecoInterfaceScanMP1::CHudDecoInterfaceScanMP1(const CStateManager& mgr, CGuiFrame& frame)
: mScanHudFlat(gpResourceStore->GetObj("FRME_ScanHudFlat"))
, mLoadedScanHudFlat(nullptr)
, mFrame(frame)
, mScanDisplay(mgr, frame)
, mLatestHudPoi(kInvalidUniqueId)
, mLatestScanningObject(kInvalidUniqueId)
, mLatestScanState(CPlayerMP1::kSS_NotScanning)
, mScanningTime(0.0f)
, x298_(0.0f)
, x29c_(1.0f)
, mOrientation(CQuaternion::sNoRotation)
, mPivotPosition(0.0f, 0.0f, 0.0f)
, mOffset(0.0f, 0.0f, 0.0f)
, mCameraPosition(0.0f, 0.0f, 0.0f)
, mLeftSidePosition(0.0f, 0.0f, 0.0f)
, mRightSidePosition(0.0f, 0.0f, 0.0f)
, mSidesTimer(0.0f)
, mSidesPositioner(gpTweakGui->GetScanSidesPositionStart())
, mScanningTextAlpha(0.0f)
, mScanBarAlpha(0.0f)
, mVisibleDebug(true)
, mVisibleGame(true)
, mCamera(nullptr)
, mPivot(nullptr)
, mLeftSide(nullptr)
, mRightSide(nullptr)
, mFlatScanning(nullptr)
, mFlatScanGauge(nullptr)
, mFlatScanWindow(nullptr)
, mFlatScanBar(nullptr)
, mFlatTextGroup(nullptr)
, mFlatMessage(nullptr)
, mFlatScrollMessage(nullptr)
, mFlatXMark(nullptr)
, mFlatButton(nullptr)
, mFlatDash(nullptr) {
  mScanHudFlat.Lock();
  mCamera = frame.GetFrameCamera();
  mCameraPosition = mCamera->GetLocalPosition();
  mPivot = frame.FindWidget(rstl::string_l("basewidget_pivot"));
  mLeftSide = frame.FindWidget(rstl::string_l("basewidget_leftside"));
  mRightSide = frame.FindWidget(rstl::string_l("basewidget_rightside"));
  mPivotPosition = mPivot->GetIdleXform().GetTranslation();
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_deco"))) {
    widget->SetColor(gpTweakGuiColors->GetHudFrameColor());
  }
  set_energy_word(
      static_cast< CGuiTextPane* >(frame.FindWidget(rstl::string_l("textpane_energyword"))));
  mLeftSidePosition = mLeftSide->GetO2PTransform().GetTranslation();
  mLeftSide->SetO2PTransform(
      CTransform4f(CMatrix3f::RotateY(CRelAngle::FromRadians(gpTweakGui->GetScanSidesAngle())),
                   mLeftSidePosition));
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_databankl"))) {
    const CVector3f position = widget->GetO2PTransform().GetTranslation();
    widget->SetO2PTransform(CTransform4f(
        CMatrix3f::RotateY(CRelAngle::FromRadians(-gpTweakGui->GetScanSidesAngle())), position));
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_leftguages"))) {
    const CVector3f position = widget->GetO2PTransform().GetTranslation();
    widget->SetO2PTransform(
        CTransform4f(scale_matrix(gpTweakGui->GetScanSidesXScale(), 1.0f, 1.0f), position));
  }
  mRightSidePosition = mRightSide->GetO2PTransform().GetTranslation();
  mRightSide->SetO2PTransform(
      CTransform4f(CMatrix3f::RotateY(CRelAngle::FromRadians(-gpTweakGui->GetScanSidesAngle())),
                   mRightSidePosition));
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_databankr"))) {
    const CVector3f position = widget->GetO2PTransform().GetTranslation();
    widget->SetO2PTransform(CTransform4f(
        CMatrix3f::RotateY(CRelAngle::FromRadians(gpTweakGui->GetScanSidesAngle())), position));
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_rightguages"))) {
    const CVector3f position = widget->GetO2PTransform().GetTranslation();
    widget->SetO2PTransform(
        CTransform4f(scale_matrix(gpTweakGui->GetScanSidesXScale(), 1.0f, 1.0f), position));
  }
  const CVector3f sides(mSidesPositioner, 0.0f, -0.0f);
  mLeftSide->SetLocalPosition(mLeftSidePosition + mLeftSide->RotateO2P(sides));
  mRightSide->SetLocalPosition(mRightSidePosition - mRightSide->RotateO2P(sides));
  ApplyHudOptions();
}

CHudDecoInterfaceScanMP1::~CHudDecoInterfaceScanMP1() {
  if (mLoadedScanHudFlat != nullptr) {
    mLoadedScanHudFlat->ReleaseSceneNodeProxies();
  }
}

void CHudDecoInterfaceScanMP1::ApplyHudOptions() {
  mPivot->SetColor(
      CColor4f(1.0f, 1.0f, 1.0f, gpGameState->GetGameOptions().GetHudAlphaF()));
}

void CHudDecoInterfaceScanMP1::SetIsVisibleDebug(bool visible) {
  mVisibleDebug = visible;
  UpdateVisibility();
}

void CHudDecoInterfaceScanMP1::UpdateVisibility() {}

void CHudDecoInterfaceScanMP1::SetIsVisibleGame(bool visible) {
  mVisibleGame = visible;
  UpdateVisibility();
}

void CHudDecoInterfaceScanMP1::SetHudOrientation(const CQuaternion& orientation) {
  mOrientation = orientation;
}

void CHudDecoInterfaceScanMP1::SetLeadOrientation(const CMatrix3f& orientation) {}

void CHudDecoInterfaceScanMP1::SetHudOffset(const CVector3f& offset) { mOffset = offset; }

void CHudDecoInterfaceScanMP1::SetDamageTransform(const CMatrix3f& rotation,
                                                  const CVector3f& position) {}

void CHudDecoInterfaceScanMP1::SetDamageFlashMagnitude(float magnitude) {}

void CHudDecoInterfaceScanMP1::InitializeFlatFrame() {
  mLoadedScanHudFlat = mScanHudFlat.GetLast();
  CGuiCamera* camera = mLoadedScanHudFlat->GetFrameCamera();
  camera->SetFov(mCamera->GetFov());
  camera->SetO2WTransform(CTransform4f::Translate(mCameraPosition));
  mFlatScanGauge = mLoadedScanHudFlat->FindWidget(rstl::string_l("basewidget_scanguage"));
  mFlatScanGauge->SetVisibility(false, NGuiUtils::kTM_Children);
  mFlatScanning = static_cast< CGuiTextPane* >(
      mLoadedScanHudFlat->FindWidget(rstl::string_l("textpane_scanning")));
  mFlatScanWindow = mLoadedScanHudFlat->FindWidget(rstl::string_l("model_scanwindow"));
  mFlatScanBar = static_cast< CAuiEnergyBarT01* >(
      mLoadedScanHudFlat->FindWidget(rstl::string_l("energybart01_scanbar")));
  mFlatMessage = static_cast< CGuiTextPane* >(
      mLoadedScanHudFlat->FindWidget(rstl::string_l("textpane_message")));
  mFlatScrollMessage = static_cast< CGuiTextPane* >(
      mLoadedScanHudFlat->FindWidget(rstl::string_l("textpane_scrollmessage")));
  mFlatTextGroup = mLoadedScanHudFlat->FindWidget(rstl::string_l("basewidget_textgroup"));
  mFlatXMark = mLoadedScanHudFlat->FindWidget(rstl::string_l("model_xmark"));
  mFlatButton = static_cast< CGuiTextPane* >(
      mLoadedScanHudFlat->FindWidget(rstl::string_l("textpane_button")));
  mFlatDash = mLoadedScanHudFlat->FindWidget(rstl::string_l("model_dash"));
  mFlatTextGroup->SetVisibility(false, NGuiUtils::kTM_Children);
  mFlatScanning->SetIsAlwaysDepthRead(false);
  mFlatScanning->SetIsVisible(false);
  mFlatScanning->TextSupport().SetFontColor(gpTweakGuiColors->GetHudMessageFill());
  mFlatScanning->TextSupport().SetOutlineColor(gpTweakGuiColors->GetHudMessageOutline());
  mFlatScanBar->SetTesselation(1.0f);
  mFlatScanBar->SetMaxEnergy(1.0f);
  mFlatScanBar->SetFillShadowEmptyColors(CColor4f(0.40392157f, 0.68235296f, 1.0f, 1.0f),
                                         CColor4f(0.0f, 0.0f, 0.0f, 0.0f),
                                         CColor4f(0.0f, 0.0f, 0.0f, 0.0f));
  mFlatScanBar->SetFilledDrainSpeed(999.0f);
  mFlatScanBar->SetShadowDrainSpeed(999.0f);
  mFlatScanBar->SetShadowDrainDelay(0.0f);
  mFlatScanBar->SetIsAlwaysResetTimer(false);
  mFlatXMark->SetVisibility(false, NGuiUtils::kTM_Children);
  mFlatButton->SetVisibility(false, NGuiUtils::kTM_Children);
  mFlatDash->SetVisibility(false, NGuiUtils::kTM_Children);
  mFlatButton->TextSupport().SetTextByStringId("MenuSelect", false, CGuiTextSupport::kFR_No);
}

void CHudDecoInterfaceScanMP1::Update(float dt, const CStateManager& mgr) {
  const CPlayerMP1* player = GameLogicMP1(mgr).GetPlayer();
  const CPlayerMP1::EPlayerScanState scanState = player->GetPlayerScanState();
  if (scanState != CPlayerMP1::kSS_NotScanning) {
    mScanningTime = player->GetScanTimer();
  }
  if (scanState == CPlayerMP1::kSS_Scanning || scanState == CPlayerMP1::kSS_ScanComplete) {
    mSidesTimer = rstl::min_val(mSidesTimer + dt, gpTweakGui->GetScanSidesEndTime());
  } else {
    mSidesTimer = CMath::NeonMax(mSidesTimer - dt, 0.0f);
  }
  const float oldSidesPositioner = mSidesPositioner;
  const float start = gpTweakGui->GetScanSidesStartTime();
  const float t =
      mSidesTimer < start ? 0.0f : (mSidesTimer - start) / gpTweakGui->GetScanSidesDuration();
  mSidesPositioner = (1.0f - t) * gpTweakGui->GetScanSidesPositionStart() +
                     t * gpTweakGui->GetScanSidesPositionEnd();
  if (oldSidesPositioner != mSidesPositioner) {
    const CVector3f sides(mSidesPositioner, 0.0f, -0.0f);
    mLeftSide->SetLocalPosition(mLeftSidePosition + mLeftSide->RotateO2P(sides));
    mRightSide->SetLocalPosition(mRightSidePosition - mRightSide->RotateO2P(sides));
  }
  mCamera->SetO2WTransform(NHudMP1::BuildFinalCameraTransform(
      mOrientation, mPivotPosition + mOffset, mCameraPosition));
  if (mLoadedScanHudFlat == nullptr) {
    if (!mScanHudFlat.TryToCache()) {
      return;
    }
    InitializeFlatFrame();
  }
  mLoadedScanHudFlat->Touch(*gpResourceStore, *gpResourceFactory, CObjectId::Invalid(),
                            mgr.SceneManager()->GetMasterScene(),
                            NControlMapper::GetCommandImageVector(mgr.GetFinalInput()));
  mLoadedScanHudFlat->Update(dt);
  UpdateScanDisplay(mgr, dt);
}

void CHudDecoInterfaceScanMP1::UpdateScanDisplay(const CStateManager& mgr, float dt) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* player = logic.GetPlayer();
  const CPlayerMP1::EPlayerScanState scanState = player->GetPlayerScanState();
  const TUniqueId orbitTarget = player->GetOrbitTargetId();
  const TUniqueId scanningObject = player->GetScanningObjectId();
  const float scanningTime = player->GetScanTimer();
  const bool english = gpGameState->GetGameOptions().GetIsEnglishHud();
  if (scanState != mLatestScanState) {
    if (player->IsNewScanScanning()) {
      if (scanState == CPlayerMP1::kSS_ScanComplete) {
        if (mLatestScanState == CPlayerMP1::kSS_Scanning) {
          mFlatScanning->TextSupport().SetTextByStringId(
              english ? "[0B6267A0]_DownloadedMessage" : "[6A403A19]_DownloadedMessage", false,
              CGuiTextSupport::kFR_No);
          mFlatScanning->TextSupport().SetTypeWriteEffectOptions(false, 0.0f, 40.0f);
          mScanningTextAlpha = 2.0f;
        }
      } else if (scanState == CPlayerMP1::kSS_Scanning) {
        mFlatScanning->TextSupport().SetTextByStringId(
            english ? "[0B6267A0]_DownloadingMessage" : "[6A403A19]_DownloadingMessage", false,
            CGuiTextSupport::kFR_No);
        mFlatScanning->TextSupport().SetTypeWriteEffectOptions(false, 0.0f, 40.0f);
        mScanningTextAlpha = 1.0f;
      }
    }
    mLatestScanState = scanState;
  }
  if (scanningObject != mLatestScanningObject) {
    mLatestScanningObject = scanningObject;
  }
  if (orbitTarget != mLatestHudPoi) {
    mLatestHudPoi = orbitTarget;
    if (orbitTarget != kInvalidUniqueId &&
        !logic.GetPlayer()->IsInScannableRange(orbitTarget, mgr)) {
      mFlatScanning->TextSupport().ReleaseSceneNodeProxies();
      mFlatScanning->TextSupport().SetTextByStringId(
          english ? "[0B6267A0]_ScanOutOfRangeMessage" : "[6A403A19]_ScanOutOfRangeMessage", false,
          CGuiTextSupport::kFR_Yes);
      mFlatScanning->TextSupport().SetTypeWriteEffectOptions(true, 0.0f, 40.0f);
      mScanningTextAlpha = 1.0f;
    }
  }
  const CScannableObjectInfoMP1* scanInfo = GetCurrScanInfo(mgr);
  if (scanInfo == nullptr || mLatestScanningObject != mScanDisplay.GetScanTarget()) {
    mScanDisplay.StopScan();
    if (scanInfo != nullptr && mScanDisplay.GetScanState() == CScanDisplayMP1::kSS_Inactive) {
      mScanDisplay.StartScan(mLatestScanningObject, *scanInfo, mFlatMessage, mFlatScrollMessage,
                             mFlatTextGroup, mFlatXMark, mFlatButton, mFlatDash, scanningTime);
    }
  }
  mScanDisplay.Update(dt, scanningTime);
  if (mLatestScanningObject != kInvalidUniqueId && GetCurrScanInfo(mgr) != nullptr) {
    if (const CActorMP1* actor =
            TCastToConstPtr< CActorMP1 >(logic.GetObjectById(mLatestScanningObject))) {
      if (const CScannableObjectInfoMP1* info = actor->GetScannableObjectInfo()) {
        mFlatScanBar->SetCurrEnergy(mScanningTime / info->GetTotalDownloadTime(),
                                    CAuiEnergyBarT01::kLD_Normal);
      }
    }
  }
  if (mLatestScanState != CPlayerMP1::kSS_Scanning) {
    if (mLatestHudPoi == kInvalidUniqueId ||
        logic.GetPlayer()->IsInScannableRange(mLatestHudPoi, mgr)) {
      mScanningTextAlpha = CMath::NeonMax(mScanningTextAlpha - dt, 0.0f);
    }
  }
  if (mScanningTextAlpha > 0.0f) {
    mFlatScanning->SetColor(
        CColor4f(1.0f, 1.0f, 1.0f, CMath::NeonMin(mScanningTextAlpha, 1.0f)));
    mFlatScanning->SetIsVisible(true);
  } else {
    mFlatScanning->SetIsVisible(false);
  }
  if (GetCurrScanInfo(mgr) != nullptr) {
    mScanBarAlpha = CMath::NeonMin(2.0f * dt + mScanBarAlpha, 1.0f);
  } else {
    mScanBarAlpha = CMath::NeonMax(mScanBarAlpha - 2.0f * dt, 0.0f);
  }
  if (mScanBarAlpha > 0.0f) {
    mFlatScanGauge->SetColor(CColor4f(1.0f, 1.0f, 1.0f, CMath::NeonMin(mScanBarAlpha, 1.0f)));
    mFlatScanGauge->SetVisibility(true, NGuiUtils::kTM_Children);
  } else {
    mFlatScanGauge->SetVisibility(false, NGuiUtils::kTM_Children);
  }
}

void CHudDecoInterfaceScanMP1::Draw(const CStateManager& mgr,
                                    CGuiRenderCommandState& state) const {
  mScanDisplay.Draw(*GameLogicMP1(mgr).RenderCommandState());
  if (mLoadedScanHudFlat != nullptr) {
    mLoadedScanHudFlat->Draw(state, 0.0006103497f, 0.0048828106f, CGuiWidgetDrawParms::Default());
  }
}

void CHudDecoInterfaceScanMP1::ProcessControllerInput(const CStateManager& mgr) {
  mScanDisplay.ProcessControllerInput(mgr);
}

void CHudDecoInterfaceScanMP1::SetCameraDebugOptions(float fov, float y, float z) {
  mCamera->SetFov(fov);
  mCameraPosition = CVector3f(0.0f, z, -y);
}

const CScannableObjectInfoMP1*
CHudDecoInterfaceScanMP1::GetCurrScanInfo(const CStateManager& mgr) const {
  if (mLatestScanState == CPlayerMP1::kSS_NotScanning) {
    return nullptr;
  }
  if (const CActorMP1* actor =
          TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(mLatestScanningObject))) {
    return actor->GetScannableObjectInfo();
  }
  return nullptr;
}

float CHudDecoInterfaceScanMP1::GetDesiredHudMessageAlpha() const {
  return 1.0f - rstl::max_val(mScanDisplay.GetBodyAlpha(), CMath::NeonMin(mScanningTextAlpha, 1.0f));
}

void CHudDecoInterfaceScanMP1::ReinitializeStrings() {
  mFlatScanning->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false,
                                       CGuiTextSupport::kFR_No);
}

void CHudDecoInterfaceScanMP1::SetScanWindowColor(const CColor4f& color) {
  if (mFlatScanWindow != nullptr) {
    mFlatScanWindow->SetColor(color);
  }
}

void CHudDecoInterfaceScanMP1::UpdateReticleData(NGuiReticlesMP1::SUpdateData& data) const {
  data.mScanState = mScanDisplay.GetScanState();
}

void CHudDecoInterfaceScanMP1::SetColorAssistModeForTextPanes(EColorAssistMode mode) {
  if (mLoadedScanHudFlat != nullptr) {
    mLoadedScanHudFlat->SetColorAssistModeForTextPanes(mode);
  }
  mFrame.SetColorAssistModeForTextPanes(mode);
}

CHudDecoInterfaceThermalMP1::SLockWidget::SLockWidget(CGuiWidget* widget)
: mWidget(widget), mTransform(widget->GetO2PTransform()) {}

CHudDecoInterfaceThermalMP1::CHudDecoInterfaceThermalMP1(CGuiFrame& frame)
: mOrientation(CQuaternion::sNoRotation)
, mPivotPosition(0.0f, 0.0f, 0.0f)
, mOffset(0.0f, 0.0f, 0.0f)
, mCameraPosition(0.0f, 0.0f, 0.0f)
, mLeadOrientation(CMatrix3f::skIdentity)
, mReticlePosition(0.0f, 0.0f, 0.0f)
, mLockonScale(6.0f)
, mRetflashTimer(0.0f)
, mVisibleDebug(true)
, mVisibleGame(true)
, mCamera(nullptr)
, mPivot(nullptr)
, mReticle(nullptr)
, mRetflash(nullptr)
, mLock(nullptr)
, mFrameTop(nullptr) {
  mCamera = frame.GetFrameCamera();
  mCameraPosition = mCamera->GetLocalPosition();
  mPivot = frame.FindWidget(rstl::string_l("basewidget_pivot"));
  mReticle = frame.FindWidget(rstl::string_l("basewidget_reticle"));
  mRetflash = frame.FindWidget(rstl::string_l("model_retflash"));
  mLock = frame.FindWidget(rstl::string_l("basewidget_lock"));
  mPivotPosition = mPivot->GetIdleXform().GetTranslation();
  mReticlePosition = mReticle->GetIdleXform().GetTranslation();
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_deco"))) {
    widget->SetColor(gpTweakGuiColors->GetThermalDecoColor());
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_oultlinesa"))) {
    widget->SetColor(gpTweakGuiColors->GetThermalOutlinesColor());
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_lock"))) {
    widget->SetColor(with_alpha(gpTweakGuiColors->GetThermalLockColor(), 0.0f));
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_reticle"))) {
    widget->SetColor(gpTweakGuiColors->GetThermalOutlinesColor());
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("basewidget_lockon"))) {
    widget->SetColor(gpTweakGuiColors->GetThermalOutlinesColor());
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("model_threaticon"))) {
    widget->SetColor(gpTweakGuiColors->GetThermalOutlinesColor());
  }
  if (CGuiWidget* widget = frame.FindWidget(rstl::string_l("model_missileicon"))) {
    widget->SetColor(gpTweakGuiColors->GetThermalOutlinesColor());
  }
  for (CGuiWidget* child = mLock->ChildWidget(); child != nullptr; child = child->NextWidget()) {
    mLockWidgets.reserve(mLockWidgets.size() + 1);
    mLockWidgets.push_back(SLockWidget(child));
    child->SetO2PTransform(child->GetO2PTransform() * CTransform4f::Scale(mLockonScale));
  }
  mPivotPosition = mPivot->GetIdleXform().GetTranslation();
  mFrameTop = frame.FindWidget(rstl::string_l("model_frame_top"));
  ApplyHudOptions();
}

void CHudDecoInterfaceThermalMP1::ApplyHudOptions() {
  mPivot->SetColor(
      CColor4f(1.0f, 1.0f, 1.0f, gpGameState->GetGameOptions().GetHudAlphaF()));
}

void CHudDecoInterfaceThermalMP1::SetIsVisibleDebug(bool visible) {
  mVisibleDebug = visible;
  UpdateVisibility();
}

void CHudDecoInterfaceThermalMP1::UpdateVisibility() {}

void CHudDecoInterfaceThermalMP1::SetIsVisibleGame(bool visible) {
  mVisibleGame = visible;
  UpdateVisibility();
}

void CHudDecoInterfaceThermalMP1::SetHudOrientation(const CQuaternion& orientation) {
  mOrientation = orientation;
}

void CHudDecoInterfaceThermalMP1::SetLeadOrientation(const CMatrix3f& orientation) {
  mLeadOrientation = orientation;
}

void CHudDecoInterfaceThermalMP1::SetHudOffset(const CVector3f& offset) { mOffset = offset; }

void CHudDecoInterfaceThermalMP1::SetDamageTransform(const CMatrix3f& rotation,
                                                     const CVector3f& position) {}

void CHudDecoInterfaceThermalMP1::Update(float dt, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float oldLockonScale = mLockonScale;
  if (logic.GetPlayer()->GetOrbitTargetId() != kInvalidUniqueId) {
    mLockonScale = CMath::NeonMax(mLockonScale - dt * 18.0f, 1.0f);
  } else {
    mLockonScale = CMath::NeonMin(dt * 18.0f + mLockonScale, 6.0f);
  }
  if (oldLockonScale != mLockonScale) {
    for (rstl::vector< SLockWidget >::iterator it = mLockWidgets.begin(); it != mLockWidgets.end();
         ++it) {
      it->mWidget->SetO2PTransform(it->mTransform * CTransform4f::Scale(mLockonScale));
    }
    mLock->SetColor(with_alpha(gpTweakGuiColors->GetThermalLockColor(),
                               (mLockonScale - 1.0f) / -5.0f + 1.0f));
  }
  mRetflashTimer += dt;
  if (mRetflashTimer > 1.0f) {
    mRetflashTimer -= 2.0f;
  }
  mRetflash->SetColor(
      CColor4f(1.0f, 1.0f, 1.0f, __builtin_fabsf(mRetflashTimer) * 0.5f + 0.5f));
  mCamera->SetO2WTransform(NHudMP1::BuildFinalCameraTransform(
      mOrientation, mPivotPosition + mOffset, mCameraPosition));
  mReticle->SetO2PTransform(CTransform4f(mLeadOrientation, mReticlePosition));
  const CActorMP1* boss = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetBossId()));
  mFrameTop->SetIsVisible(boss == nullptr || boss->GetHealthInfo(mgr) == nullptr);
}

void CHudDecoInterfaceThermalMP1::SetCameraDebugOptions(float fov, float y, float z) {
  mCamera->SetFov(fov);
  mCameraPosition = CVector3f(0.0f, z, -y);
}
