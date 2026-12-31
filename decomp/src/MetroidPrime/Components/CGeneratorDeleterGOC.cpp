#include "MetroidPrime/Components/CGeneratorDeleterGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CAIGeneratorGOC.hpp"
#include "MetroidPrime/Components/CEffectGOC.hpp"
#include "MetroidPrime/Components/CGeneratorGOC.hpp"
#include "MetroidPrime/Components/CSoundGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDeleteMySetAfterOneShotsActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGeneratorDeleter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSound.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector_grow.hpp"

static NScriptMsg::EScriptAction skDelete = {'XDEL'};
static NScriptMsg::EScriptAction skDeleteMySet = {0xd565deef};
static NScriptMsg::EScriptAction skDeleteMySetAfterOneShots = {0x3b75b33c};
static NScriptMsg::EScriptAction skAddSenderAsOneShot = {0xeefc6f88};
static NScriptMsg::EScriptAction skRemoveSenderAsOneShot = {0xc9ce0622};
static NScriptMsg::EScriptEvent skSetDeleted = {0x3f1fd08c};
static NScriptMsg::EScriptEvent skNone = {0};

static const EComponentInterfaceType kCI_Generator = EComponentInterfaceType(0xde522669);
static const EComponentInterfaceType kCI_AIGenerator = EComponentInterfaceType(0xac073df4);

// Takes the one at the index out of a list that goes with another one.
static inline void EraseAt(rstl::vector< TUniqueId >& list, long index) {
  if (index != list.size()) {
    rstl::erase_unordered(list, list.begin() + index);
  }
}

// This way the one-shots only matter once there are any.
inline void CGeneratorDeleterGOC::WaitForOneShots() {
  if (!mOneShots.empty()) {
    xea_ = xea_ || Properties< SLdrGeneratorDeleter >().mGenerateDeleterOptions.x4_;
  }
}

COMPONENT_CASTS_SOURCE(CGeneratorDeleterGOC, 0x1383f6d6)

COMPONENT_TYPE_SOURCE(CGeneratorDeleterGOC, 0x1383f6d6)

COMPONENT_INTERFACE_SOURCE(CGeneratorDeleterGOC, 0x1383f6d6)

void CGeneratorDeleterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3b75b33c:
    OnAction_DeleteMySetAfterOneShots(mgr, msg, PayloadOf< SLdrDeleteMySetAfterOneShotsActionPayload >(msg));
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
  case 0xc9ce0622:
    OnAction_RemoveSenderAsOneShot(mgr, msg);
    break;
  case 0xd565deef:
    OnAction_DeleteMySet(mgr, msg);
    break;
  case 0xeefc6f88:
    OnAction_AddSenderAsOneShot(mgr, msg);
    break;
  }
}

CGeneratorDeleterGOC::CGeneratorDeleterGOC(SGOComponentInfo& info, const rstl::memory_array< const TUniqueId >& set,
                                           ushort generation)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CGeneratorDeleterGOC::Think)
, mSet(set.begin(), set.end(), rstl::rmemory_allocator())
, mGeneratorId(kInvalidUniqueId)
, mDelay(AsReal(Properties< SLdrGeneratorDeleter >().mGenerateDeleterOptions.x0_))
, mGeneration(generation)
, xea_(false)
, xeb_(false) {}

CGeneratorDeleterGOC::~CGeneratorDeleterGOC() {}

NScriptMsg::EScriptAction CGeneratorDeleterGOC::GetDeleteMySetAction() {
  return skDeleteMySet;
}

NScriptMsg::EScriptAction CGeneratorDeleterGOC::GetDeleteMySetAfterOneShotsAction() {
  return skDeleteMySetAfterOneShots;
}

NScriptMsg::EScriptAction CGeneratorDeleterGOC::GetAddSenderAsOneShotAction() {
  return skAddSenderAsOneShot;
}

NScriptMsg::EScriptAction CGeneratorDeleterGOC::GetRemoveSenderAsOneShotAction() {
  return skRemoveSenderAsOneShot;
}

NScriptMsg::EScriptEvent CGeneratorDeleterGOC::GetSetDeletedEvent() {
  return skSetDeleted;
}

void CGeneratorDeleterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CStateManagerObject& objects = mgr.ObjectManager();
  for (const TUniqueId id : mPooledObjects) {
    if (CEntityGOC* const entity = CEntityGOC::CastToPtr(objects.ComponentByIdEvenIfInLimbo(id))) {
      entity->ClearGenerationMode();
      if (entity->GetLoadState() != kLS_AreaLoaded) {
        if (entity->GetLoadState() == kLS_InGraveyard) {
          continue;
        }
        entity->SetLoadState(kLS_AreaLoaded);
      }
      for (const TUniqueId component : entity->GetComponentIds()) {
        CGameObjectComponent* const one = objects.ComponentByIdEvenIfInLimbo(component);
        if (one != nullptr && one->GetLoadState() != kLS_AreaLoaded) {
          one->SetLoadState(kLS_AreaLoaded);
        }
      }
      objects.DeleteComponentRequest(id);
    }
  }
  mPooledObjects.clear();
  mGeneratorId = kInvalidUniqueId;
  DeleteSetInternal(mgr);
  mThinkSlot.Disconnect();
}

void CGeneratorDeleterGOC::OnAction_DeleteMySet(CStateManager& mgr, const CScriptMsg& msg) {
  RequestDeleteSet(mgr);
}

void CGeneratorDeleterGOC::OnAction_DeleteMySetAfterOneShots(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrDeleteMySetAfterOneShotsActionPayload& payload) {
  xf0_ = SLdrDeleteMySetAfterOneShotsActionPayload::MakeCopy(payload);
  EntityGOC()->GetArea()->ConnectOneTimePumpScriptMsgsCallback(
      CGameArea::TManagerCallback(this, &CGeneratorDeleterGOC::DeleteMySetAfterOneShots_PostPumpScriptMsgs));
}

void CGeneratorDeleterGOC::OnAction_AddSenderAsOneShot(CStateManager& mgr, const CScriptMsg& msg) {
  if (rstl::find(mOneShots.begin(), mOneShots.end(), msg.GetSender()) != mOneShots.end()) {
    return;
  }
  mOneShots.push_back(msg.GetSender());
  const CGameObjectComponent* const sender = mgr.GetObjectManager().GetComponentById(msg.GetSender());
  mOneShotEntities.push_back(sender != nullptr ? sender->GetEntityUniqueId() : kInvalidUniqueId);
  WaitForOneShots();
}

void CGeneratorDeleterGOC::OnAction_RemoveSenderAsOneShot(CStateManager& mgr, const CScriptMsg& msg) {
  const rstl::vector< TUniqueId >::iterator at = rstl::find(mOneShots.begin(), mOneShots.end(), msg.GetSender());
  if (at != mOneShots.end()) {
    EraseAt(mOneShotEntities, at - mOneShots.begin());
    rstl::erase_unordered(mOneShots, at);
    return;
  }
  const CGameObjectComponent* const sender = mgr.GetObjectManager().GetComponentById(msg.GetSender());
  const TUniqueId& entity = sender != nullptr ? sender->GetEntityUniqueId() : kInvalidUniqueId;
  const rstl::vector< TUniqueId >::iterator entityAt =
      rstl::find(mOneShotEntities.begin(), mOneShotEntities.end(), entity);
  if (entityAt != mOneShotEntities.end()) {
    EraseAt(mOneShots, entityAt - mOneShotEntities.begin());
    rstl::erase_unordered(mOneShotEntities, entityAt);
  }
}

void CGeneratorDeleterGOC::Think(CStateManager& mgr, float dt) {
  if (mDelay > 0.f) {
    mDelay -= dt;
    if (mDelay <= 0.f) {
      RequestDeleteSet(mgr);
      return;
    }
  }
  bool isActive = false;
  if (!mOneShots.empty()) {
    for (rstl::vector< TUniqueId >::iterator it = mOneShots.begin(); it != mOneShots.end();) {
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(*it);
      if (component != nullptr) {
        isActive |= component->IsReallyActive();
      }
      if (component == nullptr || !component->IsReallyActive()) {
        EraseAt(mOneShotEntities, it - mOneShots.begin());
        rstl::erase_unordered(mOneShots, it);
      } else {
        ++it;
      }
    }
  } else if (!xea_) {
    for (rstl::vector< TUniqueId >::iterator it = mSet.begin(); it != mSet.end();) {
      if (mgr.GetObjectManager().GetComponentById(*it) == nullptr) {
        it = mSet.erase(it);
      } else {
        ++it;
      }
    }
    if (mSet.empty()) {
      RequestDeleteSet(mgr);
    }
    return;
  }
  if (!isActive && xea_ && !ShouldWaitForGeneratedGenerators(mgr)) {
    RequestDeleteSet(mgr);
  }
}

NGeneration::EResetResult CGeneratorDeleterGOC::ResetForGeneration(CStateManager& mgr,
                                                                   const NGeneration::SGenerateOptions& options) {
  mSet.clear();
  mOneShots.clear();
  mOneShotEntities.clear();
  xc0_.clear();
  xd0_.clear();
  mDelay = AsReal(Properties< SLdrGeneratorDeleter >().mGenerateDeleterOptions.x0_);
  xea_ = false;
  xf0_ = SLdrDeleteMySetAfterOneShotsActionPayload();
  return NGeneration::EResetResult(0);
}

void CGeneratorDeleterGOC::SetPooledObjects(const rstl::memory_array< const TUniqueId >& objects) {
  mPooledObjects = rstl::vector< TUniqueId >(objects.begin(), objects.end(), rstl::rmemory_allocator());
}

void CGeneratorDeleterGOC::AssignSet(CStateManager& mgr, const rstl::memory_array< const TUniqueId >& set) {
  mSet = rstl::vector< TUniqueId >(set.begin(), set.end(), rstl::rmemory_allocator());
  ConfigureFromAttachedObjects(mgr);
  mThinkSlot.SetActive(ShouldThink());
}

void CGeneratorDeleterGOC::ConfigureFromAttachedObjects(CStateManager& mgr) {
  static const struct {
    EGOComponentType mType;
    NScriptMsg::EScriptEvent mStarted;
    NScriptMsg::EScriptEvent mFinished;
  } skOneShots[] = {
      {EGOComponentType(0xcd098f70), CEffectGOC::GetStartedEvent(), CEffectGOC::GetFinishedEvent()},
      {EGOComponentType(0xfdd83489), skNone, CSoundGOC::GetSoundCompletedEvent()},
      {EGOComponentType(0xb692d28b), skNone, skNone}, // CProjectileGOC
      {EGOComponentType(0xcd85a847), skNone, skNone}, // CShockWaveGOC
      {EGOComponentType(0x986ad9ea), skNone, skNone}, // CCreatureBaseGOC
      {EGOComponentType(0x021c14b0), skNone, skNone}, // CExplosionGOC
      {EGOComponentType(0x481ea5af), skNone, skNone}, // CPickupGOC
      {EGOComponentType(0x9e219714), skNone, skNone}, // COriginatorProxyGOC
  };
  mOneShotEntities.reserve(mSet.size());
  mOneShots.reserve(mSet.size());
  CStateManagerObject& objects = mgr.ObjectManager();
  int count = 0;
  for (const TUniqueId id : mSet) {
    CEntityGOC* const entity = CEntityGOC::CastToPtr(objects.ComponentByIdEvenIfInLimbo(id));
    if (entity == nullptr) {
      continue;
    }
    for (const auto& oneShot : skOneShots) {
      const NScriptMsg::EScriptEvent started = oneShot.mStarted;
      const NScriptMsg::EScriptEvent finished = oneShot.mFinished;
      for (int i = 0; i < entity->GetComponentTypes().size(); ++i) {
        if (entity->GetComponentTypes()[i] != oneShot.mType) {
          continue;
        }
        const TUniqueId componentId = entity->GetComponentIds()[i];
        if (started == skNone) {
          rstl::make_room(mOneShots);
          mOneShots.push_back(componentId);
          rstl::make_room(mOneShotEntities);
          mOneShotEntities.push_back(id);
        }
        if (!(started == skNone) || !(finished == skNone)) {
          if (CGameObjectComponent* const component = objects.ComponentByIdEvenIfInLimbo(componentId)) {
            const CSoundGOC* const sound = CSoundGOC::CastToConstPtr(component);
            if (sound == nullptr || static_cast< const SLdrSound& >(sound->GetProperties()).x94_) {
              SConnectionList& connections = component->ConnectionListOwnedCopy();
              if (!xeb_) {
                connections.reserve(connections.size() + 2);
                if (!(started == skNone)) {
                  connections.push_back(
                      SConnection(started, skAddSenderAsOneShot, SConnectionTarget(kInvalidEditorId, GetUniqueId())));
                }
                if (!(finished == skNone)) {
                  connections.push_back(SConnection(finished, skRemoveSenderAsOneShot,
                                                    SConnectionTarget(kInvalidEditorId, GetUniqueId())));
                }
              } else {
                // The last one takes the place of the one before it: a reference is assigned to.
                SConnection& connection = connections[connections.size() - 2];
                connection.mTarget.mUniqueId = GetUniqueId();
                connection = connections[connections.size() - 1];
                connection.mTarget.mUniqueId = GetUniqueId();
              }
            }
          }
        }
        entity->SetHasDeleter();
        ++count;
      }
    }
    const TUniqueId generator = entity->GetFirstComponentByInterfaceType(objects, kCI_Generator);
    if (objects.GetComponentByIdEvenIfInLimbo(generator) != nullptr) {
      rstl::make_room(xc0_);
      xc0_.push_back(generator);
    }
    const TUniqueId aiGenerator = entity->GetFirstComponentByInterfaceType(objects, kCI_AIGenerator);
    if (objects.GetComponentByIdEvenIfInLimbo(aiGenerator) != nullptr) {
      rstl::make_room(xd0_);
      xd0_.push_back(aiGenerator);
    }
  }
  mOneShots.reserve(count);
  mOneShotEntities.reserve(count);
  WaitForOneShots();
  xeb_ = true;
}

bool CGeneratorDeleterGOC::ShouldThink() const {
  return IsReallyActive() && !mSet.empty();
}

void CGeneratorDeleterGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(ShouldThink());
}

void CGeneratorDeleterGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  ConfigureFromAttachedObjects(mgr);
}

void CGeneratorDeleterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(ShouldThink());
  const SLdrGenerateDeleterOptions& options = Properties< SLdrGeneratorDeleter >().mGenerateDeleterOptions;
  if ((!IsReallyActiveButForLayer() && options.x6_) || (!IsLayerActive() && options.x7_)) {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  }
}

void CGeneratorDeleterGOC::DeleteSetInternal(CStateManager& mgr) {
  mThinkSlot.SetActive(false);
  if (!mSet.empty()) {
    CStateManagerObject& objects = mgr.ObjectManager();
    if (CGeneratorGOC::CastToPtr(objects.ComponentById(mGeneratorId)) != nullptr) {
      for (const TUniqueId id : mSet) {
        CGameObjectComponent* const component = objects.ComponentById(id);
        if (component != nullptr) {
          if (CEntityGOC* const entity = component->EntityGOC()) {
            entity->PoolObject(mgr, CScriptMsg::Create(skDelete, kInvalidUniqueId, id, rstl::rc_ptr< const SLdrActionPayload >(), skNone),
                               CEntityGOC::kUI_Yes);
          }
        }
      }
    } else {
      for (const TUniqueId id : mSet) {
        objects.DeleteComponentRequest(id);
      }
    }
    mSet.clear();
    QueueScriptMsgs(skSetDeleted, mgr);
    for (int i = 0; i < mPooledObjects.size(); ++i) {
      mPooledObjects[i] = TUniqueId(mPooledObjects[i].Value(), mPooledObjects[i].Version() + 1);
    }
    if (CGeneratorGOC* const generator = CGeneratorGOC::CastToPtr(objects.ComponentById(mGeneratorId))) {
      generator->NotifyDeleterEnteringPool(GetUniqueId());
    }
  }
}

void CGeneratorDeleterGOC::RequestDeleteSet(CStateManager& mgr) {
  if (mGeneratorId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  } else {
    DeleteSetInternal(mgr);
  }
}

void CGeneratorDeleterGOC::DeleteMySetAfterOneShots_PostPumpScriptMsgs(CStateManager& mgr) {
  if (mOneShotEntities.empty() && !ShouldWaitForGeneratedGenerators(mgr)) {
    RequestDeleteSet(mgr);
  } else {
    if (xf0_.x8_) {
      for (rstl::vector< TUniqueId >::iterator it = mSet.begin(); it != mSet.end();) {
        const TUniqueId id = *it;
        if (rstl::find(mOneShotEntities.begin(), mOneShotEntities.end(), id) == mOneShotEntities.end()) {
          mgr.ObjectManager().DeleteComponentRequest(id);
          it = mSet.erase(it);
        } else {
          ++it;
        }
      }
    }
    xea_ = true;
  }
  xf0_ = SLdrDeleteMySetAfterOneShotsActionPayload();
}

bool CGeneratorDeleterGOC::ShouldWaitForGeneratedGenerators(const CStateManager& mgr) const {
  if (Properties< SLdrGeneratorDeleter >().mGenerateDeleterOptions.x5_) {
    for (const TUniqueId id : xc0_) {
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
      if (component != nullptr && component->IsReallyActive() &&
          static_cast< const CGeneratorGOC* >(component)->HasActiveDeleter(mgr)) {
        return true;
      }
    }
    for (const TUniqueId id : xd0_) {
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
      if (component != nullptr && component->IsReallyActive() &&
          static_cast< const CAIGeneratorGOC* >(component)->HasActiveDeleter(mgr)) {
        return true;
      }
    }
  }
  return false;
}
