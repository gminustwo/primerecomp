#include "MetroidPrime/ScriptObjects/CScriptActorKeyframeMP1.hpp"

#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlatformMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

// The game copies the name each time; this function is a guess.
static inline uint FindAnimation(const CActorMP1& actor, CStringHashedCase name) {
  return actor.GetAnimationData()->GetAnimIdByName(name);
}

CScriptActorKeyframeMP1::CScriptActorKeyframeMP1(const CEntityInfoMP1& info, CStringHashedCase animation,
                                                 bool looping, float lifetime, bool passive, uint fadeOut,
                                                 float playbackRate)
: CEntityMP1(info)
, mAnimation(animation)
, mInitialLifetime(lifetime)
, mPlaybackRate(playbackRate)
, mLifetime(lifetime)
, mLooping(looping)
, mPassive(passive)
, mFadeOut(fadeOut & 1)
, mTimedLoop((fadeOut >> 1) & 1)
, mPlaying(false) {}

CScriptActorKeyframeMP1::~CScriptActorKeyframeMP1() {}

void* CScriptActorKeyframeMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptActorKeyframeMP1) {
    return const_cast< CScriptActorKeyframeMP1* >(this);
  }
  return CEntityMP1::TypesMatch(type);
}

void CScriptActorKeyframeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Action:
    if (GetActive()) {
      if (!mPassive) {
        for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
          if (IsMP1Connection(mgr, *it, kSS_Play, kSM_Play, true)) {
            CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(it->mTarget);
            while (ids.HasNext()) {
              UpdateEntity(ids.GetNext(), mgr);
            }
          }
        }
      }
      mPlaying = true;
      mLifetime = mInitialLifetime;
      SendScriptMsgs(kSS_Play, mgr, kSM_None);
    }
    break;
  default:
    break;
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptActorKeyframeMP1::UpdateEntity(TUniqueId id, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CEntityMP1* const entity = logic.ObjectById(id);
  CActorMP1* actor = TCastToPtr< CScriptActorMP1 >(entity);
  if (actor == nullptr) {
    actor = TCastToPtr< CScriptPlatformMP1 >(entity);
  }
  if (actor != nullptr) {
    if (!actor->GetActive()) {
      logic.DeliverScriptMsg(actor, GetUniqueId(), kSM_Activate);
    }
    actor->SetModelFlags(CModelFlagsMPT::Normal().WithOtherFlags(actor->GetModelFlags().GetOtherFlags()));
    if (actor->HasAnimation()) {
      const uint anim = FindAnimation(*actor, mAnimation);
      if (anim != uint(-1)) {
        if (actor->GetAnimationData()->IsAdditiveAnimation(anim)) {
          actor->AnimationData()->AddAdditiveAnimation(anim, 1.f, mLooping, mFadeOut);
        } else {
          actor->AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(
              anim, mLooping ? CAnimPlaybackParmsMP1::kL_Yes : CAnimPlaybackParmsMP1::kL_No, false));
          actor->AnimationData()->MultiplyPlaybackRate(mPlaybackRate);
        }
      }
    }
  } else if (CPatternedMP1* ai = TCastToPtr< CPatternedMP1 >(entity)) {
    const uint anim = FindAnimation(*ai, mAnimation);
    if (anim != uint(-1)) {
      if (ai->GetAnimationData()->IsAdditiveAnimation(anim)) {
        ai->AnimationData()->AddAdditiveAnimation(anim, 1.f, mLooping, mFadeOut);
      } else {
        ai->BodyCtrl()->CommandMgr().DeliverCmd(CBCScriptedCmdMP1(anim, mLooping, mTimedLoop, mInitialLifetime));
      }
    }
  }
}

void CScriptActorKeyframeMP1::Think(float dt, CStateManager& mgr) {
  if (!mPassive && mLooping && mTimedLoop && mPlaying && mLifetime > 0.f) {
    mLifetime -= dt;
    if (mLifetime <= 0.f) {
      CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      mPlaying = false;
      for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
        if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Play, true)) {
          continue;
        }
        CEntityMP1* const entity = logic.ObjectById(logic.GetIdForScript(it->GetTarget()));
        if (CScriptActorMP1* actor = TCastToPtr< CScriptActorMP1 >(entity)) {
          if (actor->HasAnimation()) {
            const uint anim = FindAnimation(*actor, mAnimation);
            if (actor->GetAnimationData()->IsAdditiveAnimation(anim)) {
              actor->AnimationData()->DelAdditiveAnimation(anim);
            } else if (actor->GetAnimationData()->GetCurrentAnimation() == int(anim)) {
              actor->ModelData()->DisableLooping();
            }
          }
        } else if (CPatternedMP1* ai = TCastToPtr< CPatternedMP1 >(entity)) {
          const uint anim = FindAnimation(*ai, mAnimation);
          if (ai->GetAnimationData()->IsAdditiveAnimation(anim)) {
            ai->AnimationData()->DelAdditiveAnimation(anim);
          } else if (ai->GetBodyCtrl()->GetBodyStateInfo().GetCurrentStateId() == pas::kAS_Scripted &&
                     ai->GetAnimationData()->GetCurrentAnimation() == int(anim)) {
            ai->BodyCtrl()->CommandMgr().DeliverCmd(CBodyStateCmdMP1(kBSC_ExitState));
          }
        }
      }
    }
  }
  CEntityMP1::Think(dt, mgr);
}
