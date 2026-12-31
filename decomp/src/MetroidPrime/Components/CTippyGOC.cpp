#include "MetroidPrime/Components/CTippyGOC.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTippy.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skTiltedLeft = {0xf5871c8b};
static const NScriptMsg::EScriptEvent skTiltedRight = {0x3509e6ec};
static const NScriptMsg::EScriptEvent skBalanced = {0x2d25657e};
static const NScriptMsg::EScriptEvent skStartedMoving = {0xdcae0925};
static const NScriptMsg::EScriptEvent skLeftTiltedLeft = {0x2ce8d2d5};
static const NScriptMsg::EScriptEvent skLeftTiltedRight = {0x44c4d0df};
static const NScriptMsg::EScriptLink skSL_Collision = {0x8223fe3e};
static const NScriptMsg::EScriptLink skSL_Touch = {0x5ec809cb};
static const NScriptMsg::EScriptLink skSL_SoundSource = {0xc439c7d4};

static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);
static const EComponentInterfaceType skTouchableInterface = EComponentInterfaceType(0x3f069be4);
static const EComponentInterfaceType skSplineMotionInterface = EComponentInterfaceType(0x2c4f2d31);

// The value of a curve, which stays as it is before the first and after the last knot.
static inline float ValueInRange(const CMayaSpline& spline, float at) {
  const float first = spline.GetMinTime();
  const float clamped = CMath::FastMax(first, at);
  return spline.EvaluateAt(CMath::FastMin(clamped, spline.GetMaxTime()), nullptr);
}

COMPONENT_CASTS_SOURCE(CTippyGOC, 0x91f22dcf)

COMPONENT_TYPE_SOURCE(CTippyGOC, 0x91f22dcf)

COMPONENT_INTERFACE_SOURCE(CTippyGOC, 0x91f22dcf)

void CTippyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x7fe878d:
    OnAction_Reset(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4edc2823:
    OnAction_ApplyWeightLeft(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xcb8c8de4:
    OnAction_RemoveWeightRight(mgr, msg);
    break;
  case 0xe27331f2:
    OnAction_ApplyWeightRight(mgr, msg);
    break;
  case 0xf317a9ac:
    OnAction_RemoveWeightLeft(mgr, msg);
    break;
  case 0xf61f1100:
    OnAction_LockMovement(mgr, msg);
    break;
  case 0xf7777802:
    OnAction_UnlockMovement(mgr, msg);
    break;
  }
}

void CTippyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  StopAllSounds();
}

void CTippyGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) { Reset(mgr); }

void CTippyGOC::OnAction_ApplyWeightLeft(CStateManager& mgr, const CScriptMsg& msg) {
  AddWeight(mgr, msg.GetOriginator().mId, kS_Left);
}

void CTippyGOC::OnAction_ApplyWeightRight(CStateManager& mgr, const CScriptMsg& msg) {
  AddWeight(mgr, msg.GetOriginator().mId, kS_Right);
}

void CTippyGOC::OnAction_RemoveWeightLeft(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveWeight(mgr, msg.GetOriginator().mId, kS_Left);
}

void CTippyGOC::OnAction_RemoveWeightRight(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveWeight(mgr, msg.GetOriginator().mId, kS_Right);
}

void CTippyGOC::OnAction_LockMovement(CStateManager& mgr, const CScriptMsg& msg) { mLocked = true; }

void CTippyGOC::OnAction_UnlockMovement(CStateManager& mgr, const CScriptMsg& msg) { mLocked = false; }

CTippyGOC::CTippyGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CTippyGOC::Think)
, mWeight(0)
, mVelocity(0.f)
, mDampedVelocity(0.f)
, mAngle(0.f)
, mPreviousAngle(0.f)
, mApproaching(kA_None)
, mSoundVelocity(0.f)
, mPlayerOnLeft(0)
, mPlayerOnRight(0)
, mLocked(false)
, mTouchId(kInvalidUniqueId) {}

inline float CTippyGOC::GetTiltedAngle() const { return AsReal(Properties< SLdrTippy >().x1d4_); }

void CTippyGOC::Think(CStateManager& mgr, float dt) {
  if (mLocked) {
    mVelocity = 0.f;
    mDampedVelocity = 0.f;
    ApplyCurrentRotation(mgr);
  } else {
    const float oldVelocity = mVelocity;
    const float oldAngle = mAngle;
    if (mWeight != 0) {
      MoveToTilted(mgr, mWeight >= 0 ? 1.f : -1.f, dt);
    } else if (HasRiders(mgr)) {
      MoveToBalanced(dt);
    } else {
      switch (Properties< SLdrTippy >().x1c8_) {
      case 0:
        MoveToBalanced(dt);
        break;
      case 1:
        MoveToTilted(mgr, mAngle >= 0.f ? 1.f : -1.f, dt);
        break;
      case 2:
        MoveToTilted(mgr, 1.f, dt);
        break;
      case 3:
        MoveToTilted(mgr, -1.f, dt);
        break;
      case 4:
        if (__builtin_fabsf(mAngle) < GetTiltedAngle() * 0.5f) {
          MoveToBalanced(dt);
        } else {
          MoveToTilted(mgr, mAngle >= 0.f ? 1.f : -1.f, dt);
        }
        break;
      }
    }
    ApplyCurrentRotation(mgr);
    if (oldVelocity == 0.f && mVelocity != 0.f) {
      if (oldAngle == 0.f) {
        QueueScriptMsgs(skStartedMoving, mgr);
      }
    } else if (oldVelocity != 0.f && mVelocity == 0.f) {
      PlayStoppedSound(mApproaching == kA_Tilted ? kSS_Tilted : kSS_Balanced);
    }

    const SLdrTippy& properties = Properties< SLdrTippy >();
    const float tilted = GetTiltedAngle();
    const bool isLeft = __builtin_fabsf(mAngle - tilted) < properties.x1dc_;
    const bool wasLeft = __builtin_fabsf(oldAngle - tilted) < properties.x1dc_;
    const bool isRight = __builtin_fabsf(tilted + mAngle) < properties.x1d8_;
    const bool wasRight = __builtin_fabsf(oldAngle + tilted) < properties.x1d8_;
    if (mApproaching == kA_Tilted) {
      if (isLeft) {
        if (!wasLeft) {
          QueueScriptMsgs(skTiltedLeft, mgr);
        }
      } else if (isRight) {
        if (!wasRight) {
          QueueScriptMsgs(skTiltedRight, mgr);
        }
      } else if (wasLeft) {
        QueueScriptMsgs(skLeftTiltedLeft, mgr);
      } else if (wasRight) {
        QueueScriptMsgs(skLeftTiltedRight, mgr);
      }
    } else if (mApproaching == kA_Balanced) {
      if (__builtin_fabsf(mAngle) < properties.x1e0_) {
        if (!(__builtin_fabsf(oldAngle) < properties.x1e0_)) {
          QueueScriptMsgs(skBalanced, mgr);
        }
      } else if (wasLeft) {
        if (!isLeft) {
          QueueScriptMsgs(skLeftTiltedLeft, mgr);
        }
      } else if (!isRight && wasRight) {
        QueueScriptMsgs(skLeftTiltedRight, mgr);
      }
    }
  }
  UpdateRotateSound(mgr);
}

CTippyGOC::~CTippyGOC() {}

void CTippyGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const SLdrTippy& properties = Properties< SLdrTippy >();
  const CObjectId& area = EntityGOC()->GetAreaAssetId();
  mRotateSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, properties.x78_, area);
  mBalancedSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, properties.x88_, area);
  mTiltedSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, properties.x98_, area);
  CSplineMotionGOC* const motion = CSplineMotionGOC::CastToPtr(mgr.ObjectManager().ComponentById(
      EntityGOC()->GetFirstComponentByInterfaceType(mgr.ObjectManager(), skSplineMotionInterface)));
  if (motion != nullptr) {
    motion->SetAlwaysUpdateTransform(true);
  }
}

void CTippyGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ApplyStartOrientation(mgr);
  mTouchId = FindLinkedComponent(mgr.ObjectManager(), skSL_Touch, skTouchableInterface);
}

void CTippyGOC::ApplyStartOrientation(CStateManager& mgr) {
  switch (Properties< SLdrTippy >().x1c4_) {
  case 0:
    mAngle = 0.f;
    mApproaching = kA_Balanced;
    break;
  case 1:
    mAngle = -GetTiltedAngle();
    mApproaching = kA_Tilted;
    break;
  case 2:
    mAngle = GetTiltedAngle();
    mApproaching = kA_Tilted;
    break;
  }
  ApplyCurrentRotation(mgr);
}

void CTippyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (!active) {
    StopAllSounds();
  }
}

void CTippyGOC::StopAllSounds() {
  StopSound(mRotateHandle);
  StopSound(mBalancedHandle);
  StopSound(mTiltedHandle);
}

void CTippyGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CTippyGOC::Reset(CStateManager& mgr) {
  EntityGOC()->SetTransform(EntityGOC()->GetAreaTransform());
  mVelocity = 0.f;
  mDampedVelocity = 0.f;
  mSoundVelocity = 0.f;
  mPlayerOnLeft = 0;
  mPlayerOnRight = 0;
  ApplyStartOrientation(mgr);
  mLocked = false;
}

void CTippyGOC::AddWeight(const CStateManager& mgr, TUniqueId id, ESide side) {
  if (NGOCUtils::IsPlayer(id, mgr)) {
    uchar& onSide = side == kS_Left ? mPlayerOnLeft : mPlayerOnRight;
    const uchar before = onSide;
    onSide |= 1;
    if (before != 0) {
      return;
    }
  }
  mWeight += side;
  mWeights.push_back(id);
}

void CTippyGOC::RemoveWeight(const CStateManager& mgr, TUniqueId id, ESide side) {
  if (NGOCUtils::IsPlayer(id, mgr)) {
    uchar& onSide = side == kS_Left ? mPlayerOnLeft : mPlayerOnRight;
    onSide &= ~1;
    if (onSide != 0) {
      return;
    }
  }
  mWeight -= side;
  TUniqueId* const at = rstl::find(mWeights.begin(), mWeights.end(), id);
  if (at != mWeights.end()) {
    mWeights.erase(at, at + 1);
  }
}

void CTippyGOC::MoveToTilted(const CStateManager& mgr, float direction, float dt) {
  float velocityFactor = 1.f;
  float angleFactor = 1.f;
  if (mTouchId != kInvalidUniqueId) {
    const float tilt = GetContinuousTiltFactor(mgr);
    if (mAngle * direction >= 0.f && Properties< SLdrTippy >().x150_.GetKnotCount() != 0) {
      velocityFactor = Properties< SLdrTippy >().x150_.EvaluateAt(tilt, nullptr) * 0.01f;
    }
    if (Properties< SLdrTippy >().x188_.GetKnotCount() != 0) {
      angleFactor = Properties< SLdrTippy >().x188_.EvaluateAt(tilt, nullptr) * 0.01f;
    }
  }
  if (mApproaching != kA_Tilted) {
    mApproaching = kA_Tilted;
    mVelocity = mDampedVelocity;
  }
  const float target = angleFactor * GetTiltedAngle();
  mVelocity += AsReal(Properties< SLdrTippy >().x1cc_) * direction * dt;
  const float fastest = AsReal(Properties< SLdrTippy >().x1d0_);
  mVelocity = CMath::Clamp(-fastest, mVelocity, fastest);
  mDampedVelocity = velocityFactor * mVelocity;
  if (mDampedVelocity != 0.f && IsInTiltedDampThreshold(direction, angleFactor)) {
    mDampedVelocity = GetDampedVelocity(kA_Tilted, mVelocity, target);
  }
  if (!(mAngle * direction >= target)) {
    const float angle = mAngle + mDampedVelocity * dt;
    mAngle = CMath::Clamp(-GetTiltedAngle(), angle, GetTiltedAngle());
  } else {
    mVelocity = 0.f;
    mDampedVelocity = 0.f;
  }
}

bool CTippyGOC::HasRiders(const CStateManager& mgr) const {
  const CGameObjectComponent* const component =
      mgr.GetObjectManager().GetComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_Collision));
  if (component != nullptr && component->GetInterfaceType() == skPhysicsInterface) {
    const CPhysicsObject* const object = static_cast< const IPhysicsGOC* >(component)->GetPhysicsObject(mgr);
    if (object != nullptr) {
      return object->HasRiders(*mgr.PhysicsWorld());
    }
  }
  return false;
}

void CTippyGOC::MoveToBalanced(float dt) {
  if (mApproaching != kA_Balanced) {
    mVelocity = mDampedVelocity;
    mApproaching = kA_Balanced;
  }
  const float acceleration = AsReal(Properties< SLdrTippy >().x1cc_);
  mVelocity += (mAngle >= 0.f ? -acceleration : acceleration) * dt;
  const float fastest = AsReal(Properties< SLdrTippy >().x1d0_);
  mVelocity = CMath::Clamp(-fastest, mVelocity, fastest);
  mDampedVelocity = mVelocity;
  if (IsInBalancedDampThreshold() && mDampedVelocity != 0.f) {
    mDampedVelocity = GetDampedVelocity(kA_Balanced, mVelocity, 0.f);
  }
  const float angle = mAngle + mDampedVelocity * dt;
  if (mAngle < 0.f) {
    mAngle = angle >= 0.f ? 0.f : angle;
    if (mAngle < -GetTiltedAngle()) {
      mAngle = -GetTiltedAngle();
      mVelocity = 0.f;
      mDampedVelocity = 0.f;
    }
  } else {
    mAngle = angle >= 0.f ? angle : 0.f;
    if (mAngle > GetTiltedAngle()) {
      mAngle = GetTiltedAngle();
      mVelocity = 0.f;
      mDampedVelocity = 0.f;
    }
  }
  if (mAngle == 0.f) {
    mVelocity = 0.f;
    mDampedVelocity = 0.f;
  }
}

inline const CEntityGOC& CTippyGOC::GetSoundEntity(const CStateManager& mgr) const {
  const CGameObjectComponent* const component =
      mgr.GetObjectManager().GetComponentById(FindLinkedObject(mgr.GetObjectManager(), skSL_SoundSource));
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  return entity != nullptr ? *entity : *EntityGOC();
}

void CTippyGOC::ApplyCurrentRotation(CStateManager& mgr) {
  CEntityGOC& entity = *EntityGOC();
  mPreviousAngle = mAngle;
  if (mRotateHandle.IsValid()) {
    mRotateHandle.SetTransform(GetSoundEntity(mgr).Placement().mTransform);
  }
  const CVector3f axis = GetRotationAxis();
  CTransform4f xf = CTransform4f::RotateAxisAngle(CUnitVector3f(axis.GetX(), axis.GetY(), axis.GetZ()),
                                                  CRelAngle::FromRadians(mAngle * 0.017453292f)) *
                    entity.GetAreaTransform().GetRotation();
  xf.SetTranslation(entity.GetAreaTransform().GetTranslation());
  EntityGOC()->SetTransform(xf);
}

void CTippyGOC::PlayStoppedSound(EStoppedSound sound) {
  switch (sound) {
  case kSS_Balanced:
    PlayOrRestartSound(mBalancedHandle, mBalancedSound);
    break;
  case kSS_Tilted:
    PlayOrRestartSound(mTiltedHandle, mTiltedSound);
    break;
  }
}

void CTippyGOC::UpdateRotateSound(CStateManager& mgr) {
  if (IsReallyActive() && !mLocked && mDampedVelocity != 0.f) {
    if (!mRotateHandle.IsValid()) {
      if (!mRotateSound.valid()) {
        return;
      }
      mRotateHandle = NEntityUtils::Play3DSound(GetSoundEntity(mgr), ***mRotateSound, 1.f);
    }
  } else if (mRotateHandle.IsValid()) {
    mRotateHandle.Stop();
    mRotateHandle.SetNull();
    mSoundVelocity = 0.f;
  }
  if (mRotateHandle.IsValid() && mRotateHandle.IsPlaying()) {
    const float velocity =
        __builtin_fabsf(mDampedVelocity) * FastReciprocalF(AsReal(Properties< SLdrTippy >().x1d0_));
    mSoundVelocity += Properties< SLdrTippy >().x1ec_ * (velocity - mSoundVelocity);
    const int cutoff = int(ValueInRange(Properties< SLdrTippy >().xa8_, mSoundVelocity));
    mRotateHandle.SetVoiceFilter(
        cutoff != -1 ? NAxal::SFilterSettings(NAxal::kFT_LowPassOnePole, cutoff, 0.f, 0.f) : NAxal::SFilterSettings());
    mRotateHandle.SetPitchBend(CMath::Clamp(-1.f, ValueInRange(Properties< SLdrTippy >().xe0_, mSoundVelocity), 1.f));
    mRotateHandle.SetVolume(CMath::Clamp(-1.f, ValueInRange(Properties< SLdrTippy >().x118_, mSoundVelocity), 1.f));
  }
}

float CTippyGOC::GetContinuousTiltFactor(const CStateManager& mgr) const {
  if (mWeights.size() == 0) {
    return 1.f;
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(mTouchId);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return 1.f;
  }
  component = mgr.GetObjectManager().GetComponentById(
      component->EntityGOC()->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skTouchableInterface));
  if (component == nullptr || component->GetInterfaceType() != skTouchableInterface) {
    return 1.f;
  }
  const ITouchableGOC& touchable = *static_cast< const ITouchableGOC* >(component);
  COBBox box = COBBox::FromAABox(touchable.GetTouchBounds(mgr), CTransform4f::skIdentity);
  const TPrimitiveShapeList& shapes = touchable.GetPrimitiveShapeList();
  const CVector3f& scale = touchable.GetTouchableObjectScale();
  const CTransform4f& xf = touchable.GetTouchableObjectTransform();
  for (TPrimitiveShapeList::const_iterator it = shapes.begin(); it != shapes.end(); ++it) {
    const uint type = uint((*it)->GetTypedefInterfaceType());
    if (type == 0xcef3fcf1) {
      box = NTouchableUtils::TransformedCOBBoxFromOBBoxShapeData(
          static_cast< const COBBoxShapeData& >(**it), NTouchableUtils::SShapeTransformData(xf, scale, CVector3f::skZeroVector));
      break;
    }
    if (type == 0x80da4f71) {
      const CAABoxShapeData& shape = static_cast< const CAABoxShapeData& >(**it);
      const CVector3f extents(shape.GetSize().GetX() * 0.5f * scale.GetX(), shape.GetSize().GetY() * 0.5f * scale.GetY(),
                              shape.GetSize().GetZ() * 0.5f * scale.GetZ());
      const CVector3f center(scale.GetX() * shape.GetCenter().GetX(), scale.GetY() * shape.GetCenter().GetY(),
                             scale.GetZ() * shape.GetCenter().GetZ());
      box = COBBox(xf * CTransform4f::Translate(center), extents);
      break;
    }
  }
  float tilt = 0.f;
  if (!(__builtin_fabsf(box.GetSize().GetX()) < 0.00001f) && mWeights.size() != 0) {
    const float perUnit = FastReciprocalF(-box.GetSize().GetX());
    const CVector3f right = box.GetTransform().GetColumn(0);
    const CVector3f center = box.GetTransform().GetTranslation();
    for (int i = 0; i < mWeights.size(); ++i) {
      const CGameObjectComponent* const weight = mgr.GetObjectManager().GetComponentById(mWeights[i]);
      if (weight != nullptr && weight->EntityGOC() != nullptr) {
        const CVector3f offset = weight->EntityGOC()->Placement().mTranslation - center;
        tilt += perUnit * (offset.GetY() * -right.GetY() - right.GetX() * offset.GetX() - right.GetZ() * offset.GetZ());
      }
    }
  }
  return CMath::FastMin(__builtin_fabsf(tilt), 1.f);
}

bool CTippyGOC::IsInTiltedDampThreshold(float direction, float factor) const {
  return __builtin_fabsf(mAngle - GetTiltedAngle() * direction * factor) <
         AsReal(Properties< SLdrTippy >().x1e4_) * factor;
}

float CTippyGOC::GetDampedVelocity(EApproaching approaching, float velocity, float target) {
  const SLdrTippy& properties = Properties< SLdrTippy >();
  const CMayaSpline& spline = approaching == kA_Tilted ? properties.x8_ : properties.x40_;
  const float left = approaching == kA_Tilted ? (target - __builtin_fabsf(mAngle)) / AsReal(properties.x1e4_)
                                              : __builtin_fabsf(mAngle) / AsReal(properties.x1e8_);
  const float at = 1.f - left;
  return spline.EvaluateAt(spline.GetDuration() * at, nullptr) * velocity * 0.01f;
}

bool CTippyGOC::IsInBalancedDampThreshold() const {
  return __builtin_fabsf(mAngle) < AsReal(Properties< SLdrTippy >().x1e8_);
}

CVector3f CTippyGOC::GetRotationAxis() const {
  switch (Properties< SLdrTippy >().x1c0_) {
  case 0:
    return -EntityGOC()->GetAreaTransform().GetColumn(0);
  case 1:
    return EntityGOC()->GetAreaTransform().GetColumn(2);
  default:
    return EntityGOC()->GetAreaTransform().GetColumn(1);
  }
}

void CTippyGOC::PlayOrRestartSound(CAudioHandle& handle, const TSound& sound) {
  if (handle.IsValid() && handle.IsPlaying()) {
    handle.Stop();
    handle.SetNull();
  }
  if (sound.valid()) {
    handle = NEntityUtils::Play3DSound(*EntityGOC(), ***sound, 1.f);
  }
}

void CTippyGOC::StopSound(CAudioHandle& handle) {
  if (handle.IsValid() && handle.IsPlaying()) {
    handle.Stop();
  }
}

COMPONENT_CONSTRUCT(CTippyGOC)
COMPONENT_SIZE(CTippyGOC)
