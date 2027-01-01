#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAudioSoundEffect;
class CGameObjectComponent;
class ISlot;
template < typename T >
class TLockedToken;

// The GameCube game's sound calls on top of Remastered's.
namespace NMP1AudioUtils {

// What the sounds' settings can depend on.
extern const CDataEnumValue kUserFactor_UnderWater;
extern const CDataEnumValue kUserFactor_Rain;

class CAudioSys {
public:
  static const uchar kMaxVolume;
};

struct C3DEmitterParmData {
  inline C3DEmitterParmData(float maxDist, float fallOff, uint flags, uchar maxVol, uchar minVol)
  : mTransform(CTransform4f::skIdentity)
  , mVelocity(0.f, 0.f, 0.f)
  , mMaxDist(maxDist)
  , mFallOff(fallOff)
  , mFlags(flags)
  , mSfxId(CObjectId::Invalid())
  , mAreaAssetId(CObjectId::Invalid())
  , mEntityId(uint(-1))
  , mMaxVol(maxVol)
  , mMinVol(minVol)
  , x6e_(false)
  , x6f_(false) {}

  CTransform4f mTransform;
  CVector3f mVelocity;
  float mMaxDist;
  float mFallOff;
  uint mFlags;
  CObjectId mSfxId;
  CObjectId mAreaAssetId;
  TUniqueId mEntityId;
  uchar mMaxVol;
  uchar mMinVol;
  bool x6e_;
  bool x6f_;
};
CHECK_SIZEOF(C3DEmitterParmData, 0x70);

class CSfxManager {
public:
  // The names are the GameCube game's, but for the last one.
  enum ESfxChannels { kSC_Invalid = -1, kSC_Default, kSC_Game, kSC_PauseScreen, kSC_Paused = 4 };

  static void SetChannel(ESfxChannels channel);
  static void KillAll(ESfxChannels channel);
  static void SetActiveAreas(const rstl::reserved_vector< TAreaId, 10 >& areas); // of no use any more
  static uint GetEmitterId(const CGameObjectComponent& component);
  static CAudioHandle AddEmitter(C3DEmitterParmData& parms, bool acoustics, bool looped,
                                 short priority, int area);
  static CAudioHandle AddEmitter(const rstl::optional_object< TLockedToken< CAudioSoundEffect > >& sound,
                                 C3DEmitterParmData& parms, bool acoustics, bool looped,
                                 short priority, int area);
  static CAudioHandle AddEmitter(CObjectId id, const CGameObjectComponent& component,
                                 const CTransform4f& xf, const CVector3f& velocity, bool acoustics,
                                 bool looped, short priority, int area);
  static CAudioHandle AddEmitter(CObjectId id, const CGameObjectComponent& component,
                                 const CTransform4f& xf, const CVector3f& velocity, uchar vol,
                                 bool acoustics, bool looped, short priority, int area);
  static CAudioHandle AddEmitter(CObjectId id, const CGameObjectComponent& component,
                                 TUniqueId emitter, const CTransform4f& xf,
                                 const CVector3f& velocity, bool acoustics, bool looped,
                                 short priority, int area);
  static CAudioHandle AddEmitter(CObjectId id, const CGameObjectComponent& component,
                                 TUniqueId emitter, const CTransform4f& xf,
                                 const CVector3f& velocity, uchar vol, bool acoustics, bool looped,
                                 short priority, int area);
  static CAudioHandle AddEmitter(CObjectId id, const CTransform4f& xf, uchar vol, bool acoustics, bool looped);
  static CAudioHandle SfxStart(const CObjectId& id, short vol, short pan, bool acoustics,
                               short priority, bool looped, int area);
  static CAudioHandle SfxStart(const CObjectId& id, const CObjectId& areaId, TUniqueId owner, short vol,
                               short pan, bool acoustics, short priority, bool looped, int area);
  static CAudioHandle SfxStart(const CObjectId& id, const CGameObjectComponent& component,
                               short vol, short pan, bool acoustics, short priority, bool looped,
                               int area);
  // The sound is loaded for `owner`.
  static CAudioHandle SfxStart(const CObjectId& id, const CGameObjectComponent& component,
                               const CObjectId& owner, short vol, short pan, bool acoustics,
                               short priority, bool looped, int area);

  static ESfxChannels mCurrentChannel;

private:
  class CBaseSfxWrapper;
  // The GameCube game kept its sounds here; nothing is put in any more.
  struct CSfxChannel {
    rstl::reserved_vector< CBaseSfxWrapper*, 72 > mSounds;
  };

  static CSfxChannel mChannels[6];
  static bool mDoUpdate;
};

// Music.
class CStreamAudioManager {
public:
  enum ESoftwareChannel : int { kSC_Looped, kSC_OneShot }; // the names are guesses

  static void Update(float dt);
  static void Shutdown();
  static void StopAudio();
  static void ContinueAudio();
  static void StopNonMusicAudio();
  static void StopForegroundAudio();
  static void EnableAudioForIOWin();
  static void DisableAudioForIOWin();
  static int GetGlobalVolume();
  static void SetGlobalVolume(int volume);
  static const CObjectId& GetAreaAssetId();
  static CObjectId GetResourceForFile(const rstl::string& file);
  static bool IsAudioPlayingInChannel(ESoftwareChannel channel);
  static void PlaySoftwareAudio(ESoftwareChannel channel, const rstl::string& file, const CObjectId& area, float fadeIn,
                                float fadeOut, uchar volume, bool music);
  static void StopSoftwareAudio(ESoftwareChannel channel, const rstl::string& file);
  static void FadeInSoftwareAudio(ESoftwareChannel channel, float time);
  static void FadeOutSoftwareAudio(ESoftwareChannel channel, float time);
  static rstl::string GetSoftwareStream(ESoftwareChannel channel);

private:
  static void StopSoftwareNow(ESoftwareChannel channel);
  static void UpdateSoftwareChannel(ESoftwareChannel channel, float dt);
  static float GetTargetVolume(int volume, bool music); // the name is a guess

  static int mGlobalVolume;
  static int mForegroundVolume;
  static bool mEnable;
  static bool mForegroundEnable;
  static int mDisableAudioForIOWinRefCount;
};

extern rstl::single_ptr< ISlot > mUpdateCallback;
extern rstl::single_ptr< ISlot > mShutdownCallback;

// From 0 to 127 to what a CAudioHandle takes.
float ConvertVolume(uchar volume);

// The GameCube game set up its sound chip's echoes here.
void CScriptRoomAcoustics_EnableAuxCallbacks();
void CScriptRoomAcoustics_DisableAuxCallbacks();

} // namespace NMP1AudioUtils
