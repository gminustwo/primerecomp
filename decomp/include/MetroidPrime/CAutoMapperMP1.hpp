#pragma once

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiMapContextSceneNodeProxy.hpp"
#include "GuiSys/CGuiModelSceneNodeProxy.hpp"
#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CAutoMapControllerMP1.hpp"
#include "MetroidPrime/IMapMP1.hpp"
#include "MetroidPrime/NInGameGuiStatesMP1.hpp"
#include "MetroidPrime/NMapUtilsMP1.hpp"
#include "rstl/list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFinalInput;
class CGuiCamera;
class CGuiTextPane;
class CGuiWidget;
class CQuaternion;
class CRenderModel;
class CStateManager;
class CStateManagerGameLogicMP1;
class CVector3f;
class IObjectStore;

// The map: in the corner of the head-up display, of a world and of all worlds, and the way between them.
class CAutoMapperMP1 {
public:
  CAutoMapperMP1(const CStateManager& mgr);
  virtual ~CAutoMapperMP1();

  float GetTransitionLerp() const;
  float GetFrameAlpha() const;
  bool IsFullyInMapScreen() const;
  bool IsInOrTransitioningToMapScreenState() const;
  void Init(const CStateManager& mgr, const CGuiCamera& camera, CQuaternion orientation, const CVector3f& position,
            const rstl::vector< CVector3f >& window);
  bool CheckLoadComplete();
  void Touch(IObjectStore& store, const CObjectId& area, CStateManager& mgr);
  void InitMapSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, IObjectStore& store,
                             const rstl::vector< rstl::rc_ptr< ISceneNodeHandle > >& samus,
                             const rstl::vector< rstl::rc_ptr< ISceneNodeHandle > >& compass);
  void UpdatePulseTime(float dt);
  void UpdateMapScreen(const CStateManager& mgr, float dt);
  void UpdateMapAlphaValues(const CStateManager& mgr, float alpha, NGuiMapFormat::CMapRenderState& state);
  const CObjectId& GetSelectedAreaAssetId() const;
  void UpdateMapRenderData(const CStateManager& mgr, NGuiMapFormat::CMapRenderState& state, bool visible);
  void UpdateMapRefreshData(const CStateManager& mgr, SGuiMapRenderData& data);
  void AddMapHint(int area, const CVector3f& position, float alpha);
  void UpdateSamusIcon(const CStateManager& mgr, const CStateManagerGameLogicMP1& logic);
  void UpdateCompass();
  void Update(float dt, const CStateManager& mgr, const CGuiCamera& camera, float alpha, bool visible);
  void LeaveMapScreen(const CStateManager& mgr);
  void CompleteMapperStateTransition(const CStateManager& mgr);
  void Draw(const CStateManager& mgr) const;
  void ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input);
  bool IsInPlayerControlState() const;
  bool TryEnterMapWorld(const CStateManager& mgr); // false when there is no such world
  void ProcessAutoPilotInstructions(float dt, const CStateManager& mgr);
  void ProcessPlayerControllerInput(const CStateManager& mgr, const CFinalInput& input);
  bool CanLeaveMapScreenImmediately(const CStateManager& mgr) const;
  void CollapseMapToLeaveMapScreen(const CStateManager& mgr);
  void BeginMapperStateTransition(NGuiMapFormat::EState state, const CStateManager& mgr);
  void OnNewInGameGuiState(NInGameGuiStatesMP1::EInGameGuiState state, const CStateManager& mgr);
  const CObjectId& GetCurrWorldAssetId() const;
  bool WantsToLeaveMapScreen(const CStateManager& mgr) const;
  const CObjectId& GetFocusAreaAssetId() const;

  inline NGuiMapFormat::EState GetState() const { return mState; } // the names of these three are guesses
  inline bool IsTransitioning() const { return mState != mLastState; }
  inline bool IsFullyInState(NGuiMapFormat::EState state) const { return mState == state && mLastState == state; }

private:
  enum ELoadPhase { kLP_LoadResources, kLP_LoadUniverse, kLP_Done };
  enum ELeaveState { kLS_Stay, kLS_ShowUniverse, kLS_Collapse, kLS_Leave }; // the names are guesses

  // As the pictures of the sticks and buttons in the instructions are named.
  enum EStickIcon {
    kSI_Idle,
    kSI_Up,
    kSI_UpLeft,
    kSI_Left,
    kSI_DownLeft,
    kSI_Down,
    kSI_DownRight,
    kSI_Right,
    kSI_UpRight
  };
  enum EButtonIcon { kBI_Idle, kBI_Pressed };

  // What is inlined everywhere. The names are guesses.
  inline IMapMP1& Map() { return *mMaps[mState]; }
  inline bool IsInState(NGuiMapFormat::EState state) const { return mState == state && mLastState == state; }
  inline void UpdateLoopedSound(CAudioHandle& handle, CObjectId sound, bool play);

  friend struct SAutoMapperMP1Check;
  typedef rstl::single_ptr< CGuiModelSceneNodeProxy, NSceneNodeProxy::graveyard_traits > TModelProxyPtr;
  typedef rstl::single_ptr< CGuiMapContextSceneNodeProxy, NSceneNodeProxy::graveyard_traits > TMapProxyPtr;

  int mLoadPhase;
  rstl::single_ptr< TCachedToken< CGuiFrame > > mMapScreen;
  CGuiFrame* mLoadedMapScreen;
  TCachedToken< CRenderModel > mMiniMapSamus;
  TCachedToken< CRenderModel > mMapCompass;
  TCachedToken< CRenderModel > mMapCompassShell;
  rstl::reserved_vector< CToken, 9 > mIcons; // by EMappableObjectIcon
  CToken mHintIcon;
  uint mHintStringTable;
  rstl::optional_object< CStringTableMPT > mHintStrings;
  rstl::string mAreaName;
  NGuiMapFormat::CMapRenderState mRenderState;
  NGuiMapFormat::CMapRenderState mLastRenderState;
  CAudioHandle mPanSound;
  CAudioHandle mRotateSound;
  CAudioHandle mZoomSound;
  float mPulseTime;
  float mPulse;
  rstl::list< NMapUtilsMP1::CAutoPilotInstruction > mInstructions;
  rstl::list< NMapUtilsMP1::SDrawableBeacon > mBeacons;
  EStickIcon mRotationIcon;
  EStickIcon mPanIcon;
  EButtonIcon mZoomOutIcon;
  EButtonIcon mZoomInIcon;
  bool mSwitchPressed; // guess
  CGuiTextPane* mAreaNamePane;
  CGuiTextPane* mHintPane;
  CGuiTextPane* mInstructionsPane;
  CGuiTextPane* mLegendPane;
  CGuiWidget* mLeftPane;
  float mLeftPaneHidden; // 0 to 1
  int x3ac_;
  ELeaveState mLeaveState;
  bool mEnteringWorld; // it isn't loaded yet; guess
  rstl::reserved_vector< rstl::ncrc_ptr< IMapMP1 >, 3 > mMaps;
  NGuiMapFormat::EState mState;
  NGuiMapFormat::EState mLastState;
  NGuiMapFormat::CInterpolator mInterpolator;
  TMapProxyPtr mMapNode;
  TModelProxyPtr mSamusNode;
  TModelProxyPtr mCompassNode;
  TModelProxyPtr mCompassShellNode;
  bool mNodesBuilt;
  int mFramesUntilVisible; // guess
  CAutoMapControllerMP1 mController;
};
CHECK_SIZEOF(CAutoMapperMP1, 0x698);
