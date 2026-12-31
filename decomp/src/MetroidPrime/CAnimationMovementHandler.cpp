#include "MetroidPrime/CAnimationMovementHandler.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "rstl/string.hpp"

const CAnimationMovementHandler::TMovementFlags CAnimationMovementHandler::skMovementFlagsNone(0);
const CAnimationMovementHandler::TMovementFlags
    CAnimationMovementHandler::skMovementFlagsStopTranslation(1 << kMF_StopTranslation);
const CAnimationMovementHandler::TMovementFlags
    CAnimationMovementHandler::skMovementFlagsStopRotation(1 << kMF_StopRotation);
const CAnimationMovementHandler::TMovementFlags CAnimationMovementHandler::skMovementFlagsStopTranslationAndRotation(
    1 << kMF_StopTranslation | 1 << kMF_StopRotation);

CAnimationMovementHandler::CAnimationMovementHandler()
: mHasMovement(false)
, mTranslation(0.f, 0.f, 0.f)
, mRotation(1.f, 0.f, 0.f, 0.f)
, mPlaybackScale(1.f)
, mScale(1.f, 1.f, 1.f)
, mRotationScale(1.f)
, mFlags(0) {}

CQuaternion CAnimationMovementHandler::GetAdjustedRotationDelta() const {
  if (close_enough(mRotationScale, 1.f)) {
    return mRotation;
  }
  return CAxisAngle::ToQuaternion(CAxisAngle(mRotationScale * CAxisAngle::FromQuaternion(mRotation)));
}

void CAnimationMovementHandler::UpdateAllConstraints(const CChar& character) {
  static const rstl::string skStopRotation = rstl::string_l("UserState.DisableAnimationRotationDeltas");
  static const rstl::string skStopTranslation = rstl::string_l("UserState.DisableAnimationTranslationDeltas");
  UpdateConstraint(character, kMF_StopRotation, skStopRotation);
  UpdateConstraint(character, kMF_StopTranslation, skStopTranslation);
}

void CAnimationMovementHandler::UpdateConstraint(const CChar& character, uint flag, const rstl::string& state) {
  const int node = character.GetNodeId(state, NAnim::kAS_Any);
  if (node != -1) {
    if (character.GetPose().GetStateBit(node)) {
      mFlags |= 1 << flag;
    } else {
      mFlags &= ~(1 << flag);
    }
  }
}

void CAnimationMovementHandler::Update(CStateManager& mgr, const CChar& character, float dt) {
  UpdateAllConstraints(character);
  if (const CCoordsNoScale* movement = character.GetAdvanceMovement()) {
    mHasMovement = true;
    mTranslation = movement->GetTranslation();
    mRotation = movement->GetRotation();
    if (const NGame::SObjectInfo* info = character.GetPose().Ext().mObjectInfo.get()) {
      mTranslation = CVector3f(mTranslation.GetX() * info->mScale.GetX(), mTranslation.GetY() * info->mScale.GetY(),
                               mTranslation.GetZ() * info->mScale.GetZ());
    }
  }
  mSignal.Send(mgr, dt);
}
