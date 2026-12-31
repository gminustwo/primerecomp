#pragma once

#include "GuiSys/CGuiTextSupport.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAutoMapperMP1.hpp"
#include "Kyoto/CDependencyGroup.hpp"
#include "MetroidPrime/CMessageScreenMP1.hpp"
#include "MetroidPrime/CPauseScreenBackgroundMP1.hpp"
#include "MetroidPrime/CPauseScreenManagerMP1.hpp"
#include "MetroidPrime/CSaveGameInterfaceMP1.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "MetroidPrime/HUD/CSamusHudMP1.hpp"
#include "MetroidPrime/IInGameGuiManager.hpp"
#include "MetroidPrime/NInGameGuiStatesMP1.hpp"
#include "MetroidPrime/Player/CFaceplateDecorationMP1.hpp"
#include "MetroidPrime/Player/CPlayerVisorMP1.hpp"
#include "MetroidPrime/Player/CSamusFaceReflectionMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CArchitectureQueue;
class CFinalInput;
class CGuiCamera;
class CGuiMapWindow;
class CGuiWidget;
class CStateManager;
class CStateManagerGameLogicMP1;

// The display, the map and the pause screen of Prime 1, and the way from one to another. The names are the GameCube
// game's CInGameGuiManager's where it has them.
class CInGameGuiManagerMP1 : public IInGameGuiManager {
public:
  typedef NInGameGuiStatesMP1::EInGameGuiState EInGameGuiState;

  CInGameGuiManagerMP1();
  ~CInGameGuiManagerMP1() override;

  bool CheckBaseLoadComplete() const override;
  bool CheckLoadComplete(CStateManager& mgr) override;

  void StartFadeIn();
  void Draw(const CStateManager& mgr) const;
  bool IsGamePaused() const;
  void PreRender(CStateManager& mgr, bool active);
  void Update(CStateManager& mgr, float dt, CArchitectureQueue& queue, bool active);
  void ApplyHudOptions();
  void ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input, CArchitectureQueue& queue);
  void PauseGame(CStateManager& mgr, EInGameGuiState state);
  void UnpauseGame(CStateManager& mgr);
  void ShowPauseGameHudMessage(CStateManager& mgr, uint message, float time, bool largeText, const CObjectId& sound);
  bool GetIsGameDraw() const;
  inline bool GetIsInSaveUI() const { return mInSaveUI; }

private:
  typedef TToken< CDependencyGroup > TGroupToken;
  typedef rstl::reserved_vector< TGroupToken, 8 > TGroupTokens;

  enum ELoadPhase { kLP_LoadDepsGroup, kLP_PreLoadDeps, kLP_LoadHud, kLP_Done };
  // The messages about playing with the pointer; the names are guesses.
  enum EPointerMessage { kPM_None = -1, kPM_Show, kPM_Shown, kPM_Accepted, kPM_TimedOut };

  static TGroupTokens BuildMyDependencyGroups();
  void InitializeDumpableARAMTextures();
  bool AreAllDependencyGroupsLoaded() const;
  bool AreAllGlobalTokensLoaded() const;
  void BeginStateTransition(EInGameGuiState state, const CStateManager& mgr);
  void DoBeginStateTransition(const CStateManager& mgr);
  void TryCompleteStateTransition(CArchitectureQueue& queue);
  void TryDestroyAreaTexturesIfNecessary(const CStateManager& mgr);
  void UpdateVisorOverlay(const CStateManagerGameLogicMP1& logic);
  void UpdateAutomapper(float dt, const CStateManager& mgr);

  inline bool IsInOrTransitioningTo(EInGameGuiState state) const { return mPrevState == state || mNextState == state; }

  TGroupToken mPreloadGroup;
  rstl::vector< CToken > mPreloadTokens;
  rstl::vector< CToken > mPreloadTextures; // guess: the two types that stay locked
  ELoadPhase mLoadPhase;
  CRandom16 mRandom;
  CFaceplateDecorationMP1 mFaceplateDecoration;
  rstl::single_ptr< CPlayerVisorMP1 > mPlayerVisor;
  rstl::single_ptr< CSamusHudMP1 > mSamusHud;
  rstl::single_ptr< CAutoMapperMP1 > mAutoMapper;
  rstl::single_ptr< CPauseScreenBackgroundMP1 > mPauseScreenBackground;
  rstl::single_ptr< CSamusFaceReflectionMP1 > mSamusReflection;
  rstl::single_ptr< CMessageScreenMP1 > mMessageScreen;
  rstl::single_ptr< CPauseScreenManagerMP1 > mPauseScreen;
  rstl::single_ptr< CSaveGameInterfaceMP1 > mSaveUI;
  TGroupTokens mDependencyGroups;
  rstl::vector< TGroupToken > mExtraGroups; // guess; always empty
  rstl::vector< CToken > mPauseResources;
  rstl::vector< CToken > mGlobalTokens;
  rstl::vector< CToken > mFontTokens;
  rstl::vector< CToken > x1a0_;
  NCameraFilterMP1::CCameraFilterPass mFadeFilter;
  uint mHudMessage;
  float mHudMessageTime;
  bool mHudMessageLargeText;
  CObjectId mHudMessageSound;
  CGuiMapWindow* mMapWindow;
  CGuiCamera* mHudCamera;
  CGuiWidget* mHudFunctional;
  CQuaternion mWidgetOrientation; // the names of these five are guesses
  CVector3f mWidgetPosition;
  CQuaternion x294_;
  CVector3f x2a4_;
  CTransform4f mWidgetTransform;
  EInGameGuiState mPrevState;
  EInGameGuiState mNextState;
  EPointerMessage mPointerMessage;
  float mPointerHeldTime;
  float mPointerMessageTime;
  rstl::string mBillboardTexture;
  CVector2i mBillboardExtent;
  CVector2i mBillboardOffset;
  float mBillboardAlpha;
  CGuiTextSupport mBillboardText;
  int mHelmetVisMode;
  int mEnableTargetingManager;
  int mEnableAutoMapper;
  int mHudVisMode;
  int mEnablePlayerVisor;
  float mVisorStaticAlpha;
  bool mPlayerAlive : 1;
  bool mDeferredTransition : 1;
  bool mInSaveUI : 1;

  friend struct SInGameGuiManagerMP1Layout;
};
CHECK_SIZEOF(CInGameGuiManagerMP1, 0x440);
struct SInGameGuiManagerMP1Layout {
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mLoadPhase, 0x38);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mPlayerVisor, 0x98);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mDependencyGroups, 0xd8);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mFadeFilter, 0x1b0);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mHudMessage, 0x240);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mMapWindow, 0x260);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mWidgetTransform, 0x2b0);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mPrevState, 0x2e0);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mBillboardTexture, 0x2f8);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mBillboardText, 0x328);
  CHECK_OFFSETOF(CInGameGuiManagerMP1, mHelmetVisMode, 0x420);
};
