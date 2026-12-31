#include "MetroidPrime/CTrackObjectAnimGridLogic.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimGridDriverTrackObject.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

CTrackObjectAnimGridLogic::CTrackObjectAnimGridLogic(const SLdrAnimGridDriverTrackObject& data)
: mData(&data)
, mId(kInvalidUniqueId)
, mDeltas(0.f, 0.f)
, mLocator(-1)
, mAtRest(true)
, mNegativeScaleX(1.f / data.x8_.mNegativeExtent)
, mPositiveScaleX(1.f / data.x8_.mPositiveExtent)
, mPositiveScaleY(1.f / data.x1c_.mPositiveExtent)
, mNegativeScaleY(1.f / data.x1c_.mNegativeExtent)
, mCallback(TFunctorR< void, CStateManager&, const IAnimationGridDriver::ELogicEvent >())
, mLockTimer(data.x4c_)
, mTargetId(kInvalidUniqueId) {}

void CTrackObjectAnimGridLogic::Reset(CStateManager&) {
  mDeltas = CVector2f(0.f, 0.f);
  mAtRest = true;
}

void CTrackObjectAnimGridLogic::UpdateLockTimer(float dt) {
  if (mLockTimer > 0.f) {
    mLockTimer = CMath::FastMax(0.f, mLockTimer - dt);
  }
}

static inline CVector3f GetAxis(const CTransform4f& xf, int axis, const CVector3f& unknown) {
  switch (axis) {
  case 0:
    return -xf.GetColumn(0);
  case 1:
    return xf.GetColumn(2);
  case 2:
    return xf.GetColumn(1);
  case 3:
    return xf.GetColumn(0);
  case 4:
    return -xf.GetColumn(2);
  case 5:
    return -xf.GetColumn(1);
  default:
    return unknown;
  }
}

CVector2f CTrackObjectAnimGridLogic::GetLocatorDeltas(CStateManager&, const CChar& chr, const CVector3f& target) const {
  CTransform4f xf = chr.GetTransform(mLocator == -1 ? 0 : mLocator);
  CVector3f from = xf.GetColumn(3);
  if (mLocator != -1 && !mData->x60_) {
    from = chr.GetTransform(0).GetColumn(3);
  }
  from = from + CVector3f(mData->x8_.mOffset, mData->x1c_.mOffset, 0.f);
  CVector3f axisX = xf.GetColumn(2);
  CVector3f axisY = xf.GetColumn(1);
  if (mData->x62_) {
    axisX = GetAxis(xf, mData->x58_, xf.GetColumn(2));
    axisY = GetAxis(xf, mData->x5c_, xf.GetColumn(2));
  }
  const CVector3f to = target - from;
  return CVector2f(CVector3f::Dot(axisX, to), CVector3f::Dot(axisY, to));
}

CVector2f CTrackObjectAnimGridLogic::GetCameraFacingDeltas(CStateManager&, const CChar& chr,
                                                           const CVector3f& target) const {
  CVector3f from = chr.GetTransform(0).GetColumn(3);
  if (mData->x60_ && mLocator != -1) {
    from = chr.GetTransform(mLocator).GetColumn(3);
  }
  const CVector3f to = target - (from + CVector3f(mData->x8_.mOffset, mData->x1c_.mOffset, 0.f));
  return CVector2f(to.GetX(), to.GetY());
}

CVector2f CTrackObjectAnimGridLogic::GetDeltas(CStateManager& mgr, const CChar& chr, const CVector3f& target) const {
  if (mData->x61_ && mLocator != -1) {
    return GetLocatorDeltas(mgr, chr, target);
  }
  return GetCameraFacingDeltas(mgr, chr, target);
}

rstl::optional_object< CVector3f > CTrackObjectAnimGridLogic::GetPlayerTargetPosition(CStateManager& mgr, float dt,
                                                                                      const CChar& chr) {
  rstl::optional_object< CVector3f > result;
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mTargetId);
  const CEntityGOC* entity = component != nullptr ? component->GetEntityGOC() : nullptr;
  chr.GetTransform(0);
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  bool keep = false;
  if (player != entity) {
    UpdateLockTimer(dt);
    keep = !(mLockTimer <= 0.f) && entity != nullptr && player != nullptr;
    if (!keep) {
      mTargetId = player != nullptr ? player->GetUniqueId() : kInvalidUniqueId;
    }
  }
  if (!keep) {
    mLockTimer = mData->x4c_;
  }
  const CGameObjectComponent* const now = mgr.GetObjectManager().GetComponentById(mTargetId);
  if (now != nullptr && now->GetEntityGOC() != nullptr) {
    const CEntityGOC* const target = now->GetEntityGOC();
    if (const CPhysicsObject* const physics = NEntityUtils::GetPhysicsObject(mgr, *target)) {
      const CAABox bounds = physics->GetState().GetCollisionObject()->GetAABox();
      result = target->Placement().mTranslation +
               CVector3f(0.f, (bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY()) * mData->x50_, 0.f);
    }
  }
  return result;
}

rstl::optional_object< CVector3f > CTrackObjectAnimGridLogic::GetTargetPosition(CStateManager& mgr, float dt,
                                                                                const CChar& chr,
                                                                                const CEntityGOC* target) {
  rstl::optional_object< CVector3f > result;
  switch (mData->x48_) {
  case 0:
    result = GetPlayerTargetPosition(mgr, dt, chr);
    break;
  case 1:
    if (target != nullptr) {
      result = target->GetTransform().GetColumn(3);
    }
    break;
  case 2:
    if (target != nullptr) {
      result = target->GetTransform().GetColumn(3);
    } else {
      result = GetPlayerTargetPosition(mgr, dt, chr);
    }
    break;
  }
  return result;
}

CVector2f CTrackObjectAnimGridLogic::UpdateGrid(CStateManager& mgr, float dt, const CEntityGOC* target) {
  CVector2f grid(0.f, 0.f);
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mId);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return grid;
  }
  IRenderMethod* const render = component->EntityGOC()->FirstRenderMethod(mgr);
  if (render == nullptr) {
    return grid;
  }
  const CChar* const chr = render->Character();
  if (chr == nullptr) {
    return grid;
  }
  const rstl::optional_object< CVector3f > position = GetTargetPosition(mgr, dt, *chr, target);
  const bool wasAtRest = mAtRest;
  if (!position.valid() && wasAtRest) {
    return grid;
  }
  const CVector2f deltas = position.valid() ? GetDeltas(mgr, *chr, *position) : CVector2f::skZeroVector;
  const SLdrAnimGridDriverTrackObject& data = *mData;
  const bool nearX = __builtin_fabsf(deltas.GetX()) < data.x8_.mMaxDelta;
  const bool nearY = __builtin_fabsf(deltas.GetY()) < data.x1c_.mMaxDelta;
  bool followX = false;
  bool followY = false;
  switch (data.x54_) { // whether being too far to one side stops the other one
  case 0:
    followX = nearX;
    followY = nearY;
    break;
  case 1:
    followX = nearX;
    followY = nearX && nearY;
    break;
  case 2:
    followX = nearX && nearY;
    followY = nearY;
    break;
  case 3:
    followX = nearX && nearY;
    followY = followX;
    break;
  }
  const float wantedX = CMath::Clamp(-data.x8_.mNegativeExtent, deltas.GetX(), data.x8_.mPositiveExtent);
  const float wantedY = CMath::Clamp(-data.x1c_.mNegativeExtent, deltas.GetY(), data.x1c_.mPositiveExtent);
  const float stepX = CMath::Clamp(0.f, data.x8_.mSpeed * dt, 1.f);
  mDeltas.SetX(mDeltas.GetX() + ((followX ? wantedX : 0.f) - mDeltas.GetX()) * stepX);
  grid.SetX(mDeltas.GetX() * (mDeltas.GetX() >= 0.f ? mPositiveScaleX : mNegativeScaleX));
  const float stepY = CMath::Clamp(0.f, data.x1c_.mSpeed * dt, 1.f);
  mDeltas.SetY(mDeltas.GetY() + ((followY ? wantedY : 0.f) - mDeltas.GetY()) * stepY);
  grid.SetY(mDeltas.GetY() * (mDeltas.GetY() >= 0.f ? mPositiveScaleY : mNegativeScaleY));
  mAtRest = close_enough(grid, CVector2f::skZeroVector, 0.0001f);
  if (wasAtRest != mAtRest) {
    mCallback(mgr, mAtRest ? IAnimationGridDriver::kLE_Stopped : IAnimationGridDriver::kLE_Started);
  }
  return grid;
}

void CTrackObjectAnimGridLogic::Configure(
    CStateManager& mgr, TUniqueId id,
    const TFunctorR< void, CStateManager&, const IAnimationGridDriver::ELogicEvent >& callback) {
  mId = id;
  mCallback = callback;
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return;
  }
  if (IRenderMethod* const render = component->EntityGOC()->FirstRenderMethod(mgr)) {
    if (const CChar* const chr = render->Character()) {
      if (mData->x61_ || mData->x60_) {
        const int locator = chr->GetNodeId(mData->x30_, NAnim::kAS_Any);
        if (locator != -1) {
          mLocator = locator;
        }
      }
    }
  }
}
