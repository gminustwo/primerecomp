#include "MetroidPrime/ScriptObjects/CScriptGeneratorMP1.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptCameraShakerMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerSwarmMP1.hpp"
#include "MetroidPrime/NEntityUtilsMP1.hpp"
#include "MetroidPrime/NScriptObjectHelper.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptVisorGooMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

static NScriptMsg::EScriptAction skGenerate = {'GRNL'};

CScriptGeneratorMP1::CScriptGeneratorMP1(const CEntityInfoMP1& info, int spawnCount, bool noReuseFollowers,
                                         const CVector3f& offset, bool noInheritTransform, float minScale,
                                         float maxScale)
: CEntityMP1(info)
, mSpawnCount(spawnCount)
, mNoReuseFollowers(noReuseFollowers)
, mNoInheritTransform(noInheritTransform)
, mOffset(offset)
, mMinScale(minScale)
, mMaxScale(maxScale)
, mNumLoaded(0) {}

CScriptGeneratorMP1::~CScriptGeneratorMP1() {}

void CScriptGeneratorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  if (msg == kSM_SetToZero && GetActive()) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    rstl::vector< TUniqueId > targets;
    FindAllTargetObjects(mgr, targets);
    if (targets.empty()) {
      targets.push_back(sender);
    }
    rstl::vector< rstl::pair< TUniqueId, CGuid > > objects;
    objects.reserve(GetConnectionList().size());
    BuildGenerationList(mgr, objects);

    for (int i = 0; i < mSpawnCount; ++i) {
      if (objects.size() == 0 || targets.size() == 0) {
        break;
      }
      int objectIdx = int(Area()->Random().Float() * objects.size() * 0.99f);
      const int targetIdx = int(Area()->Random().Float() * targets.size() * 0.99f);

      // Sounds come first, then what shakes the camera.
      bool found = false;
      for (int j = 0; j < objects.size(); ++j) {
        if (TCastToConstPtr< CScriptSoundMP1 >(logic.GetObjectById(objects[j].first)) != nullptr) {
          objectIdx = j;
          found = true;
          break;
        }
      }
      if (!found) {
        for (int j = 0; j < objects.size(); ++j) {
          if (TCastToConstPtr< CScriptCameraShakerMP1 >(logic.GetObjectById(objects[j].first)) != nullptr) {
            objectIdx = j;
            break;
          }
        }
      }

      const rstl::pair< TUniqueId, CGuid > object = objects[objectIdx];
      CEntityMP1* const original = logic.ObjectById(object.first);
      CEntityMP1* const target = logic.ObjectById(targets[targetIdx]);
      if (original == nullptr || target == nullptr) {
        break;
      }

      bool generate = true;
      if (const CScriptVisorGooMP1* const goo = TCastToPtr< CScriptVisorGooMP1 >(original)) {
        if (const CWallCrawlerSwarmMP1* const swarm = TCastToPtr< CWallCrawlerSwarmMP1 >(target)) {
          generate = goo->CanAddVisorGooSplat(mgr, swarm->GetLastKilledOffset() + mOffset) &&
                     !logic.GetVisorEffectManager()->IsAtMaxVisorGoo(mgr);
        }
      }
      if (generate) {
        const TUniqueId id = NScriptObjectHelper::LoadScriptObject< IMP1EntityBaseGOC >(
            mgr, *GetOwnerGOC(), object.second, sender, mNumLoaded++, mOffset, mMinScale,
            mMaxScale, mNoInheritTransform);
        if (id != kInvalidUniqueId) {
          CEntityMP1* const entity = logic.ObjectById(id);
          {
            CActorMP1* const actor = TCastToPtr< CActorMP1 >(entity);
            const CActorMP1* const targetActor = TCastToPtr< CActorMP1 >(target);
            const CWallCrawlerSwarmMP1* const swarm = TCastToPtr< CWallCrawlerSwarmMP1 >(target);
            if (actor != nullptr && swarm != nullptr) {
              if (!mNoInheritTransform) {
                actor->SetTransform(swarm->GetTransform());
              }
              actor->SetTranslation(swarm->GetLastKilledOffset() + mOffset);
            } else if (actor != nullptr && targetActor != nullptr) {
              if (!mNoInheritTransform) {
                actor->SetTransform(targetActor->GetTransform());
              }
              actor->SetTranslation(targetActor->GetTranslation() + mOffset);
            }
          }
          if (entity != nullptr) {
            // Once more, as in the GameCube game
            CEntityMP1* const generated = logic.ObjectById(id);
            CActorMP1* const actor = TCastToPtr< CActorMP1 >(generated);
            const CActorMP1* const targetActor = TCastToPtr< CActorMP1 >(target);
            const CWallCrawlerSwarmMP1* const swarm = TCastToPtr< CWallCrawlerSwarmMP1 >(target);
            if (actor != nullptr) {
              if (swarm != nullptr) {
                if (!mNoInheritTransform) {
                  actor->SetTransform(swarm->GetTransform());
                }
                actor->SetTranslation(swarm->GetLastKilledOffset() + mOffset);
              } else if (targetActor != nullptr) {
                if (!mNoInheritTransform) {
                  actor->SetTransform(targetActor->GetTransform());
                }
                actor->SetTranslation(targetActor->GetTranslation() + mOffset);
              }
              const float factor = Area()->Random().RangeF(mMinScale, mMaxScale);
              if (actor->HasModelData()) {
                CModelDataMP1& model = *actor->ModelData();
                const CVector3f scale = factor * model.GetScale();
                if (!close_enough(CScale3f(scale), model.GetScale3f(), 0.0001f)) {
                  model.SetScale(scale);
                }
              }
            } else {
              CScriptCameraShakerMP1* const shaker = TCastToPtr< CScriptCameraShakerMP1 >(generated);
              if (shaker != nullptr && targetActor != nullptr) {
                if (!mNoInheritTransform) {
                  shaker->SetTransform(targetActor->GetTransform());
                }
                shaker->SetTranslation(targetActor->GetTranslation() + mOffset);
              }
            }
            logic.DeliverScriptMsg(generated, GetUniqueId(), kSM_Activate);
            if (CPhysicsActorMP1* const physicsActor = TCastToPtr< CPhysicsActorMP1 >(generated)) {
              if (CPhysicsObject* const physics = physicsActor->PhysicsObject(mgr)) {
                physics->TeleportObject(physicsActor->GetTransform(), CPhysicsObject::ERetainPrevious(0));
              }
            }
          }
        }
      }

      objects.erase(objects.begin() + objectIdx);
      if (mNoReuseFollowers) {
        targets.erase(targets.begin() + targetIdx);
      }
    }
  }
  CEntityMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptGeneratorMP1::FindAllTargetObjects(CStateManager& mgr, rstl::vector< TUniqueId >& targets) {
  targets.reserve(GetConnectionList().size() == 0 ? 1 : GetConnectionList().size());
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!IsMP1Connection(mgr, *it, kSS_Zero, kSM_Follow, true)) {
      continue;
    }
    const TUniqueId id = GameLogicMP1(mgr).GetIdForScript(it->GetTarget());
    if (id != kInvalidUniqueId) {
      const CEntityMP1* const entity = GameLogicMP1(mgr).GetObjectById(id);
      if (entity != nullptr && entity->GetActive()) {
        targets.push_back(id);
      }
    }
  }
}

void CScriptGeneratorMP1::BuildGenerationList(CStateManager& mgr,
                                              rstl::vector< rstl::pair< TUniqueId, CGuid > >& objects) {
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!(it->mEvent == TranslateScriptStateToEvent(kSS_Zero, true))) {
      continue;
    }
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const TUniqueId id = logic.GetIdForScript(it->GetTarget());
    if (id == kInvalidUniqueId) {
      continue;
    }
    const CEntityMP1* const entity = logic.ObjectById(id);
    if (it->mAction == skGenerate) {
      if (entity != nullptr) {
        objects.push_back(rstl::pair< TUniqueId, CGuid >(id, it->GetTarget().mEditorId));
      }
    } else {
      logic.DeliverScriptMsg(id, GetUniqueId(),
                             NEntityUtilsMP1::TranslateScriptActionToMessage(mgr, *it, it->mAction, true));
    }
  }
}
