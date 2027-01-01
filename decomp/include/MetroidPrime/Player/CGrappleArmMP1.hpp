#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/NMaterialRainMPT.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CEntityMP1;
class CFrustumPlanes;
class CGenDescription;
class CGunControllerMP1;
class CInt32POINodeMP1;
class CModelFlagsMPT;
class CParticleExternalData;
class CParticleGen;
class CParticleSwoosh;
class CRainSplashGenMP1;
class CSceneProxy;
class CStateManager;
class CSwooshDescription;
class IMP1EntityBaseGOC;
class ISkinnedModelSurfaceDataMPT;
class ISlot;

// Samus's left arm with the Grapple Beam.
class CGrappleArmMP1 {
public:
  enum EArmState {
    kAS_IntoGrapple,
    kAS_IntoGrappleIdle,
    kAS_FireGrapple,
    kAS_Three,
    kAS_ConnectGrapple,
    kAS_Five,
    kAS_Connected,
    kAS_Seven,
    kAS_OutOfGrapple,
    kAS_GunControllerAnimation,
    kAS_Done
  };

  CGrappleArmMP1(CStateManager& mgr, IMP1EntityBaseGOC& owner, const CVector3f& scale,
                 rstl::intrusive_ptr< CParticleExternalData >& data);
  ~CGrappleArmMP1();

  void BuildSuitDependencyList();
  void LoadAnimations();
  void AsyncLoadSuit(CStateManager& mgr);
  void LoadSuitPoll(IMP1EntityBaseGOC& owner, CStateManager& mgr);

  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes);
  void Render(const CStateManager& mgr, const CModelFlagsMPT& flags, bool b) const;
  void DrawArmModelWithRain(const CStateManager& mgr, const CModelFlagsMPT& flags) const;
  void RenderGrappleBeam(const CStateManager& mgr) const;
  void UpdateRenderData(float dt, CStateManager& mgr);

  void UpdateState(IMP1EntityBaseGOC& owner, float swingT, float dt, CStateManager& mgr);
  void UpdateSwingAction(float swingT, float dt, CStateManager& mgr);
  bool UpdateGrappleBeam(float dt, const CTransform4f& beamLoc, CStateManager& mgr);
  void UpdateGrappleBeamFX(const CVector3f& beamGunPos, const CVector3f& beamAirPos,
                           CStateManager& mgr);
  void UpdateArmMovement(float dt, CStateManager& mgr, CEntityMP1& entity);
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt);
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr);

  void SetAnimState(EArmState state);
  void SetActive(bool active);
  void Activate(bool active);
  void StopGrappleActivity();
  void GrappleBeamConnected();
  void GrappleBeamDisonnected(); // the game's spelling
  void ResetAuxParams(bool resetGunController);
  void SetCurrentAreaId(CStateManager& mgr, TAreaId area);

  void EnterFreeLook(int gunId, int setId, CStateManager& mgr, CEntityMP1& entity);
  void EnterFidget(CStateManager& mgr, int type, int animSet, int gunId, CEntityMP1& entity);
  void EnterComboFire(int gunId, CStateManager& mgr, CEntityMP1& entity);
  void EnterIdle(CStateManager& mgr, CEntityMP1& entity);
  void EnterStruck(CStateManager& mgr, CEntityMP1& entity, float angle, bool bigStrike,
                   bool notInFreeLook);
  void ReturnToDefault(CStateManager& mgr, CEntityMP1& entity, float dt, bool setState);

  inline EArmState GetAnimState() const { return mAnimState; }
  inline const CTransform4f& GetTransform() const { return mXf; }
  inline void SetTransform(const CTransform4f& xf) { mXf = xf; }
  inline CTransform4f& AuxTransform() { return mAuxXf; }
  inline const CTransform4f& GetAuxTransform() const { return mAuxXf; }
  inline CGunControllerMP1* GunController() const { return mGunController.get(); }
  inline bool GetActive() const { return mActive; }
  inline bool BeamActive() const { return mBeamActive; }
  inline bool IsArmMoving() const { return mArmMoving; }
  inline bool IsGrappling() const { return mIsGrappling; }
  inline bool IsSuitLoading() const { return mSuitLoading; }

private:
  static const CPlayerStateMP1::EPlayerSuit skRenderSuitId[8];
  static float kPhaseDelta;
  static float kAmplitudeHorizontal;
  static float kAmplitudeVertical;
  static float kMetresPerSecond;
  static float gkGrappleMinAmplitudeHorizontal;
  static float gkGrappleMinAmplitudeVertical;

  void SetSkins(); // the name is a guess; the game inlines it

  rstl::ncrc_ptr< CSceneProxy > mSceneProxy;
  TAreaId mAreaId;
  CObjectId mAreaAssetId;
  TUniqueId mOwnerId;
  rstl::optional_object< CModelDataMP1 > mGrappleArmModel;
  rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT > mSurfaceData; // for the rain; nothing at first
  CObjectId mXRayModel;
  CObjectId mThermalModel;
  CModelDataMP1 mGrappleGearModel;
  CModelDataMP1 mGrapNoz1Model;
  CModelDataMP1 mGrapNoz2Model;
  CModelDataMP1 mGrappleGearXRayModel;
  CModelDataMP1 mGrapNoz1XRayModel;
  CModelDataMP1 mGrapNoz2XRayModel;
  CModelDataMP1 mGrappleGearThermalModel;
  CModelDataMP1 mGrapNoz1ThermalModel;
  CModelDataMP1 mGrapNoz2ThermalModel;
  CTransform4f mXf;
  CTransform4f mGrapLocatorXf;
  CTransform4f mGrapNozLoc1Xf;
  CTransform4f mGrapNozLoc2Xf;
  CTransform4f mAuxXf;
  CTransform4f x920_;
  CVector3f mGrapplePointPos;
  CVector3f mScale;
  rstl::single_ptr< CGunControllerMP1 > mGunController;
  rstl::single_ptr< ISlot > mUserEventConnection;
  CAudioHandle mGrappleLoopSfx;
  CAudioHandle mSwooshSfx;
  EArmState mAnimState;
  float mBeamT;
  float mBeamDist;
  float mAnglePhase;
  float mXAmplitude;
  float mZAmplitude;
  rstl::pair< CObjectId, CAudioHandle > mAnimSfx;
  TLockedToken< CGenDescription > mGrappleSegmentDesc;
  TLockedToken< CGenDescription > mGrappleClawDesc;
  TLockedToken< CGenDescription > mGrappleHitDesc;
  TLockedToken< CGenDescription > mGrappleMuzzleDesc;
  TLockedToken< CSwooshDescription > mGrappleSwooshDesc;
  rstl::single_ptr< CParticleGen > mGrappleSegmentGen;
  rstl::single_ptr< CParticleGen > mGrappleClawGen;
  rstl::single_ptr< CParticleGen > mGrappleHitGen;
  rstl::single_ptr< CParticleGen > mGrappleMuzzleGen;
  rstl::single_ptr< CParticleSwoosh > mGrappleSwooshGen;
  rstl::single_ptr< CRainSplashGenMP1 > mRainSplashGenerator;
  CPlayerStateMP1::EPlayerSuit mLoadedSuit;
  int mPitchBend;
  bool mActive : 1;
  bool mBeamActive : 1;
  bool mGrappleHit : 1;
  bool mArmMoving : 1;
  bool mIsGrappling : 1;
  bool mSuitLoading : 1;
  NMaterialRainMPT::SRainMaterialParams mRainParams;

  friend struct SGrappleArmMP1Layout;
};
CHECK_SIZEOF(CGrappleArmMP1, 0xaa0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGrappleArmMP1Layout {
  CHECK_OFFSETOF(CGrappleArmMP1, mGrappleArmModel, 0x28);
  CHECK_OFFSETOF(CGrappleArmMP1, mXRayModel, 0x108);
  CHECK_OFFSETOF(CGrappleArmMP1, mGrappleGearModel, 0x128);
  CHECK_OFFSETOF(CGrappleArmMP1, mXf, 0x830);
  CHECK_OFFSETOF(CGrappleArmMP1, mGrapplePointPos, 0x950);
  CHECK_OFFSETOF(CGrappleArmMP1, mAnimState, 0x980);
  CHECK_OFFSETOF(CGrappleArmMP1, mAnimSfx, 0x998);
  CHECK_OFFSETOF(CGrappleArmMP1, mGrappleSegmentDesc, 0x9b0);
  CHECK_OFFSETOF(CGrappleArmMP1, mGrappleSegmentGen, 0xa28);
  CHECK_OFFSETOF(CGrappleArmMP1, mLoadedSuit, 0xa58);
  CHECK_OFFSETOF(CGrappleArmMP1, mRainParams, 0xa64);
};
#pragma clang diagnostic pop
