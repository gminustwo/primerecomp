#include "MetroidPrime/ScriptObjects/CScriptBallTriggerMP1.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

static inline CAABox CalculateBallBounds() {
  const float extent = 0.33f * gpTweakPlayer->GetPlayerBallHalfExtent();
  return CAABox(CVector3f(-extent, -extent, -extent), CVector3f(extent, extent, extent));
}

CScriptBallTriggerMP1::CScriptBallTriggerMP1(const CEntityInfoMP1& info, const CVector3f& pos,
                                             const CVector3f& scale, float force, float minAngle,
                                             float maxDistance, CVector3f forceAngle, bool stopPlayer,
                                             bool teleportPlayer)
: CScriptTriggerMP1(info, pos, CalculateBallBounds(),
                    CDamageInfoMP1(CWeaponModeMP1(kWT_Power), 0.f, 0.f, 0.f, CObjectId::Invalid(), 1.f,
                                   CDataEnumValue::Invalid(), false),
                    CVector3f::skZeroVector, kTFL_DetectMorphedPlayer, false, false, false, false)
, mForce(force)
, mMinAngle(minAngle)
, mMaxDistance(maxDistance)
, mForceAngle(CVector3f(0.f, 0.f, 0.f))
, mCanApplyForce(false)
, mStopPlayer(stopPlayer)
, mTeleportPlayer(teleportPlayer) {
  if (forceAngle.IsNormalizable()) {
    mForceAngle = forceAngle.AsNormalized();
  }
}

CScriptBallTriggerMP1::~CScriptBallTriggerMP1() {}

void CScriptBallTriggerMP1::InhabitantAdded(CActorMP1& actor, CStateManager& mgr) {
  if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(actor)) {
    player->MorphBall()->SetBallBoostState(CMorphBallMP1::kBBS_BoostDisabled);
  }
}

void CScriptBallTriggerMP1::InhabitantExited(CActorMP1& actor, CStateManager& mgr) {
  if (CPlayerMP1* player = TCastToPtr< CPlayerMP1 >(actor)) {
    player->MorphBall()->SetBallBoostState(CMorphBallMP1::kBBS_BoostAvailable);
    mCanApplyForce = false;
  }
}

void CScriptBallTriggerMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CScriptTriggerMP1::Think(dt, mgr);

  CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const float ballRadius = player.GetMorphBall()->GetBallRadius();
  const CVector3f toGround(0.f, -ballRadius, -0.f);
  const CVector3f playerPos = player.GetTranslation() - toGround;
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed) {
    const CVector3f toCenter = GetTranslation() - playerPos;
    const float distance = toCenter.Magnitude();
    if (!mCanApplyForce) {
      if (distance < ballRadius) {
        mCanApplyForce = true;
      } else {
        const CVector3f direction = toCenter.AsNormalized();
        const float angleCos = cosf(mMinAngle * (3.14159265f / 180.f));
        if (angleCos < CVector3f::Dot(-direction, mForceAngle) && distance < mMaxDistance) {
          const float force =
              rstl::min_val(mForce * (mMaxDistance / (distance * distance)), 1.f / dt * distance);
          player.ApplyForceWR(mgr, force * (player.GetMass(mgr) * direction), CAxisAngle::ZeroRotation());
        }
      }
    }
    if (GetPlayerInside()) {
      const CVector3f pos = GetTranslation() + toGround;
      if (mStopPlayer) {
        player.Stop(mgr);
      }
      if (mTeleportPlayer) {
        CTransform4f xf = player.GetTransform();
        xf.SetTranslation(pos);
        player.Teleport(xf, mgr, false);
      } else {
        player.MoveToWR(mgr, pos, dt);
      }
    }
  } else {
    mCanApplyForce = false;
  }
}

void CScriptBallTriggerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  if (msg == kSM_Deactivate && GetActive()) {
    GameLogicMP1(mgr).GetPlayer()->MorphBall()->SetBallBoostState(CMorphBallMP1::kBBS_BoostAvailable);
    mCanApplyForce = false;
  }
  CScriptTriggerMP1::AcceptScriptMsg(msg, sender, mgr);
}
