#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAnimPlaybackParmsMP1;
class CAnimResMPT;
class CCharAnimTime;
class CColor4f;
class CEntityGOC;
class CPASAnimParmData;
class CRandom16;
class CSegId;
class CSkinnedModelSceneNodeProxyMP1;
class CStateManager;
class CStringHashedCase;

// The GameCube game's names; Remastered's has more.
enum EUserEventType {
  kUE_Projectile = 0,
  kUE_EggLay = 1,
  kUE_LoopedSoundStop = 2, // checked
  kUE_AlignTargetPos = 3,
  kUE_AlignTargetRot = 4,
  kUE_ChangeMaterial = 5,
  kUE_Delete = 6,
  kUE_GenerateEnd = 7,
  kUE_DamageOn = 8,
  kUE_DamageOff = 9,
  kUE_AlignTargetPosStart = 10,
  kUE_DeGenerate = 11,
  kUE_Landing = 12,
  kUE_TakeOff = 13,
  kUE_FadeIn = 14,
  kUE_FadeOut = 15,
  kUE_ScreenShake = 16,
  kUE_BeginAction = 17,
  kUE_EndAction = 18,
  kUE_BecomeRagDoll = 19,
  kUE_IkLock = 20,
  kUE_IkRelease = 21,
  kUE_BreakLockOn = 22,
  kUE_BecomeShootThrough = 23,
  kUE_RemoveCollision = 24,
  kUE_ObjectPickUp = 25,
  kUE_ObjectDrop = 26,
  kUE_EventStart = 27,
  kUE_EventStop = 28,
  kUE_Activate = 29,
  kUE_Deactivate = 30,
  kUE_SoundPlay = 31,
  kUE_SoundStop = 32,
  kUE_EffectOn = 33,
  kUE_EffectOff = 34,
  kUE_Shadow = 0x2f // new; the name is a guess: 1 turns the actor's shadow off, 2 on
};

// How far an animation moved its character.
struct CAdvancementDeltas { // the name is the GameCube game's
  inline CAdvancementDeltas()
  : mMoved(false), mPosDelta(CVector3f::skZeroVector), mRotDelta(CQuaternion::sNoRotation) {}
  inline CAdvancementDeltas(const CVector3f& pos, const CQuaternion& rot)
  : mMoved(true), mPosDelta(pos), mRotDelta(rot) {}

  bool mMoved; // guess
  CVector3f mPosDelta;
  CQuaternion mRotDelta;
};
CHECK_SIZEOF(CAdvancementDeltas, 0x20);

class CAnimDataMP1;

// An animation's event as the GameCube game's code wants it. Only made to call it.
class CInt32POINodeMP1 {
public:
  inline CInt32POINodeMP1(const CAnimDataMP1* anim, const CAnimUserNotify* notify, float weight)
  : mAnimData(anim), mNotify(notify), x10_(weight) {}

  // The names of the GameCube game's functions.
  inline int GetValue() const { return mNotify->GetValue(); }
  inline int GetLocator() const { return mNotify->GetNode(); } // guess
  CStringHashedCase GetLocatorNameCopy() const;
  const char* GetLocatorName_cstr() const;

private:
  const CAnimDataMP1* mAnimData;
  const CAnimUserNotify* mNotify;
  float x10_; // 1/60
};
CHECK_SIZEOF(CInt32POINodeMP1, 0x18);

// The GameCube game's CAnimData, now on top of Remastered's characters.
class CAnimDataMP1 {
public:
  enum ETransformMode { kTM_Unknown0, kTM_Unknown1, kTM_Unknown2 };
  // The same as NModelDataMP1's.
  enum EWhichModel : signed char { kWM_Normal, kWM_XRay, kWM_Thermal, kWM_ThermalHot, kWM_Frozen };
  typedef TSignalR< void, CStateManager&, const CInt32POINodeMP1&, EUserEventType, const float >
      TUserEventSignal;
  typedef TFunctorR< void, CStateManager&, const CInt32POINodeMP1&, EUserEventType, const float >
      TUserEventCallback;

  CAnimDataMP1(const rstl::ncrc_ptr< CChar >& character, ETransformMode mode);
  ~CAnimDataMP1();
  static void OnUserEvent(void* self, const CAnimUserNotify& notify);
  void Shutdown(CEntityGOC& entity, CStateManager& mgr);
  CAdvancementDeltas Advance(float dt, const CStateManager& mgr, CRandom16* random);
  void AdvanceEffects(float dt);
  void AdvanceEffectsWithDelay(float dt);
  void AdvanceDelayedEffects();
  rstl::single_ptr< ISlot > ConnectUserEventCallback(const TUserEventCallback& callback,
                                                     CStateManager& mgr);
  void PreRender(const CStateManager& mgr);
  bool IsAnimTimeRemaining(float time) const;
  int GetDefaultState() const;
  bool IsAnimOver() const;
  void SetPlaybackRate(float rate) const;
  void MultiplyPlaybackRate(float rate);
  float GetPlaybackRate() const;
  void SetPhase(float phase);
  void SetEffectState(const rstl::string& name, bool active, CStateManager& mgr);
  void SetEffectComponentExternalParam(const rstl::string& name, int index, float value);
  CTransform4f GetLocatorTransform(int node) const;
  CTransform4f GetLocatorTransform(const CSegId& id) const;
  CTransform4f GetLocatorTransform(const rstl::string& name) const;
  CSegId GetLocatorSegId(const rstl::string& name) const;
  CSegId GetLocatorSegId(const CStringHashedCase& name) const;
  float GetAverageVelocity(int anim) const;
  CAABox GetBoundingBox() const;
  CAABox GetBoundsWS() const;
  CAABox GetCollisionBoundsWSR_LT() const;
  CAABox GetBoundingBox(const CTransform4f& xf) const;
  void InitializeEffects(CStateManager& mgr, TAreaId area, const CVector3f& scale);
  void SetSceneGroupId(uchar id);
  CCharAnimTime GetTimeOfUserEvent(EUserEventType type, const CCharAnimTime& time) const;
  float GetAnimationDuration(int anim) const;
  rstl::optional_object< CObjectId > GetSubCharacterModelIdByName(const CStringHashedCase& name,
                                                                  bool b) const;
  int PickModelIdx(EWhichModel which) const;
  bool HasModelType(EWhichModel which) const;
  CSkinnedModelSceneNodeProxyMP1* PickRenderProxy(EWhichModel which) const;
  CSkinnedModelSceneNodeProxyMP1* PickRenderProxy(const CObjectId& model) const;
  void SetSkinnedModel(const CObjectId& model);
  rstl::optional_object< int > EnableSkinnedModel(const CObjectId& model);
  void SetXRayModel(const CObjectId& model);
  void SetInfraModel(const CObjectId& model);
  void SetFrozenModel(const CObjectId& model);
  bool InitAnim(const CAnimResMPT& res); // whether it plays its first animation
  void SetAnimation(const CAnimPlaybackParmsMP1& parms);
  bool AddAdditiveAnimation(uint anim, float weight, bool active, bool fadeOut);
  void DelAdditiveAnimation(uint anim);
  void SetAdditiveAnimationWeight(int anim, float weight);
  float GetAdditiveAnimationWeight(int anim) const;
  bool IsAdditiveAnimation(uint anim) const;
  bool IsAdditiveAnimationActive(int anim) const;
  void DisableLooping();
  bool ExpectedLoopState(bool loop) const;
  bool GetIsLoop() const;
  void BuildPose();
  int GetCurrentAnimation() const;
  int GetAnimIdByName(const CStringHashedCase& name) const;
  float GetAnimTimeRemainingExt(int channel) const;
  float GetAnimTimeRemaining(bool b) const;
  float GetSecondaryTimeRemaining(int channel) const;
  static CAnimDataMP1* Clone(const CAnimDataMP1& other);
  CVector3f GetPoseOffset(const CSegId& id);
  const void* GetRequiredActiveParamDataBase() const;
  bool HasAnimState(int state) const;
  const CPASAnimState* GetAnimState(int state) const;
  CPASSearchResult FindBestPASAnimation(const CPASAnimParmData& parms, CRandom16& random,
                                        int ignore) const;
  CPASSearchResult FindBestPASAnimation(const CPASAnimParmData& parms, int ignore) const;
  CPASSearchResult FindFirstPASAnimation(const CPASAnimParmData& parms, float weight) const;
  bool CanRenderUnsorted() const;
  void SetModulationColorAllActiveEffects(const CColor4f& color);
  void Particle_SetUpdatesEnabled(bool enable);
  CVector3f Pose_GetFromParentUnrotated(const CSegId& id) const;
  CSegId ConvertAbsToRel(const CSegId& id) const; // -1: none
  void Pose_SetFromParentUnrotated(const CSegId& id, const CVector3f& offset);
  CQuaternion Pose_GetSegRotation(const CSegId& id) const;
  void Pose_SetSegRotation(const CSegId& id, const CQuaternion& rotation);
  CSegId Pose_GetBoneParent(const CSegId& id) const;
  void Pose_BuildTransform(const CSegId& id, CTransform4f& xf);
  void Pose_GetBuiltTransform(const CSegId& id, CTransform4f& xf) const;
  bool Pose_IsLegacy() const;

  // The game inlines these; the names are guesses.
  inline CChar* GetChar() const { return mChar.get(); }
  inline bool IsAnimating() const { return mAnimating; }
  inline void SetIsAnimating(bool animating) { mAnimating = animating; }
  inline bool DelaysEffects() const { return mDelayEffects; }
  inline void SetDelaysEffects(bool delay) { mDelayEffects = delay; }

  static const CStringHashedCase skSkeletonRootStringHashedCase;
  static const char* const skSkeletonRoot;
  static const CStringHashedCase skRelativeRootStringHashedCase;
  static const CStringHashedCase skLegacyRelativeRootStringHashedCase;

private:
  rstl::ncrc_ptr< CChar > mChar;
  rstl::single_ptr< TUserEventSignal > mUserEventSignal;
  ETransformMode mTransformMode;
  int x1c_; // -1
  bool mAnimating;
  bool x21_;
  bool mDelayEffects; // until the actor is drawn
  // Indices of the character's models, and a bit for each that is enabled. The names are guesses.
  rstl::optional_object< int > mXRayModel;
  rstl::optional_object< int > mInfraModel;
  rstl::optional_object< int > mFrozenModel;
  uint mEnabledModels;
  uint mLastPreRender; // the state manager's frame counter then, or -1
  float mEffectsDelay;
};
CHECK_SIZEOF(CAnimDataMP1, 0x48);
typedef rstl::pair< float, int > TWeightedAnimation; // what FindBestPASAnimation finds
CHECK_SIZEOF(TWeightedAnimation, 8);
