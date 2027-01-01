#pragma once

#include "GuiSys/CGuiFrame.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/HUD/CScanDisplayMP1.hpp"
#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAuiEnergyBarT01;
class CColor4f;
class CGuiCamera;
class CGuiRenderCommandState;
class CGuiTextPane;
class CGuiWidget;
class CStateManager;

// What a visor has around its instruments: frames, letters, and what moves with the head.
class IHudDecoInterfaceMP1 {
public:
  virtual ~IHudDecoInterfaceMP1() {}
  virtual void SetIsVisibleDebug(bool visible) = 0;
  virtual void SetIsVisibleGame(bool visible) = 0;
  virtual void SetHudOrientation(const CQuaternion& orientation) = 0;
  virtual void SetHudOffset(const CVector3f& offset) = 0;
  virtual void SetLeadOrientation(const CMatrix3f& orientation) {}
  virtual void SetPlayerRotationYaw(float radians) {}
  virtual void SetDamageTransform(const CMatrix3f& rotation, const CVector3f& position) = 0;
  virtual void SetDamageFlashMagnitude(float magnitude) {}
  virtual void Update(float dt, const CStateManager& mgr) = 0;
  virtual void Draw(const CStateManager& mgr, CGuiRenderCommandState& state) const {}
  virtual void ProcessControllerInput(const CStateManager& mgr) {}
  virtual void SetCameraDebugOptions(float fov, float y, float z) = 0;
  virtual void ApplyHudOptions() = 0;
  virtual float GetDesiredHudMessageAlpha() const { return 1.0f; }
  virtual void ReinitializeStrings() {}
  virtual void SetScanWindowColor(const CColor4f& color) {}
  virtual void UpdateReticleData(NGuiReticlesMP1::SUpdateData& data) const {}
  virtual void SetColorAssistModeForTextPanes(EColorAssistMode mode) {}
};
CHECK_SIZEOF(IHudDecoInterfaceMP1, 0x8);

class CHudDecoInterfaceCombatMP1 : public IHudDecoInterfaceMP1 {
public:
  CHudDecoInterfaceCombatMP1(CGuiFrame& frame);

  void SetIsVisibleDebug(bool visible) override;
  void SetIsVisibleGame(bool visible) override;
  void SetHudOrientation(const CQuaternion& orientation) override;
  void SetHudOffset(const CVector3f& offset) override;
  void SetDamageTransform(const CMatrix3f& rotation, const CVector3f& position) override;
  void SetDamageFlashMagnitude(float magnitude) override;
  void Update(float dt, const CStateManager& mgr) override;
  void SetCameraDebugOptions(float fov, float y, float z) override;
  void ApplyHudOptions() override;

  void UpdateVisibility();

private:
  CQuaternion mOrientation;
  CVector3f mPivotPosition;
  CVector3f mOffset;
  CVector3f mCameraPosition;
  CVector3f mBasePosition;
  CMatrix3f mBaseRotation;
  bool mVisibleDebug : 1;
  bool mVisibleGame : 1;
  CGuiCamera* mCamera;
  CGuiWidget* mPivot;
  CGuiWidget* mDeco;
  CGuiWidget* mTickDeco;
  CGuiWidget* mFrame;
};
CHECK_SIZEOF(CHudDecoInterfaceCombatMP1, 0x98);

class CHudDecoInterfaceXRayMP1 : public IHudDecoInterfaceMP1 {
public:
  CHudDecoInterfaceXRayMP1(CGuiFrame& frame);

  void SetIsVisibleDebug(bool visible) override;
  void SetIsVisibleGame(bool visible) override;
  void SetHudOrientation(const CQuaternion& orientation) override;
  void SetHudOffset(const CVector3f& offset) override;
  void SetLeadOrientation(const CMatrix3f& orientation) override;
  void SetPlayerRotationYaw(float radians) override;
  void SetDamageTransform(const CMatrix3f& rotation, const CVector3f& position) override;
  void SetDamageFlashMagnitude(float magnitude) override;
  void Update(float dt, const CStateManager& mgr) override;
  void SetCameraDebugOptions(float fov, float y, float z) override;
  void ApplyHudOptions() override;

  void UpdateVisibility();

private:
  float mSeekerScale;
  CQuaternion mOrientation;
  CVector3f mPivotPosition;
  CVector3f mOffset;
  CVector3f mCameraPosition;
  CMatrix3f mLeadOrientation;
  CVector3f mSeekerPosition;
  CVector3f x70_;
  CMatrix3f x7c_;
  bool mVisibleDebug : 1;
  bool mVisibleGame : 1;
  CGuiCamera* mCamera;
  CGuiWidget* mPivot;
  CGuiWidget* mSeeker;
  CGuiWidget* mRotate;
};
CHECK_SIZEOF(CHudDecoInterfaceXRayMP1, 0xc8);

class CHudDecoInterfaceScanMP1 : public IHudDecoInterfaceMP1 {
public:
  CHudDecoInterfaceScanMP1(const CStateManager& mgr, CGuiFrame& frame);
  ~CHudDecoInterfaceScanMP1() override;

  void SetIsVisibleDebug(bool visible) override;
  void SetIsVisibleGame(bool visible) override;
  void SetHudOrientation(const CQuaternion& orientation) override;
  void SetHudOffset(const CVector3f& offset) override;
  void SetLeadOrientation(const CMatrix3f& orientation) override;
  void SetDamageTransform(const CMatrix3f& rotation, const CVector3f& position) override;
  void SetDamageFlashMagnitude(float magnitude) override;
  void Update(float dt, const CStateManager& mgr) override;
  void Draw(const CStateManager& mgr, CGuiRenderCommandState& state) const override;
  void ProcessControllerInput(const CStateManager& mgr) override;
  void SetCameraDebugOptions(float fov, float y, float z) override;
  void ApplyHudOptions() override;
  float GetDesiredHudMessageAlpha() const override;
  void ReinitializeStrings() override;
  void SetScanWindowColor(const CColor4f& color) override;
  void UpdateReticleData(NGuiReticlesMP1::SUpdateData& data) const override;
  void SetColorAssistModeForTextPanes(EColorAssistMode mode) override;

  void UpdateVisibility();
  void InitializeFlatFrame();
  void UpdateScanDisplay(const CStateManager& mgr, float dt);
  const CScannableObjectInfoMP1* GetCurrScanInfo(const CStateManager& mgr) const;

private:
  TCachedToken< CGuiFrame > mScanHudFlat;
  CGuiFrame* mLoadedScanHudFlat;
  CGuiFrame& mFrame;
  CScanDisplayMP1 mScanDisplay;
  TUniqueId mLatestHudPoi;
  TUniqueId mLatestScanningObject;
  CPlayerMP1::EPlayerScanState mLatestScanState;
  float mScanningTime;
  float x298_;
  float x29c_;
  CQuaternion mOrientation;
  CVector3f mPivotPosition;
  CVector3f mOffset;
  CVector3f mCameraPosition;
  CVector3f mLeftSidePosition;
  CVector3f mRightSidePosition;
  float mSidesTimer;
  float mSidesPositioner;
  float mScanningTextAlpha;
  float mScanBarAlpha;
  bool mVisibleDebug : 1;
  bool mVisibleGame : 1;
  CGuiCamera* mCamera;
  CGuiWidget* mPivot;
  CGuiWidget* mLeftSide;
  CGuiWidget* mRightSide;
  CGuiTextPane* mFlatScanning;
  CGuiWidget* mFlatScanGauge;
  CGuiWidget* mFlatScanWindow;
  CAuiEnergyBarT01* mFlatScanBar;
  CGuiWidget* mFlatTextGroup;
  CGuiTextPane* mFlatMessage;
  CGuiTextPane* mFlatScrollMessage;
  CGuiWidget* mFlatXMark;
  CGuiTextPane* mFlatButton;
  CGuiWidget* mFlatDash;
};
CHECK_SIZEOF(CHudDecoInterfaceScanMP1, 0x370);

class CHudDecoInterfaceThermalMP1 : public IHudDecoInterfaceMP1 {
public:
  // A part of the lock, and where it is when it is closed.
  struct SLockWidget {
    SLockWidget(CGuiWidget* widget);

    CGuiWidget* mWidget;
    CTransform4f mTransform;
  };

  CHudDecoInterfaceThermalMP1(CGuiFrame& frame);

  void SetIsVisibleDebug(bool visible) override;
  void SetIsVisibleGame(bool visible) override;
  void SetHudOrientation(const CQuaternion& orientation) override;
  void SetHudOffset(const CVector3f& offset) override;
  void SetLeadOrientation(const CMatrix3f& orientation) override;
  void SetDamageTransform(const CMatrix3f& rotation, const CVector3f& position) override;
  void Update(float dt, const CStateManager& mgr) override;
  void SetCameraDebugOptions(float fov, float y, float z) override;
  void ApplyHudOptions() override;

  void UpdateVisibility();

private:
  CQuaternion mOrientation;
  CVector3f mPivotPosition;
  CVector3f mOffset;
  CVector3f mCameraPosition;
  CMatrix3f mLeadOrientation;
  CVector3f mReticlePosition;
  float mLockonScale;
  float mRetflashTimer;
  bool mVisibleDebug : 1;
  bool mVisibleGame : 1;
  CGuiCamera* mCamera;
  CGuiWidget* mPivot;
  CGuiWidget* mReticle;
  CGuiWidget* mRetflash;
  CGuiWidget* mLock;
  CGuiWidget* mFrameTop; // not while there is a boss with health
  rstl::vector< SLockWidget > mLockWidgets;
};
CHECK_SIZEOF(CHudDecoInterfaceThermalMP1::SLockWidget, 0x38);
CHECK_SIZEOF(CHudDecoInterfaceThermalMP1, 0xb8);
