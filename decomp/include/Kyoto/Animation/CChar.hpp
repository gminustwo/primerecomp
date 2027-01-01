#pragma once

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimValues.hpp"
#include "Kyoto/Animation/CEventData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAABox;
class CColor4f;
class CCoords;
class CObjectId;
class CPASAnimParmData;
class CParticleGen;
class CStateManager;
class CStringHashedCase;
class CTransform4f;
class CActorInfoProxy;
class CAnimChannel;
class CAnimGraph;
class CAnimPlaybackParms;
class CAnimStopParms;
class CCharConstruct;
class CCharInfo;
class CParticleExternalData;
class CPooledName;
struct CVarNodeId;
class CObjectTag;
class CCharPose;
class CCharRender;
class CCharSolver;
class CCoordsNoScale;
class CSkinnedModelSceneNodeProxy;
class CVector2f;
class CVector3f;
class ICharRenderProxyBuilder;
class IObjectStore;

namespace NAnim {
enum EAttrSpace { kAS_Unknown0, kAS_Unknown1, kAS_Unknown2, kAS_Any }; // the names are guesses
enum EShouldRender { kSR_No, kSR_Yes };
} // namespace NAnim

namespace NParticle {
enum EUpdateFlag { kUF_Default = 0, kUF_Max = 8 };
typedef rstl::enum_bit_field< EUpdateFlag, uchar, kUF_Max > TUpdateFlags;

// What the callers below pass. Each file has its own; the name is a guess.
static inline const TUpdateFlags& DefaultUpdateFlags() {
  static const TUpdateFlags skFlags(1);
  return skFlags;
}
} // namespace NParticle

// The names of the fields are guesses.
class CCharDebugData {
public:
  CCharDebugData(CCharConstruct& construct);
  ~CCharDebugData();
  static bool InitConstruct(CCharConstruct& construct);
  static CCharDebugData* New(CCharConstruct& construct);

  const char* mName;
  bool mRagdoll;
  bool x9_;
};
CHECK_SIZEOF(CCharDebugData, 0x10);

// Whose character it is. The names of the fields are guesses.
class CCharExtData {
public:
  CCharExtData(const CCharConstruct& construct);
  ~CCharExtData();
  static bool InitConstruct(CCharConstruct& construct);
  void InitCharacter(CChar& chr);
  void SetActorProxy(CChar& chr, CActorInfoProxy* proxy); // now owns it

  inline CCharDebugData* DebugData() {
    return mDebugData != 0 ? reinterpret_cast< CCharDebugData* >(reinterpret_cast< char* >(this) + mDebugData) : nullptr;
  }

  long mId; // counts up, no two characters have the same
  TLockedToken< CCharInfo > mInfo;
  uint mOwnerId;
  ushort mDebugData; // where it is from here
  CActorInfoProxy* mProxy;
};
CHECK_SIZEOF(CCharExtData, 0x30);

// An animated character: its channels of animations, skeleton, models, sounds and particles.
class CChar {
public:
  enum EClearEffectsOnDeactivate { kCE_No, kCE_Yes }; // the names of the values are guesses

  CChar(const CCharConstruct& construct);
  virtual ~CChar();
  static bool InitConstruct(CCharConstruct& construct);
  static CChar* New(CCharConstruct& construct);

  bool SetActive(bool active, EClearEffectsOnDeactivate clear);
  void Reset();

  rstl::optional_object< int > GetChannelIdxByName(const CStringHashedCase& name) const;
  CAnimChannel* ChannelByName(const CStringHashedCase& name); // or null
  void SetChannelRate(int channel, float rate);
  void AdvanceEffects(double dt, NParticle::TUpdateFlags flags);
  void BuildPose();
  bool PreRender(NAnim::EShouldRender render);
  void SetDebugName(const char* name);
  void SetOwnerEntityAreaAssetId(const CObjectId& id);
  void InitRenderProxy(IObjectStore& store, const rstl::rc_ptr< ICharRenderProxyBuilder >& builder, bool a);
  bool EnableAudioEvents(bool enable); // whether it has any
  bool EnableParticleEvents(bool enable);
  bool EnableRagdoll(bool enable); // whether it can be one
  bool StopAllLoopedSounds();
  void ClearAllEffects();
  bool PauseLoopedSounds();
  bool UnpauseLoopedSounds();
  bool ClearParticleFx();
  int GetNodeId(const rstl::string& name, NAnim::EAttrSpace space) const;
  int GetNodeIdByName(const CStringHashedCase& name, NAnim::EAttrSpace space) const;
  int GetRealId(const rstl::string& name) const;
  int GetNodeIdByHash(uint hash, NAnim::EAttrSpace space) const;
  rstl::optional_object< bool > GetBoolValue(int node) const;
  bool SetInt32Value(int node, int value);
  bool SetEnumValueById(const CVarNodeId& node, const CGuid& id);
  bool GetInt32Value(int node, int& value) const;
  bool GetReal32Value(int node, float& value) const;
  bool SetReal32Value(int node, float value);
  CTransform4f GetTransform(int node) const;
  int GetCurrentMaterial() const;
  int GetCurrentWorld() const;
  void SetCurrentMaterial(int material);
  void SetCurrentWorld(int world);
  CTransform4f GetModelToWorld() const;
  CVector3f GetOffset(int node) const;
  const CAABox& GetStaticBounds() const; // of the selected model
  const CObjectId& GetOwnerEntityAreaAssetId() const;
  int GetActiveAnchor() const; // the node that moves the character
  void SetActiveAnchor(int node);
  CPASSearchResult FindFirstPASAnimation(const CPASAnimParmData& data, float weight) const;
  CPASSearchResult FindBestPASAnimation(const CPASAnimParmData& data, CRandom16& random, int ignore) const;
  bool FindAnyPASAnimation(int state) const; // whether there is one
  rstl::optional_object< float > GetPASAnimParmWeight(int state, int parm) const;
  bool AdvanceAnim(double dt, CRandom16* random);
  bool PlayAnimation(const CAnimPlaybackParms& parms);
  int PlayAnim(const CAnimPlaybackParms& parms); // the number of what plays it, or -1
  bool StopAnim(const CAnimStopParms& parms);
  bool StopChannel(int channel, const CAnimStopParms& parms); // without an animation the one that plays there
  bool ClearSecondaryAnimations();
  bool IsSecondaryAnimationOver(int anim, float dt) const;
  bool SetAnimRate(int anim, float rate);
  bool ApplyVariables(bool apply);
  bool PlayDefault(bool); // never does
  int GetNumAnimStates() const;
  const char* GetAnimNameById(int anim) const;
  const CPooledName* GetAnimPooledNameById(int anim) const; // or null
  CTime32 FindTimeOfUserEvent_Deprecated(uint event);
  bool EnableLoopingExt(int anim); // whether it is playing
  bool DisableLoopingExt(int anim);
  float SetPlaybackRate(float rate); // the one before
  bool GetPauseAnimation() const;
  void SetPauseAnimation(bool pause);
  bool SetGridParameters(int anim, const CVector2f& parameters); // whether it has a grid
  bool SetSecondaryGridParameters(int anim, const CVector2f& parameters);
  bool IsSecondaryAnimationActive(int anim) const;
  bool PlaySecondaryAnimation(const class CAnimSecondaryPlaybackParms& parms);
  bool DelSecondaryAnimation(int anim, bool blend, bool force); // the parameters' names are guesses
  rstl::optional_object< int > GetRightMostAnimationId() const;
  bool SetPhase(double phase);
  bool IsAnimOverExt(int anim, float dt) const;
  bool IsAnimTimeRemaining(float dt) const;
  rstl::optional_object< float > GetAnimTimeRemaining(bool cycles) const;
  rstl::optional_object< double > GetRightMostAnimationPhase(bool cycles) const;
  float GetAverageVelocity(int anim, const CVector2f* gridParameters) const;
  int GetAnimMetaTypeById(int anim) const;
  int GetStateId(const rstl::string& name) const;
  // Null when it has none; to is where it may be put.
  const CCoordsNoScale* GetAverageMovement(int anim, CCoordsNoScale* to) const;
  float GetAnimationDuration(uint anim, const CVector2f* gridParameters) const;
  rstl::optional_object< double > GetRightMostAnimationCyclePhase() const; // in cycles
  // How far the last advance moves it, if its animations do that. The other one also gives which parts of it count.
  const CCoordsNoScale* GetAdvanceMovement(uchar& parts);
  const CCoordsNoScale* GetAdvanceMovement() const;
  void SetCharToLocal(const CCoords& coords);
  void SetCharToLocalForTarget(const CTransform4f& xf);
  void ResetCharToLocal();

  bool HasEffects() const;
  bool HasNotifyEvents() const;
  bool HasScriptEvents() const;
  bool KeepOnlyDeathEffects(); // false when there are none
  bool AreEffectsDeletable() const; // none of them is still running
  CActorInfoProxy* ActorInfoProxy();
  void InitActorInfoProxy(CActorInfoProxy* proxy); // now owns it
  void ConnectEventSignal(void (*const& function)(void*, const CAnimUserNotify&), void* data);
  void ConnectScriptSignal(void (*const& function)(void*, const CAnimScriptNotify&), void* data);
  void DestroyUserEventSignals();
  SSharedNotifyData* UseSharedNotifyData();

  rstl::ncrc_ptr< CSkinnedModelSceneNodeProxy >& SelectedModelProxy();
  const rstl::ncrc_ptr< CSkinnedModelSceneNodeProxy >& GetSelectedModelProxy() const;
  rstl::optional_object< int > GetSelectedModelIdx() const;
  const char* GetModelNameByIdx(int model);
  bool SelectModelByIdx(int model);
  bool ClearRenderProxy();
  rstl::ncrc_ptr< CSkinnedModelSceneNodeProxy > CreateRenderProxy(IObjectStore& store,
                                                                  const rstl::rc_ptr< ICharRenderProxyBuilder >& builder,
                                                                  int model, bool active);
  bool EnableAuxModel(int model, bool enable);
  bool SetSceneGroupId(uchar id);
  void UpdateRenderBounds();

  CTransform4f GetAbsTransform(int node) const;
  CTransform4f GetLegacyTransform(int id) const;
  CCoords GetRelCoords(int node) const;
  void SetRelCoords(int node, const CCoords& coords);
  bool IsAnimOver(float dt) const;
  float GetPlaybackRate() const;
  bool GetLooping() const;
  void EnableLooping_Deprecated(bool enable);
  void DisableLooping_Deprecated();
  rstl::optional_object< float > GetAnimTimeRemainingExt(int channel, bool cycles) const;
  float GetSecondaryWeight(int anim);
  bool SetSecondaryWeight(int anim, float weight);
  int GetActiveParamDatabaseIdx() const; // -1: none
  const void* GetParameterNodeByIdx(int idx); // a CCharInfo::SAnimParamNode
  rstl::optional_object< int > GetEffectId(const CStringHashedCase& name) const;
  rstl::optional_object< int > GetEffectId(const rstl::string& name) const;
  bool SetLoopingEffectState(int effect, bool active, bool b, const rstl::strong_ptr< CCoords >* coords);
  bool PlayOneShotEffect(int effect, bool b, const rstl::strong_ptr< CCoords >* coords, const int* d);
  CParticleExternalData* ParticleExternalData(); // or null
  const rstl::intrusive_ptr< CParticleExternalData >& GetParticleExternalData() const;
  bool AddProcedural(const rstl::intrusive_ptr< CCharSolver >& solver);
  rstl::intrusive_ptr< CCharSolver > GetProceduralByHash(uint name) const;
  rstl::intrusive_ptr< CCharSolver > GetProcedural(const CStringHashedCase& name) const;
  bool SetModulationColorAllActiveEffects(const CColor4f& color);

  const CObjectTag& GetObjectTag() const; // the information's
  const CObjectId& GetObjectId() const;
  bool GetLocalBindPoseTransform(CTransform4f* xf, int node) const; // never
  const char* GetCharacterName() const; // the selected one's
  const CGuid& GetSubCharacterId() const;
  bool SelectSubCharacter(const CGuid& id);
  bool SelectSubCharacterByName(const CStringHashedCase& name);
  void SetSubCharacterIdx(int idx);
  // These two give the database, or null.
  const void* SelectParamDatabaseByIdx(int idx);
  bool SelectSubCharacterByCRC32(uint crc);
  const void* SelectParamDatabaseBySubCharName_Deprecated(const CStringHashedCase& name);

  // The game inlines it; the name is a guess.
  inline CParticleFxManager* ParticleFx() const {
    const CEventData* events = EventData();
    return events != nullptr ? events->ParticleFx() : nullptr;
  }
  // The same goes for these.
  inline const CCharInfo* GetInfo() const { return mInfo; }
  inline CCharPose* Pose() { return reinterpret_cast< CCharPose* >(reinterpret_cast< char* >(this) + mPose); }
  inline const CCharPose& GetPose() const {
    return *reinterpret_cast< const CCharPose* >(reinterpret_cast< const char* >(this) + mPose);
  }
  inline CCharRender* Render() { return reinterpret_cast< CCharRender* >(reinterpret_cast< char* >(this) + mRender); }

  // What the operations on its variables do. The second one says which kinds of models and the like.
  void SelectSkinByIdx_Internal(int idx, uint node);
  void SelectParamDatabase_Internal(int idx, uint node);
  void SelectSubCharacter_Internal(int idx, uint node);
  rstl::optional_object< int > GetDefaultAnimId() const;
  void MatchStateBits(const CChar& other);

  // Its parts follow it in memory; null for one it doesn't have.
  inline CEventData* EventData() {
    return mEventData != 0 ? reinterpret_cast< CEventData* >(reinterpret_cast< char* >(this) + mEventData) : nullptr;
  }
  inline const CEventData* EventData() const {
    return mEventData != 0 ? reinterpret_cast< const CEventData* >(reinterpret_cast< const char* >(this) + mEventData)
                           : nullptr;
  }
  inline CAnimGraph* Graph() { return reinterpret_cast< CAnimGraph* >(reinterpret_cast< char* >(this) + mAnimGraph); }
  inline const CAnimGraph* GetGraph() const {
    return reinterpret_cast< const CAnimGraph* >(reinterpret_cast< const char* >(this) + mAnimGraph);
  }
  inline CCharExtData* ActorInfo() {
    return reinterpret_cast< CCharExtData* >(reinterpret_cast< char* >(this) + mActorInfo);
  }
  inline const CCharExtData* GetActorInfo() const {
    return reinterpret_cast< const CCharExtData* >(reinterpret_cast< const char* >(this) + mActorInfo);
  }
  inline CCharRender* RenderOrNull() { return mRender != 0 ? Render() : nullptr; }
  inline const CCharRender* GetRender() const {
    return reinterpret_cast< const CCharRender* >(reinterpret_cast< const char* >(this) + mRender);
  }
  inline CRandom16& Random() { return mRandom; }
  inline const CRandom16& GetRandom() const { return mRandom; }
  inline int GetSubCharacterIdx() const { return mSubCharacter; }
  inline bool IsActive() const { return mActive; }

private:
  const CCharInfo* mInfo;
  ushort mAnimGraph;
  ushort mPose;
  ushort mEventData;
  ushort mRender;
  ushort mActorInfo;
  uchar mActive : 1;
  signed char mSubCharacter;
  signed char mStateManagerType;
  CRandom16 mRandom;
};
CHECK_SIZEOF(CChar, 0x28);
CHECK_SIZEOF(rstl::optional_object< int >, 0x8);
