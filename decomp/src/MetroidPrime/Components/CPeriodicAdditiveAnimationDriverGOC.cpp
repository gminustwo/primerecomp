#include "MetroidPrime/Components/CPeriodicAdditiveAnimationDriverGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimSecondaryPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPeriodicAdditiveAnimationDriver.hpp"
#include "MetroidPrime/ScriptLoader/SLdrStringActionPayload.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderAnimatedModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodAnim.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Animated = {0xef75c74e};
static const EComponentInterfaceType skAnimatedInterface = EComponentInterfaceType(0x749749f1);

COMPONENT_CASTS_SOURCE(CPeriodicAdditiveAnimationDriverGOC, 0xb793d90a)

CPeriodicAdditiveAnimationDriverGOC::CPeriodicAdditiveAnimationDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPeriodicAdditiveAnimationDriverGOC::Think)
, mAnimated(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CPeriodicAdditiveAnimationDriverGOC, 0xb793d90a)

COMPONENT_INTERFACE_SOURCE(CPeriodicAdditiveAnimationDriverGOC, 0xb793d90a)

void CPeriodicAdditiveAnimationDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x22ac6be2:
    OnAction_EnableAdditive(mgr, msg, PayloadOf< SLdrStringActionPayload >(msg));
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xa0e6fe1a:
    OnAction_Reset(mgr, msg);
    break;
  case 0xd3e1ae81:
    OnAction_DisableAdditive(mgr, msg, PayloadOf< SLdrStringActionPayload >(msg));
    break;
  }
}

void CPeriodicAdditiveAnimationDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CPeriodicAdditiveAnimationDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CPeriodicAdditiveAnimationDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CPeriodicAdditiveAnimationDriverGOC::~CPeriodicAdditiveAnimationDriverGOC() {}

void CPeriodicAdditiveAnimationDriverGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  Reset(mgr);
}

void CPeriodicAdditiveAnimationDriverGOC::OnAction_EnableAdditive(CStateManager& mgr, const CScriptMsg& msg,
                                                                  const SLdrStringActionPayload& payload) {
  for (SAnimation& animation : mAnimations) {
    if (animation.mData->x18_ == payload.x8_ && !animation.mEnabled) {
      animation.mEnabled = true;
      animation.mTime = EntityGOC()->GetArea()->Random().RangeF(AsReal(animation.mData->x30_), animation.mData->x34_);
    }
  }
}

void CPeriodicAdditiveAnimationDriverGOC::OnAction_DisableAdditive(CStateManager& mgr, const CScriptMsg& msg,
                                                                   const SLdrStringActionPayload& payload) {
  for (SAnimation& animation : mAnimations) {
    if (animation.mData->x18_ == payload.x8_) {
      animation.mEnabled = false;
    }
  }
}

void CPeriodicAdditiveAnimationDriverGOC::Think(CStateManager& mgr, float dt) {
  if (CChar* const character = Character(mgr)) {
    CRandom16& random = EntityGOC()->GetArea()->Random();
    for (SAnimation& animation : mAnimations) {
      if (!animation.mEnabled || !animation.mAllowed) {
        continue;
      }
      if (animation.mTime > 0.f) {
        animation.mTime -= dt;
        if (animation.mTime <= 0.f) {
          character->PlaySecondaryAnimation(CAnimSecondaryPlaybackParms(animation.mAnim, false, false));
        }
      } else if (!character->IsSecondaryAnimationActive(animation.mAnim)) {
        animation.mTime = random.RangeF(AsReal(animation.mData->x30_), animation.mData->x34_);
      }
    }
  }
}

void CPeriodicAdditiveAnimationDriverGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mAnimated = FindLinkedComponent(mgr.GetObjectManager(), skSL_Animated, skAnimatedInterface);
  if (mAnimated == kInvalidUniqueId) {
    mAnimated = EntityGOC()->GetUniqueId();
  }
  const CGameObjectComponent* const animated = mgr.GetObjectManager().GetComponentById(mAnimated);
  if (animated != nullptr && animated->EntityGOC() != nullptr) {
    const CEntityGOC& entity = *animated->EntityGOC();
    if (const IRenderMethod* const method = entity.GetFirstRenderMethod(mgr)) {
      if (const CChar* const character = method->GetCharacter()) {
        const SLdrPeriodicAdditiveAnimationDriver& properties = Properties< SLdrPeriodicAdditiveAnimationDriver >();
        mAnimations.reserve(properties.x18_.size());
        CRandom16& random = EntityGOC()->GetArea()->Random();
        for (const SLdrPeriodicAdditiveAnimation& data : properties.x18_) {
          const rstl::optional_object< int > anim =
              character->GetInfo()->GetAnimIdByNameHash(CStringHashedCase(data.x0_).GetHash());
          if (anim.valid()) {
            const float time = random.RangeF(AsReal(data.x30_), data.x34_);
            const SAnimation animation = {
                *anim, CCRC32::CalculateOnString(data.x18_.data(), 0xffffffff), time, data.x38_, true, &data};
            mAnimations.push_back(animation);
          }
        }
      }
    }
  }
  CGameObjectComponent* const source = mgr.ObjectManager().ComponentById(mAnimated);
  if (source != nullptr && source->EntityGOC() != nullptr) {
    if (IRenderMethod* const method = source->EntityGOC()->FirstRenderMethod(mgr)) {
      if (CRenderMethodAnim* const render = method->AsRenderAnimatedModel()) {
        mUserEventSlot = render->ConnectUserEvent(TFunctorR< void, CStateManager&, const CAnimUserNotify& >(
            this, &CPeriodicAdditiveAnimationDriverGOC::OnUserAnimEventCallback));
      }
    }
  }
}

void CPeriodicAdditiveAnimationDriverGOC::OnUserAnimEventCallback(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetType() == 11) {
    for (SAnimation& animation : mAnimations) {
      if (animation.mEventCRC == notify.GetNameCRC()) {
        animation.mAllowed = notify.GetValue() != 1;
      }
    }
  }
}

inline CChar* CPeriodicAdditiveAnimationDriverGOC::Character(CStateManager& mgr) const {
  CGameObjectComponent* const animated = mgr.ObjectManager().ComponentById(mAnimated);
  if (animated == nullptr || animated->EntityGOC() == nullptr) {
    return nullptr;
  }
  IRenderMethod* const method = animated->EntityGOC()->FirstRenderMethod(mgr);
  return method != nullptr ? method->Character() : nullptr;
}

void CPeriodicAdditiveAnimationDriverGOC::Reset(CStateManager& mgr) {
  if (CChar* const character = Character(mgr)) {
    CRandom16& random = EntityGOC()->GetArea()->Random();
    for (SAnimation& animation : mAnimations) {
      if (animation.mEnabled) {
        animation.mTime = random.RangeF(AsReal(animation.mData->x30_), animation.mData->x34_);
        character->DelSecondaryAnimation(animation.mAnim, true, true);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CPeriodicAdditiveAnimationDriverGOC)
COMPONENT_SIZE(CPeriodicAdditiveAnimationDriverGOC)
