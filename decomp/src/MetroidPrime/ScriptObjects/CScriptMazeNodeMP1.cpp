#include "MetroidPrime/ScriptObjects/CScriptMazeNodeMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSinglePathMazeMP1.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/NScriptObjectHelper.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptEffectMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

static NScriptMsg::EScriptAction skGenerate = {'GRNL'};

// A file on the GameCube game's disc.
// The 300 mazes the game picks from. Game data, so it isn't in the source: the build copies it from the player's own game
// (tools/decomp_main.py).
__attribute__((used)) static int skMazeSeeds[300];

CScriptMazeNodeMP1::CScriptMazeNodeMP1(const CEntityInfoMP1& info, const CTransform4f& xf, int column, int row,
                                       EUpOrRight side, const CVector3f& actorPos, const CVector3f& triggerPos,
                                       const CVector3f& effectPos, int activationDelay)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(), CActorParametersMP1(), kInvalidUniqueId)
, mColumn(column)
, mRow(row)
, mSide(side)
, mGateEffectId(kInvalidUniqueId)
, mMsgTimer(1.f)
, mActorId(kInvalidUniqueId)
, mActorPos(actorPos)
, mTriggerId(kInvalidUniqueId)
, mTriggerPos(triggerPos)
, mEffectId(kInvalidUniqueId)
, mEffectPos(effectPos)
, mNumLoaded(0)
, mActivationDelay(activationDelay)
, mActivationTimer(0)
, mHasPuddle(false)
, mHasGate(false)
, mGateActive(true) {}

CScriptMazeNodeMP1::~CScriptMazeNodeMP1() {}

void* CScriptMazeNodeMP1::TypesMatch(int type) const {
  return type == kTI_CScriptMazeNodeMP1 ? const_cast< CScriptMazeNodeMP1* >(this) : CActorMP1::TypesMatch(type);
}

void CScriptMazeNodeMP1::GenerateBarrier(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
    if (!(it->mEvent == TranslateScriptStateToEvent(kSS_MaxReached, true)) || !(it->mAction == skGenerate)) {
      continue;
    }
    CEntityMP1* const entity = logic.ObjectById(logic.GetIdForScript(it->GetTarget()));
    CScriptEffectMP1* const effect = TCastToPtr< CScriptEffectMP1 >(entity);
    CScriptActorMP1* const actor = TCastToPtr< CScriptActorMP1 >(entity);
    CScriptTriggerMP1* const trigger = TCastToPtr< CScriptTriggerMP1 >(entity);
    if (effect == nullptr && actor == nullptr && trigger == nullptr) {
      continue;
    }
    if (effect != nullptr && mHasGate) {
      continue;
    }
    const TUniqueId id = NScriptObjectHelper::LoadScriptObject< IMP1EntityBaseGOC >(
        mgr, *GetOwnerGOC(), it->GetTarget().mEditorId, GetOwnerGOC()->GetUniqueId(), mNumLoaded++,
        CVector3f::skZeroVector, 1.f, 1.f, true);
    if (CActorMP1* const object = static_cast< CActorMP1* >(logic.ObjectById(id))) {
      if (effect != nullptr) {
        object->SetTranslation(GetTranslation() + mEffectPos);
        mEffectId = id;
      }
      if (actor != nullptr) {
        object->SetTranslation(GetTranslation() + mActorPos);
        mActorId = id;
      }
      if (trigger != nullptr) {
        object->SetTranslation(GetTranslation() + mTriggerPos);
        mTriggerId = id;
      }
      if (mActivationDelay > 0) {
        mActivationTimer = mActivationDelay;
      } else {
        logic.DeliverScriptMsg(object, GetUniqueId(), kSM_Activate);
      }
    }
  }
}

void CScriptMazeNodeMP1::DeleteBarrier(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.DeleteObjectRequest(mEffectId);
  logic.DeleteObjectRequest(mActorId);
  logic.DeleteObjectRequest(mTriggerId);
  logic.DeleteObjectRequest(mGateEffectId);
  mEffectId = mActorId = mTriggerId = mGateEffectId = kInvalidUniqueId;
}

void CScriptMazeNodeMP1::SendBarrierMsg(CStateManager& mgr, EScriptObjectMessage msg) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  GameLogicMP1(mgr).DeliverScriptMsg(logic.ObjectById(mEffectId), GetUniqueId(), msg);
  GameLogicMP1(mgr).DeliverScriptMsg(logic.ObjectById(mActorId), GetUniqueId(), msg);
  GameLogicMP1(mgr).DeliverScriptMsg(logic.ObjectById(mTriggerId), GetUniqueId(), msg);
  GameLogicMP1(mgr).DeliverScriptMsg(logic.ObjectById(mGateEffectId), GetUniqueId(), msg);
}

void CScriptMazeNodeMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  if (GetActive()) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    switch (msg) {
    case kSM_InitializedInArea:
      if (logic.SinglePathMaze() == nullptr) {
        rstl::single_ptr< CSinglePathMazeMP1 > maze(NEW CSinglePathMazeMP1(4, 4, 5, 3));
        maze->CreateMaze(skMazeSeeds[Area()->Random().Next() % 300]);
        maze->SolveMaze();
        maze->AddGimmicks();
        logic.SetSinglePathMaze(rstl::move(maze));
      }
      break;
    case kSM_Action: {
      CSinglePathMazeMP1* const maze = logic.SinglePathMaze();
      if (maze == nullptr) {
        break;
      }
      const SMazeCell& cell = maze->GetMazePoint(mColumn, mRow);
      bool blocked = false;
      if (mSide == kUOR_Up && cell.mOpenTop) {
        if (cell.mGateTop) {
          blocked = true;
          mHasGate = true;
        }
      } else if (mSide == kUOR_Right && cell.mOpenRight) {
        if (cell.mGateRight) {
          blocked = true;
          mHasGate = true;
        }
      } else {
        blocked = true;
      }
      if (blocked) {
        GenerateBarrier(mgr);
      }
      if (mSide == kUOR_Right && cell.mPuddle) {
        mHasPuddle = true;
      }
      if (mHasGate) {
        for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
          if (it->mEvent == TranslateScriptStateToEvent(kSS_Modify, true) && it->mAction == skGenerate) {
            const TUniqueId id = NScriptObjectHelper::LoadScriptObject< IMP1EntityBaseGOC >(
                mgr, *GetOwnerGOC(), it->GetTarget().mEditorId, GetOwnerGOC()->GetUniqueId(), mNumLoaded++,
                CVector3f::skZeroVector, 1.f, 1.f, true);
            mGateEffectId = id;
            if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(id))) {
              actor->SetTranslation(GetTranslation() + mEffectPos);
              logic.DeliverScriptMsg(actor, GetUniqueId(), kSM_Activate);
            }
            break;
          }
        }
      }
      if (mHasPuddle) {
        int count = 0;
        for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
          if ((it->mEvent == TranslateScriptStateToEvent(kSS_Closed, true) ||
               it->mEvent == TranslateScriptStateToEvent(kSS_DeactivateState, true)) &&
              it->mAction == skGenerate) {
            ++count;
          }
        }
        mPuddleObjectIds.reserve(count);
        for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
          if ((it->mEvent == TranslateScriptStateToEvent(kSS_Closed, true) ||
               it->mEvent == TranslateScriptStateToEvent(kSS_DeactivateState, true)) &&
              it->mAction == skGenerate) {
            const TUniqueId id = NScriptObjectHelper::LoadScriptObject< IMP1EntityBaseGOC >(
                mgr, *GetOwnerGOC(), it->GetTarget().mEditorId, GetOwnerGOC()->GetUniqueId(), mNumLoaded++,
                CVector3f::skZeroVector, 1.f, 1.f, true);
            if (CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic.ObjectById(id))) {
              mPuddleObjectIds.push_back(actor->GetUniqueId());
              actor->SetTransform(GetTransform());
              if (it->mEvent == TranslateScriptStateToEvent(kSS_Closed, true)) {
                logic.DeliverScriptMsg(actor, GetUniqueId(), kSM_Activate);
              }
            }
          }
        }
      }
      break;
    }
    case kSM_SetToZero: {
      CSinglePathMazeMP1* const maze = logic.SinglePathMaze();
      if (maze == nullptr || !mHasPuddle ||
          rstl::find(mPuddleObjectIds.begin(), mPuddleObjectIds.end(), sender) == mPuddleObjectIds.end()) {
        break;
      }
      for (auto it = mPuddleObjectIds.begin(); it != mPuddleObjectIds.end(); ++it) {
        if (CEntityMP1* const entity = logic.ObjectById(*it)) {
          if (!entity->GetActive()) {
            logic.DeliverScriptMsg(entity, GetUniqueId(), kSM_Activate);
          } else {
            logic.DeleteObjectRequest(entity->GetUniqueId());
          }
        }
      }
      // The ways out of its cell are open now.
      for (TMP1ObjectIterator< TActorMP1List > it(logic.GameObjectSmallList(kGOL_Actor));
           IMP1EntityBaseGOC* const object = it.Next();) {
        CScriptMazeNodeMP1* const node = TCastToPtr< CScriptMazeNodeMP1 >(*object->EntityMP1());
        if (node == nullptr) {
          continue;
        }
        if (node->IsAt(mColumn - 1, mRow, kUOR_Right)) {
          SMazeCell& cell = maze->MazePoint(node->mColumn, node->mRow);
          if (!cell.mOpenRight) {
            cell.mOpenRight = true;
            node->OpenWay(mgr);
          }
        }
        if (node->IsAt(mColumn, mRow, kUOR_Right)) {
          SMazeCell& cell = maze->MazePoint(node->mColumn, node->mRow);
          if (!cell.mOpenRight) {
            cell.mOpenRight = true;
            node->OpenWay(mgr);
          }
        }
        if (node->IsAt(mColumn, mRow, kUOR_Up)) {
          SMazeCell& cell = maze->MazePoint(node->mColumn, node->mRow);
          if (!cell.mOpenTop) {
            cell.mOpenTop = true;
            node->OpenWay(mgr);
          }
        }
        if (node->IsAt(mColumn, mRow + 1, kUOR_Up)) {
          SMazeCell& cell = maze->MazePoint(node->mColumn, node->mRow);
          if (!cell.mOpenTop) {
            cell.mOpenTop = true;
            node->OpenWay(mgr);
          }
        }
      }
      break;
    }
    case kSM_Deleted:
      if (logic.GetSinglePathMaze() != nullptr) {
        logic.SetSinglePathMaze(rstl::single_ptr< CSinglePathMazeMP1 >());
      }
      DeleteBarrier(mgr);
      break;
    case kSM_Deactivate:
      DeleteBarrier(mgr);
      break;
    default:
      break;
    }
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptMazeNodeMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  if (mActivationTimer > 0 && --mActivationTimer == 0) {
    SendBarrierMsg(mgr, kSM_Activate);
  }
  if (mHasGate) {
    mMsgTimer -= dt;
    if (mMsgTimer <= 0.f) {
      mMsgTimer = 1.f;
      if (mGateActive) {
        mGateActive = false;
        SendBarrierMsg(mgr, kSM_Deactivate);
      } else {
        mGateActive = true;
        SendBarrierMsg(mgr, kSM_Activate);
      }
    }
  }
}
