#include "MetroidPrime/ScriptObjects/CScriptSpecialFunctionMP1.hpp"


#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEnvFxManagerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHUDIOWinMP1.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CScriptLoadUnit.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Components/CRumbleEffectMP1GOC.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NStateManagerLogicDefaults.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

extern "C" char* strncpy(char* dest, const char* src, size_t len);

static const int skNumRingEffects = 5;

// The variables of the effects, one for each ring: how the effects find theirs.
static constexpr CGuid skRingBreakupVars[skNumRingEffects] = {
    CGuid(0xb84afb0d, 0xb18c, 0x4adb, 0x90, 0x32, 0xee, 0xa3, 0x6a, 0x9f, 0x58, 0xb6),
    CGuid(0x59415cc5, 0x934c, 0x413c, 0xae, 0xbc, 0x79, 0xa3, 0x23, 0xba, 0x39, 0x75),
    CGuid(0x448ff2b0, 0x9a57, 0x452c, 0xb4, 0x59, 0x2f, 0xef, 0x0f, 0xaa, 0x32, 0xd1),
    CGuid(0x8a5760f2, 0x6281, 0x43fd, 0x9d, 0xe4, 0x17, 0x93, 0x8b, 0xd1, 0x5f, 0x69),
    CGuid(0xf3d91a2c, 0x8428, 0x42eb, 0x92, 0x9a, 0xa7, 0x7f, 0x8b, 0x1c, 0x62, 0x04),
};
static constexpr CGuid skRingMotionVars[skNumRingEffects] = {
    CGuid(0xe51675c6, 0x0f3e, 0x45cd, 0xa3, 0xed, 0x32, 0x2f, 0xb3, 0x21, 0x73, 0x8d),
    CGuid(0xcbf943e9, 0x9e2f, 0x40fc, 0x96, 0x40, 0x51, 0x2b, 0x4b, 0xe4, 0x2a, 0x16),
    CGuid(0x57a2609a, 0xb8e9, 0x4e2a, 0xa4, 0x9a, 0xd5, 0xd7, 0xf3, 0x8f, 0x82, 0x21),
    CGuid(0x4a6d74b8, 0xe74e, 0x43c2, 0xad, 0xc1, 0xbe, 0x9b, 0x77, 0xbc, 0x8b, 0x69),
    CGuid(0xecee5fc0, 0xc18e, 0x4009, 0xa1, 0x78, 0xaf, 0xea, 0x73, 0xa8, 0x8a, 0xd8),
};
static constexpr CGuid skBreakupVars[skNumRingEffects] = {
    CGuid(0xf5ffd62d, 0x34e5, 0x4efb, 0xa3, 0x81, 0x1c, 0x63, 0x75, 0xd7, 0x2f, 0x98),
    CGuid(0x2291d91d, 0xdba7, 0x4c92, 0x8c, 0x11, 0x90, 0x1b, 0x25, 0x27, 0xd6, 0x70),
    CGuid(0xaf81b57f, 0xd34e, 0x4491, 0x96, 0x40, 0xa6, 0x96, 0x41, 0x5f, 0xd0, 0xd0),
    CGuid(0x8f406f32, 0xd966, 0x4189, 0x8e, 0x17, 0x72, 0xe3, 0x4d, 0x13, 0x50, 0xa7),
    CGuid(0x176578ff, 0xf5a4, 0x4b5f, 0x96, 0x7e, 0x59, 0xbf, 0x04, 0x26, 0xdd, 0xb2),
};

namespace {
// From the lowest ring to the highest.
struct SRingSorter {
  explicit SRingSorter(const CStateManager& mgr) : mMgr(mgr) {}
  bool operator()(const CScriptSpecialFunctionMP1::SRingController& a,
                  const CScriptSpecialFunctionMP1::SRingController& b) const {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mMgr);
    const CActorMP1* const actorA = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(a.mId));
    const CActorMP1* const actorB = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(b.mId));
    if (actorA != nullptr && actorB != nullptr) {
      const float height = actorA->GetTransform().Get(1, 3);
      return height < actorB->GetTransform().Get(1, 3);
    }
    return false;
  }

  const CStateManager& mMgr;
};
struct SRingEffectSorter {
  explicit SRingEffectSorter(const CStateManager& mgr) : mMgr(mgr) {}
  bool operator()(const CScriptSpecialFunctionMP1::SRingEffect& a,
                  const CScriptSpecialFunctionMP1::SRingEffect& b) const {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mMgr);
    const CActorMP1* const actorA = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(a.mRing));
    const CActorMP1* const actorB = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(b.mRing));
    if (actorA != nullptr && actorB != nullptr) {
      const float height = actorA->GetTransform().Get(1, 3);
      return height < actorB->GetTransform().Get(1, 3);
    }
    return false;
  }

  const CStateManager& mMgr;
};
} // namespace

static inline bool StartsWith(const rstl::string& name, const char* text, int length) {
  for (int i = 0; i < length; ++i) {
    if (name.data()[i] != text[i]) {
      return false;
    }
  }
  return true;
}

CScriptSpecialFunctionMP1::CScriptSpecialFunctionMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, ESpecialFunction function, const rstl::string& name, float f1,
    float f2, float f3, float f4, const CVector3f& vec, const CColor4f& color, const CDamageInfoMP1& damageInfo,
    CObjectId area, const CGuid& layer, CPlayerStateMP1::EItemType item, CObjectId sfx1, CObjectId sfx2, CObjectId sfx3,
    TUniqueId rumble)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1())
, mFunction(function)
, mLocatorName(name)
, mFloat1(f1)
, mFloat2(f2)
, mFloat3(f3)
, mFloat4(f4)
, mVector(vec)
, mColor(color)
, mDamageInfo(damageInfo)
, mSpinnerPhase(0.f)
, mSpinnerInitialXf(CTransform4f::skIdentity)
, mShotImpulse(0.f)
, mSfx1(sfx1)
, mSfx2(sfx2)
, mSfx3(sfx3)
, x2e4_(0)
, mSpinImpulse(0.f)
, mVolumeAverage(6, 0.f)
, mChaffTimer(0.f)
, mRingState(kRS_Stopped)
, mRingRotateTarget(0.f, 0.f, 0.f)
, mBreakupTime(0.f)
, mRingReverse(true)
, mLayerArea(area)
, mLayer(layer)
, mItem(item)
, mRumble(rumble)
, mSpinnerInitializedXf(false)
, mSpinnerCanMove(false)
, mSfx2Played(true)
, mSfx3Played(false)
, mMoveSlaves(false)
, mFrustumEntered(false)
, mFrustumExited(false)
, mInFrustum(false)
, mInAreaDamage(false)
, mDoSave(false)
, mPlayerInArea(false)
, mDisplayBillboard(false)
, mIsSubtitle(false) {
  if (mFunction == kSF_HUDTarget) {
    mTouchBounds = CAABox(CVector3f(-1.f, -1.f, -1.f), CVector3f(1.f, 1.f, 1.f));
  } else if (mFunction == kSF_Billboard) {
    // The GameCube game's textures of texts are strings now.
    char text[0x80];
    strncpy(text, mLocatorName.data(), sizeof(text));
    if (text[0] == 'T' && text[1] == 'X' && text[2] == 'T' && text[3] == 'R' && text[4] == '_') {
      text[0] = 'S';
      text[1] = 'T';
      text[2] = 'R';
      text[3] = 'G';
    } else if (mLocatorName.length() == 9 &&
               (StartsWith(mLocatorName, "subtitle", 8) || StartsWith(mLocatorName, "endtitle", 8))) {
      mIsSubtitle = true;
    }
    if (CMessageTableManager::Instance()->StringExists(text)) {
      mLocatorName = CStringExtras::ConvertToANSI(CMessageTableManager::Instance()->GetString(text));
    } else {
      mLocatorName = text;
    }
  }
}

void CScriptSpecialFunctionMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  switch (mFunction) {
  case kSF_PlayerFollowLocator:
    ThinkPlayerFollowLocator(dt, mgr);
    break;
  case kSF_SpinnerController:
    ThinkSpinnerController(dt, mgr, kSCM_Zero);
    break;
  case kSF_ShotSpinnerController:
    ThinkSpinnerController(dt, mgr, kSCM_One);
    break;
  case kSF_ObjectFollowLocator:
    ThinkObjectFollowLocator(dt, mgr);
    break;
  case kSF_ObjectFollowObject:
    ThinkObjectFollowObject(dt, mgr);
    break;
  case kSF_ChaffTarget:
    ThinkChaffTarget(dt, mgr);
    break;
  case kSF_ViewFrustumTester:
    if (mFrustumEntered) {
      mFrustumEntered = false;
      SendScriptMsgs(kSS_Entered, mgr, kSM_None);
    }
    if (mFrustumExited) {
      mFrustumExited = false;
      SendScriptMsgs(kSS_Exited, mgr, kSM_None);
    }
    break;
  case kSF_SaveStation:
    ThinkSaveStation(mgr);
    break;
  case kSF_IntroBossRingController:
    ThinkIntroBossRingController(dt, mgr);
    break;
  case kSF_RainSimulator:
    ThinkRainSimulator(mgr);
    break;
  case kSF_AreaDamage:
    ThinkAreaDamagePlayer(dt, mgr);
    break;
  case kSF_ScaleActor:
    ThinkScaleObject(dt, mgr);
    break;
  case kSF_PlayerInAreaRelay:
    ThinkPlayerInAreaRelay(dt, mgr);
    break;
  case kSF_Billboard:
    if (mDisplayBillboard) {
      SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
      mDisplayBillboard = false;
    }
    break;
  default:
    break;
  }
}

void CScriptSpecialFunctionMP1::ThinkPlayerFollowLocator(float, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->GetTarget());
    if (!ids.HasNext()) {
      continue;
    }
    const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(ids.GetNext()));
    if (actor != nullptr && actor->HasAnimation()) {
      const CTransform4f xf = actor->GetTransform() * actor->GetLocatorTransform(mLocatorName);
      CPlayerMP1* const player = logic.GetPlayer();
      player->SetTransform(xf);
      player->SetVelocityWR(mgr, CVector3f::skZeroVector);
      player->SetAngularVelocityWR(mgr, static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
      player->ClearForcesAndTorques(mgr);
      return;
    }
  }
}

void CScriptSpecialFunctionMP1::ThinkSpinnerController(float dt, CStateManager& mgr, ESpinnerControllerMode mode) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const bool allowWrap = mLocatorName.find(rstl::string_l("AllowWrap")) != rstl::string::npos;
  const bool noBackward = mLocatorName.find(rstl::string_l("NoBackward")) != rstl::string::npos;
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->GetTarget());
    if (!ids.HasNext()) {
      continue;
    }
    CScriptPlatformMP1* const platform = TCastToPtr< CScriptPlatformMP1 >(logic.ObjectById(ids.GetNext()));
    if (platform == nullptr || !platform->HasAnimation()) {
      continue;
    }

    platform->SetControlledAnimation(true);
    if (!mSpinnerInitializedXf) {
      mSpinnerInitialXf = platform->GetTransform();
      mSpinnerInitializedXf = true;
    }

    const float decay = dt * 0.1f * mFloat2;
    const float previous = mSpinnerPhase;
    if (mode == kSCM_Zero) {
      if (mSpinnerCanMove) {
        CPlayerMP1* const player = logic.GetPlayer();
        const bool morphed = player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed;
        const CVector3f velocity = player->GetAngularVelocityOR(mgr);
        const float speed = velocity.IsNormalizable() ? velocity.Magnitude() : 0.f;
        const float impulse = morphed ? speed * 0.025f : 0.f;
        if (impulse > mSpinImpulse) {
          SendScriptMsgs(kSS_Play, mgr, kSM_None);
        }
        mSpinnerPhase += impulse * 0.01f * mFloat1;
        if (!noBackward) {
          mSpinnerPhase -= decay;
        }
        mSpinImpulse = impulse;
      } else if (!noBackward) {
        mSpinnerPhase = previous - (dt + dt);
      }
    } else if (mode == kSCM_One) {
      mSpinnerPhase = previous + mShotImpulse * 0.01f * mFloat1;
      if (!noBackward) {
        mSpinnerPhase -= decay;
        if (__builtin_fabsf(mShotImpulse) < dt) {
          mShotImpulse = 0.f;
        } else {
          mShotImpulse -= mShotImpulse >= 0.f ? dt : -dt;
        }
      }
    }

    if (allowWrap) {
      mSpinnerPhase = fmodf(mSpinnerPhase, 1.f);
      if (mSpinnerPhase < 0.f) {
        mSpinnerPhase += 1.f;
      }
    } else {
      float phase = mSpinnerPhase;
      if (phase <= 0.f) {
        phase = 0.f;
      }
      if (phase > 1.f) {
        phase = 1.f;
      }
      mSpinnerPhase = phase;
    }

    bool moving = true;
    const float movement = mSpinnerPhase - previous;
    if (close_enough(mSpinnerPhase, 1.f)) {
      if (!mSfx3Played) {
        if (mSfx3 != CObjectId::Invalid()) {
          mSfx3Handle = NMP1AudioUtils::CSfxManager::AddEmitter(mSfx3, *GetOwnerGOC(), GetTransform(),
                                                                CVector3f::skZeroVector, true, false, 0x7f, 0);
        }
        mSfx3Played = true;
      }
      SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
      moving = false;
    } else {
      mSfx3Played = false;
    }
    if (close_enough(mSpinnerPhase, 0.f)) {
      if (!mSfx2Played) {
        if (mSfx2 != CObjectId::Invalid()) {
          mSfx2Handle = NMP1AudioUtils::CSfxManager::AddEmitter(mSfx2, *GetOwnerGOC(), GetTransform(),
                                                                CVector3f::skZeroVector, true, false, 0x7f, 0);
        }
        mSfx2Played = true;
      }
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
      moving = false;
    } else {
      mSfx2Played = false;
    }

    mVolumeAverage.GetAverage(); // the GameCube game asked for it here, too
    if (moving) {
      if (mSfx1 != CObjectId::Invalid()) {
        mVolumeAverage.AddValue(movement >= 0.f ? 100.f : 127.f);
        StopLoopedSound(mSfx2Handle);
        StopLoopedSound(mSfx3Handle);
        const CObjectId sfx = mSfx1;
        const CTransform4f& xf = GetTransform();
        const rstl::optional_object< float > volume = mVolumeAverage.GetAverage();
        PlayLoopedSound(mSfx1Handle, sfx, xf, uchar(int(volume.valid() ? *volume : 0.f)), movement >= 0.f ? mFloat4 : 0.f);
      }
    } else {
      StopLoopedSound(mSfx1Handle);
    }

    const float phase = mSpinnerPhase;
    const CAnimDataMP1* const animData = platform->GetAnimationData();
    const float duration = animData->GetAnimationDuration(platform->GetAnimationData()->GetCurrentAnimation());
    platform->AnimationData()->SetPhase(0.f);
    platform->AnimationData()->SetPlaybackRate(1.f);
    const CAdvancementDeltas deltas = platform->UpdateAnimation(phase * duration, mgr, true);
    platform->SetTransform(mSpinnerInitialXf * deltas.mRotDelta.BuildTransform4f(deltas.mPosDelta));

    if (mMoveSlaves) {
      for (const CScriptPlatformMP1::SRiders& slave : platform->GetStaticSlaves()) {
        if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(slave.mId))) {
          actor->SetTransform(platform->GetTransform() * slave.mTransform);
        }
      }
    }
  }
}

void CScriptSpecialFunctionMP1::ThinkObjectFollowLocator(float, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TUniqueId followed = kInvalidUniqueId;
  TUniqueId follower = kInvalidUniqueId;
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    const bool isFollowed = IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true);
    const bool isFollower = IsMP1Connection(mgr, *it, kSS_Play, kSM_Deactivate, true);
    if (!isFollowed && !isFollower) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->GetTarget());
    if (!ids.HasNext()) {
      continue;
    }
    const TUniqueId id = ids.GetNext();
    if (const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id))) {
      if (isFollowed && actor->HasAnimation()) {
        if (!actor->GetActive()) {
          return;
        }
        followed = id;
      } else if (isFollower) {
        follower = id;
      }
    }
  }
  if (follower != kInvalidUniqueId && followed != kInvalidUniqueId) {
    const CActorMP1* const from = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(followed));
    CActorMP1* const to = TCastToPtr< CActorMP1 >(logic.ObjectById(follower));
    if (from != nullptr && to != nullptr) {
      to->SetTransform(from->GetTransform() * from->GetScaledLocatorTransform(mLocatorName));
    }
  }
}

void CScriptSpecialFunctionMP1::ThinkObjectFollowObject(float, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TUniqueId followed = kInvalidUniqueId;
  TUniqueId follower = kInvalidUniqueId;
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    const bool isFollowed = IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true);
    const bool isFollower = IsMP1Connection(mgr, *it, kSS_Play, kSM_Deactivate, true);
    if (!isFollowed && !isFollower) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->GetTarget());
    if (!ids.HasNext()) {
      continue;
    }
    const TUniqueId id = ids.GetNext();
    if (const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id))) {
      if (isFollowed) {
        if (!actor->GetActive()) {
          return;
        }
        followed = id;
      } else if (isFollower) {
        follower = id;
      }
    }
  }
  const CActorMP1* const from = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(followed));
  CActorMP1* const to = TCastToPtr< CActorMP1 >(logic.ObjectById(follower));
  if (from != nullptr && to != nullptr) {
    to->SetTransform(from->GetTransform());
  }
}

void CScriptSpecialFunctionMP1::ThinkChaffTarget(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TEntityList nearList;
  const CVector3f offset(5.f, 5.f, 5.f);
  const CVector3f min = GetTranslation() - offset;
  const CAABox box(min, GetTranslation() + offset);
  logic.BuildNearList(nearList, box, CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Projectile)), nullptr);
  for (int i = 0; i < nearList.size(); ++i) {
    CEnergyProjectileMP1* const projectile = TCastToPtr< CEnergyProjectileMP1 >(logic.ObjectById(nearList[i]));
    if (projectile == nullptr || projectile->GetHomingTargetId() != GetUniqueId()) {
      continue;
    }
    projectile->SetExplodeAtOnce(true);
    if (logic.GetPlayer()->GetAreaId() == GetAreaId()) {
      logic.GetPlayer()->SetHudDisable(mFloat2, 0.5f, 2.5f, CPlayerMP1::kHD_Default);
      mChaffTimer = mFloat1;
      NCameraFilterMP1::CCameraFilterPass& filter =
          logic.CameraFilterPass(CStateManagerGameLogicMP1::kCFS_Seven);
      filter.SetFilter(NCameraFilterMP1::CCameraFilterPass::kFT_Blend,
                       NCameraFilterMP1::CCameraFilterPass::kFS_Fullscreen, 0.f, CColor4f(1.f, 1.f, 1.f, 1.f),
                       rstl::optional_object< CToken >(),
                       rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
      filter.DisableFilter(0.1f);
    }
  }

  mChaffTimer = CMath::FastMax(0.f, mChaffTimer - dt);
  if (mChaffTimer != 0.f && logic.GetPlayer()->GetAreaId() == GetAreaId()) {
    float magnitude = mFloat3 * (mChaffTimer * 0.5f / mFloat1 + 0.5f);
    if (mChaffTimer < 1.f) {
      magnitude *= mChaffTimer;
    }
    logic.PlayerState()->StaticInterference().AddSource(GetUniqueId(), magnitude, 0.5f);
    if (logic.PlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Thermal) {
      logic.GetPlayer()->AddOrbitDisableSource(mgr, GetUniqueId());
      return;
    }
  }
  logic.GetPlayer()->RemoveOrbitDisableSource(GetUniqueId());
}

void CScriptSpecialFunctionMP1::ThinkSaveStation(CStateManager& mgr) {
  if (!mDoSave) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetDesiredPauseScreen() != CStateManagerGameLogicMP1::kPS_SaveGame) {
    mDoSave = false;
    SendScriptMsgs(logic.GetInSaveUI() ? kSS_MaxReached : kSS_Zero, mgr, kSM_None);
  }
}

void CScriptSpecialFunctionMP1::ThinkIntroBossRingController(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (int i = 0; i < mRings.size(); ++i) {
    if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(mRings[i].mId))) {
      CTransform4f xf = actor->GetTransform();
      xf.RotateLocalY(CRelAngle::FromDegrees(mRings[i].mRotateSpeed * dt));
      actor->SetTransform(xf);
    }
  }

  if (mRingState == kRS_Rotate) {
    mRingRotateTarget =
        CQuaternion::AxisAngle(static_cast< const CUnitVector3f& >(CVector3f::skUpVector),
                               CRelAngle::FromDegrees((mRingReverse ? mFloat1 : -mFloat1) * dt))
            .Transform(mRingRotateTarget);
    bool allReachedTarget = true;
    for (int i = 0; i < mRings.size(); ++i) {
      if (mRings[i].mReachedTarget) {
        continue;
      }
      if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(mRings[i].mId))) {
        const CTransform4f& actorXf = actor->GetTransform();
        CVector3f forward(actorXf.Get(0, 2), 0.f, actorXf.Get(2, 2));
        forward.Normalize();
        const float angle =
            float(acos(double(CMath::Clamp(-1.f, CVector3f::Dot(forward, mRingRotateTarget), 1.f))));
        const float limit = (__builtin_fabsf(mRings[i].mRotateSpeed) + mFloat1) / 30.f;
        if (!(limit * (1.f / 360.f) * 6.2831855f >= angle)) {
          allReachedTarget = false;
          break;
        }
        CTransform4f xf = CTransform4f::LookAt(CVector3f::skZeroVector, mRingRotateTarget, CVector3f::skUpVector,
                                               1.9073486e-06f);
        xf.SetTranslation(actor->GetTranslation());
        actor->SetTransform(xf);
        mRings[i].mRotateSpeed = mRingReverse ? mFloat1 : -mFloat1;
        mRings[i].mReachedTarget = true;
      }
    }
    if (allReachedTarget) {
      SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
      mRingState = kRS_Stopped;
      for (int i = 0; i < mRings.size(); ++i) {
        mRings[i].mReachedTarget = false;
      }
    }
  } else if (mRingState == kRS_Breakup && !close_enough(mFloat4, 0.f)) {
    mBreakupTime = CMath::FastMin(mBreakupTime + dt, mFloat4);
    if (!close_enough(mBreakupTime, mFloat4)) {
      const float t = mBreakupTime * FastReciprocalF(mFloat4);
      for (const SRingEffect& effect : mRingEffects) {
        if (CScriptEffectMP1* const ring = TCastToPtr< CScriptEffectMP1 >(logic.ObjectById(effect.mRing))) {
          ring->SetExternalVariable(effect.mRingBreakup, t);
        }
        if (CScriptEffectMP1* const breakup = TCastToPtr< CScriptEffectMP1 >(logic.ObjectById(effect.mBreakup))) {
          breakup->SetExternalVariable(effect.mBreakupBreakup, t);
        }
      }
    } else {
      for (const SRingController& ring : mRings) {
        if (CEntityMP1* const entity = TCastToPtr< CEntityMP1 >(logic.ObjectById(ring.mId))) {
          entity->SetActive(false);
        }
      }
      for (const SRingEffect& effect : mRingEffects) {
        logic.DeleteObjectRequest(effect.mRing);
        logic.DeleteObjectRequest(effect.mBreakup);
      }
      SetActive(false);
    }
  }

  if (GetActive()) {
    for (SRingEffect& effect : mRingEffects) {
      if (!CParticleVariablesDescription::IsHandleValidInternal(effect.mRingMotion.mIdx)) {
        continue;
      }
      CScriptEffectMP1* const ringEffect = TCastToPtr< CScriptEffectMP1 >(logic.ObjectById(effect.mRing));
      if (ringEffect == nullptr) {
        continue;
      }
      const SRingController& ring = mRings[int(&effect - mRingEffects.data())];
      const CScriptPlatformMP1* const platform = TCastToPtr< CScriptPlatformMP1 >(logic.ObjectById(ring.mId));
      float rate = 2.5f;
      if (platform == nullptr || close_enough(platform->GetVelocityWR(mgr).GetY(), 0.f)) {
        if (mRingState == kRS_Stopped || ring.mReachedTarget) {
          rate = -2.5f;
        }
      }
      effect.mMotion = CMath::Clamp(0.f, effect.mMotion + rate * dt, 1.f);
      ringEffect->SetExternalVariable(effect.mRingMotion, effect.mMotion);
    }
  }
}

void CScriptSpecialFunctionMP1::ThinkRainSimulator(CStateManager& mgr) {
  if (float(uint(mgr.GetFrameCount()) % 3600) / 3600.f < 0.5f) {
    SendScriptMsgs(kSS_MaxReached, mgr, kSM_None);
  } else {
    SendScriptMsgs(kSS_Zero, mgr, kSM_None);
  }
}

void CScriptSpecialFunctionMP1::ThinkAreaDamagePlayer(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* const player = logic.GetPlayer();
  const bool outside = player->GetAreaId() != GetAreaId();
  const bool immune = logic.GetPlayerState()->GetCurrentSuitRaw() > CPlayerStateMP1::kPS_Power;
  if (mInAreaDamage) {
    if (outside || immune) {
      mInAreaDamage = false;
      logic.GetPlayer()->PopSustainedDamage(mgr);
      SendScriptMsgs(kSS_Exited, mgr, kSM_None);
      logic.SetIsFullThreat(false);
      return;
    }
  } else {
    if (outside || immune) {
      return;
    }
    mInAreaDamage = true;
    logic.GetPlayer()->PushSustainedDamage(mgr);
    SendScriptMsgs(kSS_Entered, mgr, kSM_None);
    logic.SetIsFullThreat(true);
  }

  const float damage = mFloat1 * dt / gpGameState->GetDamageMultiplier();
  const CDamageInfoMP1 info(CWeaponModeMP1(kWT_Heat), damage, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                            CDataEnumValue::Invalid(), true);
  logic.ApplyDamage(mgr, GetUniqueId(), player->GetUniqueId(), GetUniqueId(), info,
                    NStateManagerLogicDefaults::default_damage_filter(),
                    NStateManagerLogicDefaults::default_knockback_dir(), rstl::optional_object< CVector3f >(), true);
}

void CScriptSpecialFunctionMP1::ThinkScaleObject(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float delta = mFloat1 * dt;
  const float limit = mFloat2;
  for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
      continue;
    }
    CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(logic.GetIdForScript(it->GetTarget())));
    if (actor == nullptr || !actor->HasModelData()) {
      continue;
    }
    CModelDataMP1* const model = actor->ModelData();
    const CVector3f& old = model->GetScale();
    CVector3f scale(delta + old.GetX(), delta + old.GetY(), delta + old.GetZ());
    if (delta > 0.f) {
      scale = CVector3f(CMath::FastMin(scale.GetX(), limit), CMath::FastMin(scale.GetY(), limit),
                        CMath::FastMin(scale.GetZ(), limit));
    } else {
      scale = CVector3f(CMath::FastMax(scale.GetX(), limit), CMath::FastMax(scale.GetY(), limit),
                        CMath::FastMax(scale.GetZ(), limit));
    }
    if (model->GetAnimationData() != nullptr) {
      model->SetEntityScale(CScale3f(scale), *actor->GetOwnerGOC()->EntityGOC());
    } else if (!close_enough(scale, model->GetScale(), 0.0001f)) {
      model->SetScale(scale);
    }
  }
}

void CScriptSpecialFunctionMP1::ThinkPlayerInAreaRelay(float, CStateManager& mgr) {
  if (GameLogicMP1(mgr).GetPlayer()->GetAreaId() == GetAreaId()) {
    if (!mPlayerInArea) {
      mPlayerInArea = true;
      SendScriptMsgs(kSS_Entered, mgr, kSM_None);
    }
  } else if (mPlayerInArea) {
    mPlayerInArea = false;
    SendScriptMsgs(kSS_Exited, mgr, kSM_None);
  }
}

void CScriptSpecialFunctionMP1::OnPostThink(float dt, CStateManager& mgr) {
  if (GetActive() && mFunction == kSF_ObjectFollowLocatorPostThink) {
    ThinkObjectFollowLocator(dt, mgr);
  }
}

void CScriptSpecialFunctionMP1::PreRender(CStateManager&, const CFrustumPlanes& frustum) {
  if (mFunction == kSF_ViewFrustumTester && GetActive()) {
    const bool visible = frustum.PointInFrustumPlanes(GetTranslation());
    if (visible != mInFrustum) {
      if (visible) {
        mFrustumEntered = true;
      } else {
        mFrustumExited = true;
      }
      mInFrustum = visible;
    }
  }
}

void CScriptSpecialFunctionMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (msg == kSM_Deactivate && GetActive() && mFunction == kSF_Billboard) {
    logic.ClearBillboardParams();
    mDisplayBillboard = false;
  }
  CActorMP1::AcceptScriptMsg(msg, id, mgr);
  if (msg == kSM_InitializedInArea && mFunction == kSF_ChaffTarget) {
    AddMaterial(kMT_Target, mgr);
  }
  if (mFunction == kSF_ObjectFollowLocatorPostThink) {
    if (msg == kSM_Deleted) {
      mPostThink.reset();
    } else if (msg == kSM_Registered) {
      mPostThink = logic.ConnectPostThink(TFunctorR< void, const float, CStateManager& >(
          this, &CScriptSpecialFunctionMP1::OnPostThink));
    }
  }
  if (!GetActive()) {
    return;
  }

  switch (mFunction) {
  case kSF_SpinnerController:
    if (msg == kSM_Deactivate) {
      StopLoopedSound(mSfx1Handle);
    } else if (msg == kSM_Stop) {
      mSpinnerCanMove = false;
    } else if (msg == kSM_Play) {
      mSpinnerCanMove = true;
      logic.GetPlayer()->SetAngularVelocityWR(mgr, static_cast< const CAxisAngle& >(CVector3f::skZeroVector));
    }
    break;

  case kSF_InventoryActivator:
    if (msg == kSM_Action) {
      SendScriptMsgs(logic.GetPlayerState()->HasPowerUp(mItem) ? kSS_Zero : kSS_MaxReached, mgr, kSM_None);
    }
    break;

  case kSF_MapStation:
    if (msg == kSM_Action) {
      logic.MapWorldInfo()->SetMapStationUsed(true);
      if (logic.GetWorld()->IHasMapWorld()) {
        const CMapWorldMP1* const mapWorld = logic.GetWorld()->GetMapWorld();
        mapWorld->RecalculateWorldSphere(mgr, *logic.GetMapWorldInfo(), *logic.GetWorld());
      }
      logic.SetDesiredPauseScreen(CStateManagerGameLogicMP1::kPS_MapScreen);
    }
    break;

  case kSF_SaveStation:
    if (msg == kSM_Action) {
      logic.PlayerState()->IncrPickUp(CPlayerStateMP1::kIT_EnergyTanks, 1);
      logic.SetDesiredPauseScreen(CStateManagerGameLogicMP1::kPS_SaveGame);
      mDoSave = true;
    }
    break;

  case kSF_IntroBossRingController:
    if (mRingState != kRS_Breakup) {
      switch (msg) {
      case kSM_InitializedInArea: {
        mRings.reserve(skNumRingEffects);
        mRingEffects.assign(skNumRingEffects, SRingEffect());
        for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
          if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
            continue;
          }
          const TUniqueId target = it->GetTarget().mUniqueId;
          if (const CScriptEffectMP1* const effect =
                  TCastToConstPtr< CScriptEffectMP1 >(logic.GetObjectById(target))) {
            for (int i = 0; i < skNumRingEffects; ++i) {
              const SParticleVarRealHandle handle = effect->GetReal32ExternalVariableHandle(skRingBreakupVars[i]);
              if (CParticleVariablesDescription::IsHandleValidInternal(handle.mIdx)) {
                mRingEffects[i].mRing = effect->GetUniqueId();
                mRingEffects[i].mRingBreakup = handle;
                mRingEffects[i].mRingMotion = effect->GetReal32ExternalVariableHandle(skRingMotionVars[i]);
                break;
              }
            }
            for (int i = 0; i < skNumRingEffects; ++i) {
              const SParticleVarRealHandle handle = effect->GetReal32ExternalVariableHandle(skBreakupVars[i]);
              if (CParticleVariablesDescription::IsHandleValidInternal(handle.mIdx)) {
                mRingEffects[i].mBreakup = effect->GetUniqueId();
                mRingEffects[i].mBreakupBreakup = handle;
                break;
              }
            }
          } else if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(target))) {
            mRings.reserve(ulong(long(mRings.size()) + 1));
            mRings.push_back(SRingController(target, 0.f, false));
            actor->RemoveMaterial(kMT_Occluder, mgr);
          }
        }
        rstl::sort(mRings.begin(), mRings.end(), SRingSorter(mgr));
        rstl::sort(mRingEffects.begin(), mRingEffects.end(), SRingEffectSorter(mgr));
        for (int i = 0; i < mRings.size(); ++i) {
          mRings[i].mRotateSpeed = mRingReverse ? mFloat1 : -mFloat1;
          mRings[i].mReachedTarget = false;
        }
        break;
      }
      case kSM_Play:
        mBreakupTime = 0.f;
        mRingState = kRS_Breakup;
        break;
      case kSM_Action:
        RingScramble(mgr);
        break;
      case kSM_SetToZero: {
        mRingState = kRS_Rotate;
        const CVector3f position = GetTranslation();
        const CVector3f player = logic.GetPlayer()->GetTranslation();
        mRingRotateTarget = CVector3f(position.GetX() - player.GetX(), 0.f, position.GetZ() - player.GetZ());
        mRingRotateTarget.Normalize();
        break;
      }
      default:
        break;
      }
    }
    break;

  case kSF_ShotSpinnerController:
    if (msg == kSM_Increment) {
      float impulse = __builtin_fminf(mShotImpulse + 1.f, 1.f);
      if (impulse <= 0.f) {
        impulse = 0.f;
      }
      mShotImpulse = impulse;
      SendScriptMsgs(kSS_Play, mgr, kSM_None);
    } else if (msg == kSM_SetToMax) {
      mShotImpulse = mFloat3;
      SendScriptMsgs(kSS_Play, mgr, kSM_None);
    } else if (msg == kSM_SetToZero) {
      mShotImpulse = mFloat3 * -0.5f;
    }
    break;

  case kSF_EscapeSequence:
    if (msg == kSM_Action && mFloat1 >= 0.f) {
      logic.ResetEscapeSequenceTimer(mFloat1);
    }
    break;

  case kSF_BossEnergyBar:
    if (msg == kSM_Increment) {
      logic.SetEnergyBarActorInfo(id, mFloat1, CStateManagerGameLogicMP1::EBossType(int(mFloat2)), true);
    } else if (msg == kSM_Decrement) {
      logic.SetEnergyBarActorInfo(kInvalidUniqueId, 0.f, CStateManagerGameLogicMP1::kBT_None, true);
    }
    break;

  case kSF_EndGame:
    if (msg == kSM_Action) {
      CHUDIOWinMP1* const hud = static_cast< CHUDIOWinMP1* >(CHUDIOWin::Instance());
      if (mLocatorName.find(rstl::string_l("DemoCompleted")) == rstl::string::npos) {
        const int percentage = GameLogicMP1(mgr).GetPlayerState()->GetCurrItemPercentage();
        CHUDIOWinMP1::EGameResult result = percentage > 99 ? CHUDIOWinMP1::kGR_WinBest : CHUDIOWinMP1::kGR_WinGood;
        if (percentage < 75) {
          result = CHUDIOWinMP1::kGR_WinBad;
        }
        hud->SetGameResult(result);

        bool newHardModeItems;
        bool newItems;
        CSystemStateMP1& systemState = gpGameState->SystemState();
        CGameOptionsMP1& options = gpGameState->GameOptions();
        if (systemState.IsMetroidPrimeCompleted()) {
          if (systemState.IsHardModeCompleted() || gpGameState->GetDifficulty() != CGameStateMP1::kD_Hard) {
            newHardModeItems = false;
          } else {
            newHardModeItems = true;
            systemState.SetIsHardModeCompleted(true);
            static const int kItems[] = {0x22, 0x28, 0x2e, 0x34, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c};
            for (const int item : kItems) {
              options.SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(item),
                                               NGalleryItemsMP1::EGalleryItemState(1));
            }
          }
          newItems = false;
        } else {
          newItems = true;
          systemState.SetIsMetroidPrimeCompleted(true);
          options.SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(0x3c),
                                           NGalleryItemsMP1::EGalleryItemState(1));
          options.SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(0x3b),
                                           NGalleryItemsMP1::EGalleryItemState(1));
          newHardModeItems = options.GetIsExtrasAlertsOn();
        }
        const int items = logic.GetPlayerState()->GetCurrItemPercentage();
        const CStateManager& constMgr = mgr;
        hud->SetCompletion(items, constMgr.GetGameState().GetTotalPlayTime(), newHardModeItems, newItems);
      } else {
        CAudioManager::ForceStopAllSounds();
        hud->SetGameResult(CHUDIOWinMP1::kGR_DemoCompleted);
      }
      logic.SetXc10_1(true);
    }
    break;

  case kSF_HUDFadeIn:
    if (msg == kSM_Action) {
      logic.GetPlayer()->SetHudDisable(mFloat1, 0.f, 0.5f, CPlayerMP1::kHD_NoVisorSelect);
    }
    break;

  case kSF_CinematicSkip:
    if (msg == kSM_Increment) {
      if (CanSkipCinematic(mgr)) {
        logic.SetCinematicSkipObject(GetUniqueId());
      }
    } else if (msg == kSM_Decrement) {
      logic.SetCinematicSkipObject(kInvalidUniqueId);
      mgr.GameState().SetCinematicSkippable(GetOwnerGOC()->GetInstanceData().mEditorId, true);
    }
    break;

  case kSF_ScriptLayerController:
    if ((msg == kSM_Decrement || msg == kSM_Increment) && mLayerArea != CObjectId::Invalid() &&
        mLayer != CGuid::skInvalidGuidBase) {
      mgr.GameState().UniverseState().SetEnvironmentVar(mLayerArea, mLayer, msg == kSM_Increment,
                                                        CScriptLoadUnit::skLoadUnitEnvVarName, 0, 1, 0, 2);
    }
    break;

  case kSF_AreaDamage:
    if ((msg == kSM_Deleted || msg == kSM_Deactivate) && mInAreaDamage) {
      mInAreaDamage = false;
      logic.GetPlayer()->PopSustainedDamage(mgr);
      logic.SetIsFullThreat(false);
    }
    break;

  case kSF_RedundantHintSystem: {
    CRedundantHintManagerMP1& hints = gpGameState->RedundantHintManager();
    switch (msg) {
    case kSM_Decrement:
      hints.DecrementHint(mLocatorName);
      break;
    case kSM_Increment:
      hints.IncrementHint(mLocatorName);
      break;
    case kSM_Start:
      hints.SetOnHold(false);
      break;
    case kSM_Stop:
      hints.SetOnHold(true);
      break;
    case kSM_Action:
      hints.ActivateHint(mLocatorName);
      break;
    default:
      break;
    }
    break;
  }

  case kSF_DropBomb:
    if (msg == kSM_Action) {
      CPlayerGunMP1* const gun = logic.GetPlayer()->PlayerGun();
      if (mFloat1 >= 1.f) {
        gun->DropBomb(CPlayerGunMP1::kBW_PowerBomb, mgr);
        if (mFloat2 >= 1.f) {
          if (CEntityMP1* const bomb = logic.ObjectById(logic.GetPlayer()->GetPlayerGun()->GetPowerBombId())) {
            // CPowerBombMP1 isn't known yet.
            reinterpret_cast< uchar* >(bomb)[0x348] |= 0x20;
          }
        }
      } else {
        gun->DropBomb(CPlayerGunMP1::kBW_Bomb, mgr);
      }
    }
    break;

  case kSF_MissileStation:
    if (msg == kSM_Action) {
      CPlayerStateMP1* const state = logic.PlayerState();
      state->SetPickup(CPlayerStateMP1::kIT_Missiles,
                       logic.PlayerState()->GetItemCapacity(CPlayerStateMP1::kIT_Missiles));
    }
    break;

  case kSF_Billboard: {
    const float x = mFloat1 / mgr.DisplayManager()->GetAspectRatio();
    if (msg == kSM_Increment) {
      const CGameOptionsMP1& options = gpGameState->GetGameOptions();
      const bool shown = !mIsSubtitle || (options.GetNarrationMode() != CGameOptionsMP1::kNM_Off &&
                                          options.GetSubtitleMode() == CGameOptionsMP1::kSM_On);
      logic.SetBillboardParams(shown ? mLocatorName : rstl::string(), CVector2i(int(x), int(mFloat2)),
                               CVector2i(int(mFloat3), int(mFloat4)));
      mDisplayBillboard = true;
    } else if (msg == kSM_Decrement) {
      logic.SetBillboardParams(rstl::string(), CVector2i(int(x), int(mFloat2)),
                               CVector2i(int(mFloat3), int(mFloat4)));
      mDisplayBillboard = false;
    }
    break;
  }

  case kSF_PlayerInAreaRelay:
    if ((msg == kSM_Action || msg == kSM_SetToZero) && logic.GetPlayer()->GetAreaId() == GetAreaId()) {
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
    }
    break;

  case kSF_HUDTarget:
    if (msg == kSM_Increment) {
      AddMaterial(kMT_Target, kMT_RadarObject, mgr);
    } else if (msg == kSM_Decrement) {
      RemoveMaterial(kMT_Target, kMT_RadarObject, mgr);
    }
    break;

  case kSF_FogFader: {
    const float speed = mFloat2;
    if (msg == kSM_Increment) {
      logic.GetCameraManager()->SetWaterFogScale(mFloat1, speed);
    } else if (msg == kSM_Decrement) {
      logic.GetCameraManager()->SetWaterFogScale(1.f, speed);
    }
    break;
  }

  case kSF_EnterLogbook:
    if (msg == kSM_Action) {
      logic.SetDesiredPauseScreen(CStateManagerGameLogicMP1::kPS_LogBook);
    }
    break;

  case kSF_PowerBombStation:
    if (msg == kSM_Action) {
      CPlayerStateMP1* const state = logic.PlayerState();
      state->SetPickup(CPlayerStateMP1::kIT_PowerBombs,
                       logic.PlayerState()->GetItemCapacity(CPlayerStateMP1::kIT_PowerBombs));
    }
    break;

  case kSF_Ending:
    if (msg == kSM_Action && ClassifyEnding(mgr) == int(mFloat1)) {
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
    }
    break;

  case kSF_FusionRelay:
    if (msg == kSM_Action && logic.GetPlayerState()->IsRenderFusionSuit()) {
      SendScriptMsgs(kSS_Zero, mgr, kSM_None);
    }
    break;

  case kSF_RadialDamage:
    if (msg == kSM_Action) {
      CDamageInfoMP1 info = mDamageInfo;
      info.SetRadius(mFloat1);
      const CMaterialFilterMP1 filter = close_enough(info.GetDamage(), 0.f) && close_enough(info.GetRadiusDamage(), 0.f)
                                            ? NStateManagerLogicDefaults::knockback_only_damage_filter()
                                            : NStateManagerLogicDefaults::default_damage_filter();
      logic.ApplyDamageToWorld(mgr, GetUniqueId(), *this, GetTranslation(), info, filter);
    }
    break;

  case kSF_EnvFxDensityController:
    if (msg == kSM_Action) {
      logic.GetEnvFxManager()->FadeDensity(mFloat1, int(mFloat2));
    }
    break;

  case kSF_RumbleEffect:
    if (msg == kSM_Action) {
      const uint effect = uint(int(mFloat2));
      if (effect < 5) {
        const uint flags = uint(mFloat3);
        static const CDataEnumValue skRumbles[] = {
            CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("90054975-4ca4-4425-b0f5-36836b051291")),
            CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("f7b3a12d-2e5d-4163-a80c-5d29eddb57d6")),
            CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("198ed57f-52e3-4711-8380-80296981f58c")),
            CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("e9ca9768-b75f-4d82-b28d-55b61e083402")),
            CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("0a513410-1f91-4107-a578-0bf68ac70929")),
        };
        if (CRumbleEffectMP1GOC* const rumble =
                CRumbleEffectMP1GOC::CastToPtr(mgr.GetObjectManager().GetComponentById(mRumble))) {
          const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
          if ((flags & 1) == 0 && (flags & 2) != 0 && actor != nullptr) {
            rumble->StartRumbleOneShotAtOriginator(
                mgr, skRumbles[effect],
                NScriptMsg::SOriginator(actor->GetUniqueId(), CTransform4f::Translate(actor->GetTranslation())));
          } else {
            rumble->StartRumbleOneShot(mgr, skRumbles[effect]);
          }
        }
      }
    }
    break;

  default:
    break;
  }
}

void CScriptSpecialFunctionMP1::StopLoopedSound(CAudioHandle& handle) {
  if (handle.IsValid()) {
    handle.Stop();
    handle.SetNull();
  }
}

void CScriptSpecialFunctionMP1::RingScramble(CStateManager& mgr) {
  SendScriptMsgs(kSS_Zero, mgr, kSM_None);
  mRingReverse = !mRingReverse;
  mRingState = kRS_Scramble;
  float direction = mRingReverse ? 1.f : -1.f;
  for (int i = 0; i < mRings.size(); ++i) {
    mRings[i].mRotateSpeed = direction * Area()->Random().RangeF(mFloat2, mFloat3);
    direction = -direction;
    mRings[i].mReachedTarget = false;
  }
}

int CScriptSpecialFunctionMP1::ClassifyEnding(const CStateManager& mgr) {
  const int percentage = GameLogicMP1(mgr).GetPlayerState()->GetCurrItemPercentage();
  if (percentage < 75) {
    return 0;
  }
  return percentage > 99 ? 2 : 1;
}

bool CScriptSpecialFunctionMP1::CanSkipCinematic(const CStateManager& mgr) const {
  return mgr.GetGameState().IsCinematicSkippable(GetOwnerGOC()->GetInstanceData().mEditorId) ||
         gpGameState->GetSystemState().IsMetroidPrimeCompleted();
}

void CScriptSpecialFunctionMP1::SkipCinematic(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  SendScriptMsgs(kSS_Zero, mgr, kSM_None);
  logic.SetCinematicSkipObject(kInvalidUniqueId);
}

void CScriptSpecialFunctionMP1::PlayLoopedSound(CAudioHandle& handle, CObjectId id, const CTransform4f& xf,
                                                uchar volume, float pitch) {
  if (handle.IsValid()) {
    handle.SetTransform(xf);
    handle.SetVolume(NMP1AudioUtils::ConvertVolume(volume));
    handle.SetPitchBend(pitch);
  } else {
    handle = NMP1AudioUtils::CSfxManager::AddEmitter(id, *GetOwnerGOC(), xf, CVector3f::skZeroVector, volume, true,
                                                     true, 0x7f, 0);
  }
}

CScriptSpecialFunctionMP1::~CScriptSpecialFunctionMP1() {}

rstl::optional_object< CAABox > CScriptSpecialFunctionMP1::GetTouchBounds() const { return mTouchBounds; }

void* CScriptSpecialFunctionMP1::TypesMatch(int type) const {
  return type == kTI_CScriptSpecialFunctionMP1 ? const_cast< CScriptSpecialFunctionMP1* >(this)
                                               : CActorMP1::TypesMatch(type);
}
