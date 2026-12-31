#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "MetroidPrime/HUD/CHUDMemoParmsMP1.hpp"
#include "MetroidPrime/HUD/CHudBallInterfaceMP1.hpp"
#include "MetroidPrime/HUD/CHudDecoInterfaceMP1.hpp"
#include "MetroidPrime/HUD/CHudEnergyInterfaceEnemyMP1.hpp"
#include "MetroidPrime/HUD/CHudEnergyInterfaceGenericMP1.hpp"
#include "MetroidPrime/HUD/CHudHelmetInterfaceMP1.hpp"
#include "MetroidPrime/HUD/CHudMissileInterfaceGenericMP1.hpp"
#include "MetroidPrime/HUD/CHudRadarInterfaceMP1.hpp"
#include "MetroidPrime/HUD/CHudThreatInterfaceGenericMP1.hpp"
#include "MetroidPrime/HUD/CHudVisorBeamMenuMP1.hpp"
#include "MetroidPrime/HUD/CTargetingManagerMP1.hpp"
#include "MetroidPrime/HUD/IHudFreeLookInterfaceMP1.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CFaceplateDecorationMP1;
class CFinalInput;
class CGuiFrame;
class CGuiLight;
class CGuiModel;
class CGuiTextPane;
class CGuiWidget;
class CObjectId;
class CRenderModel;
class CStateManager;
class CStringTableMPT;
class CUnitVector3f;
enum EColorAssistMode : int;

// The head-up display. The fields are named as in the GameCube game where they are the same.
class CSamusHudMP1 {
public:
  enum EHudDrawFilter { kHDF_Unknown0, kHDF_Unknown1, kHDF_Unknown2, kHDF_Max };
  typedef rstl::enum_bit_field< EHudDrawFilter, uint, kHDF_Max > TDrawFilters;

  explicit CSamusHudMP1(CStateManager& mgr);
  virtual ~CSamusHudMP1();

  void Update(float dt, const CStateManager& mgr, uint helmetVis, bool hudVis, bool targetingManager);
  void PausedUpdate(const CStateManager& mgr, float a, float b, float c);
  void Draw(const CStateManager& mgr, float alpha, uint helmetVis, const TDrawFilters& filters) const;
  void DrawHelmet(const CStateManager& mgr, float camYOff) const;
  void DrawTargetingReticle(const CStateManager& mgr) const;
  void DrawVisorOverlay(const CStateManager& mgr, const CFaceplateDecorationMP1& decoration) const;
  void Touch(const CStateManager& mgr);
  void ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input);
  void UpdateStateTransition(float dt, const CStateManager& mgr);
  bool CheckLoadComplete(const CStateManager& mgr);
  void ApplyHudOptions();
  void SetupHUDTransformDataForTransition(const CStateManager& mgr);
  void SetScanWindowColor(const CColor4f& color);
  void SetColorAssistModeForTextPanes(EColorAssistMode mode);
  const CTargetingManagerMP1& GetTargetingManager() const;

  inline CGuiFrame* GetBaseHudFrame() const { return mLoadedBaseHudFrame; }
  inline float GetMapCursorAlpha() const { return mMapCursorAlpha; } // guess
  inline float GetViewportScaleX() const { return mViewportScaleX; }
  inline float GetViewportScaleY() const { return mViewportScaleY; }

  static void DisplayHudMemo(const rstl::u16string& text, const char* name, const CHUDMemoParmsMP1& parms);
  static void DisplayHudMemo(uint stringId, int part, const CHUDMemoParmsMP1& parms);
  static void ClearHudMemo();
  static void ReparseHudMemo();

private:
  enum EHudState { kHS_Combat, kHS_XRay, kHS_Thermal, kHS_Scan, kHS_Ball, kHS_None };
  enum ELoadPhase { kLP_Zero, kLP_One, kLP_Two, kLP_Three };
  enum ETransitionState { kTS_NotTransitioning, kTS_Countdown, kTS_Loading, kTS_Transitioning };

  struct SVideoBand {
    CGuiModel* mModel;
    float mRandA;
    float mRandB;
  };

  rstl::reserved_vector< bool, 4 > BuildPlayerHasVisors(const CStateManager& mgr) const;
  rstl::reserved_vector< bool, 4 > BuildPlayerHasBeams(const CStateManager& mgr) const;
  void InitializeFrameGluePermanent(const CStateManager& mgr);
  void InitializeFrameGlueMutable(const CStateManager& mgr);
  void UninitializeFrameGlueMutable();
  void InitializeDamageLight();
  void UpdateEnergy(float dt, const CStateManager& mgr, bool init);
  void UpdateMissile(float dt, const CStateManager& mgr, bool init);
  void UpdateBallMode(const CStateManager& mgr, bool init);
  void UpdateThreatAssessment(float dt, const CStateManager& mgr);
  void UpdatePulse(const CStateManager& mgr, float dt);
  void UpdateVisorAndBeamMenus(float dt, const CStateManager& mgr);
  void UpdateFreeLook(float dt, const CStateManager& mgr);
  void UpdateVideoBands(float dt, const CStateManager& mgr);
  void UpdateStaticInterference(float dt, const CStateManager& mgr);
  void UpdateStaticInterferenceSound(float dt, CAudioHandle& handle, float interference, float& cycleTimer,
                                     float threshold, CObjectId sound);
  void UpdateHudDynamicLights(float dt, const CStateManager& mgr);
  void UpdateHudDamage(float dt, const CStateManager& mgr, uint helmetVis);
  void UpdateHudLag(float dt, const CStateManager& mgr);
  void UpdateRadarAndMapAlpha(float dt, const CStateManager& mgr);
  void UpdateHelmetFactor(float dt, const CStateManager& mgr);
  void ApplyClassicLag(const CUnitVector3f& lookDir, CQuaternion& rotation, const CStateManager& mgr, float dt,
                       bool invert);
  void ShowDamage(CVector3f position, float damage, float previousDamage, const CStateManager& mgr);
  void OnEnterFirstPersonMode(const CStateManager& mgr);
  void OnExitFirstPersonMode(const CStateManager& mgr);
  void DrawAttachedEnemyEffect(const CStateManager& mgr) const;
  CColor4f BuildHelmetLightColor(const CColor4f& color, const CStateManager& mgr) const;
  EHudState GetDesiredHudState(const CStateManager& mgr) const;
  int GetRelativeDirection(const CVector3f& position, const CStateManager& mgr) const;
  void SetMessage(const rstl::u16string& text, const char* name, const CHUDMemoParmsMP1& parms);
  void InternalDisplayHudMemo(const rstl::u16string& text, const char* name, const CHUDMemoParmsMP1& parms);
  void InternalDisplayHudMemo(uint stringId, int part, const CHUDMemoParmsMP1& parms);
  void InternalClearHudMemo();

  static const char* const skHudElementNames[15];

  ELoadPhase mLoadPhase;
  CTargetingManagerMP1 mTargetingManager;
  TLockedToken< CGuiFrame > mHelmetFrame;
  CGuiFrame* mLoadedHelmetFrame;
  TLockedToken< CGuiFrame > mBaseHudFrame;
  CGuiFrame* mLoadedBaseHudFrame;
  rstl::optional_object< TCachedToken< CGuiFrame > > mSelectedHud;
  CGuiFrame* mLoadedSelectedHud;
  rstl::single_ptr< CHudEnergyInterfaceGenericMP1 > mEnergyInterface;
  rstl::single_ptr< CHudThreatInterfaceGenericMP1 > mThreatInterface;
  rstl::single_ptr< CHudMissileInterfaceGenericMP1 > mMissileInterface;
  rstl::single_ptr< IHudFreeLookInterfaceMP1 > mFreeLookInterface;
  rstl::single_ptr< IHudDecoInterfaceMP1 > mDecoInterface;
  rstl::single_ptr< CHudHelmetInterfaceMP1 > mHelmetInterface;
  rstl::single_ptr< CHudVisorBeamMenuMP1 > mVisorMenu;
  rstl::single_ptr< CHudVisorBeamMenuMP1 > mBeamMenu;
  rstl::single_ptr< CHudRadarInterfaceMP1 > mRadarInterface;
  rstl::single_ptr< CHudBallInterfaceMP1 > mBallInterface;
  rstl::single_ptr< CHudEnergyInterfaceEnemyMP1 > mBossEnergyInterface;
  EHudState mCurrentState;
  EHudState mNextState;
  EHudState mSetState;
  ETransitionState mTransitionState;
  float mTransitionT;
  int mPreLoadCountdown;
  float mPlayerHealth;
  int mTotalEnergyTanks;
  int mMissileAmount;
  int mMissileCapacity;
  bool mInFreeLook : 1;
  bool mLookControlHeld : 1;
  bool x138_2_ : 1;
  bool mLatestFirstPerson : 1;
  bool mEnergyLow : 1;
  bool mEnglishHud : 1;
  float x13c_;
  float x140_;
  int mMissileMode;
  float mVisorBeamMenuAlpha;
  CVector3f mCameraDirection;
  CVector3f mBaseWidgetIdlePosition;
  CVector3f mCameraPosition;
  CQuaternion mHudLag;
  CQuaternion mInverseHudLag;
  CAudioHandle mDamageSound;
  NCameraFilterMP1::CCameraFilterPass mDamageFilter;
  CGuiWidget* mDamageLight;
  float mDamageTime;
  float mDamageLightPulser;
  float mDamageFilterAmountStart;
  float mDamageFilterAmount;
  float mDamageFilterAmountGain;
  float mTimeSinceDamage; // guess: since the filter was last on
  float mDamagePracticalsStart;
  float mDamagePracticals;
  float mDamagePracticalsGain;
  CVector3f mDamageDirection;
  float mDecoShakeTranslateAmount;
  float mDecoShakeTranslateVelocity;
  CVector3f mDecoShakeTranslate;
  CMatrix3f mDecoShakeRotate;
  CQuaternion mHudLagShakeRotation;
  float mDecoShakeAmountStart;
  float mDecoShakeAmount;
  float mDecoShakeAmountGain;
  int x2b4_;
  rstl::reserved_vector< CTransform4f, 3 > x2b8_;
  float mViewportScaleX;
  float mViewportScaleY;
  CAudioHandle mStaticSoundHigh;
  CAudioHandle mStaticSoundLow;
  float mStaticInterference;
  float mStaticCycleTimerHigh;
  float mStaticCycleTimerLow;
  NCameraFilterMP1::CCameraFilterPass mStaticFilter;
  CHUDMemoParmsMP1 mMemoParms;
  rstl::single_ptr< CStringTableMPT > mMemoStrings;
  int mMemoIndex;
  float mMessageTime;
  float mMessageDelay; // guess: until it begins
  float mCounterAlpha;
  float mCounterGlowTime;
  CGuiModel* mCounterGlowModel;
  bool mMessageRunsInCinematics; // guess
  bool mMessageShown; // guess
  float mLastSfxChars;
  float mMessageTextScale;
  CAudioHandle mFreeLookSound;
  CVector3f mFreeLookDirection;
  float mLookDeltaDot;
  float mFreeLookCycleTimer;
  float mEnergyLowTimer;
  float mEnergyLowPulse;
  float mAButtonPulse;
  CGuiWidget* mBasePivot;
  CGuiWidget* mHelmetPivot;
  CGuiModel* mAutoMapperModel;
  CGuiTextPane* mCounterPane;
  CGuiWidget* mMessageWidget;
  CGuiTextPane* mMessagePane;
  CGuiTextPane* mButtonPane;
  CGuiModel* mNoButtonFrameModel;
  rstl::reserved_vector< SVideoBand, 4 > mVideoBands;
  float mCameraFovs[16];
  float mCameraYs[64];
  float mCameraZs[32];
  float mHelmetFactor;
  // How much of each part is left when the cursor comes near.
  float mRadarCursorAlpha;
  float mMapCursorAlpha; // guess
  float mVisorMenuCursorAlpha;
  float mBeamMenuCursorAlpha;
  float x6c4_;
  float x6c8_;
  float mEnergyCursorAlpha;
  float mLastCursorY; // guess
  TCachedToken< CRenderModel > mCombatVisorModel;
  TCachedToken< CRenderModel > mScanVisorModel;
  TCachedToken< CRenderModel > mXRayVisorModel;
  TCachedToken< CRenderModel > mThermalVisorModel;
  int x738_;
  char x73c_[0x24];
  int x760_[2];
  int mMemoPriority; // guess

  friend struct SSamusHudMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SSamusHudMP1Layout {
  CHECK_OFFSETOF(CSamusHudMP1, mTargetingManager, 0x10);
  CHECK_OFFSETOF(CSamusHudMP1, mSelectedHud, 0x90);
  CHECK_OFFSETOF(CSamusHudMP1, mEnergyInterface, 0xb8);
  CHECK_OFFSETOF(CSamusHudMP1, mCurrentState, 0x110);
  CHECK_OFFSETOF(CSamusHudMP1, mCameraDirection, 0x14c);
  CHECK_OFFSETOF(CSamusHudMP1, mDamageFilter, 0x194);
  CHECK_OFFSETOF(CSamusHudMP1, mDamageDirection, 0x254);
  CHECK_OFFSETOF(CSamusHudMP1, mStaticFilter, 0x368);
  CHECK_OFFSETOF(CSamusHudMP1, mMemoStrings, 0x410);
  CHECK_OFFSETOF(CSamusHudMP1, mCounterGlowModel, 0x430);
  CHECK_OFFSETOF(CSamusHudMP1, mFreeLookSound, 0x444);
  CHECK_OFFSETOF(CSamusHudMP1, mVideoBands, 0x4a8);
  CHECK_OFFSETOF(CSamusHudMP1, mCombatVisorModel, 0x6d8);
  CHECK_OFFSETOF(CSamusHudMP1, x760_, 0x760);
};
#pragma clang diagnostic pop
