#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A place of a maze's wall: up or right of its cell.
class CScriptMazeNodeMP1 : public CActorMP1 {
public:
  enum EUpOrRight { kUOR_Up, kUOR_Right };

  CScriptMazeNodeMP1(const CEntityInfoMP1& info, const CTransform4f& xf, int column, int row, EUpOrRight side,
                     const CVector3f& actorPos, const CVector3f& triggerPos, const CVector3f& effectPos,
                     int activationDelay);
  ~CScriptMazeNodeMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;

private:
  void GenerateBarrier(CStateManager& mgr);
  void DeleteBarrier(CStateManager& mgr);
  void SendBarrierMsg(CStateManager& mgr, EScriptObjectMessage msg);
  inline bool IsAt(int column, int row, EUpOrRight side) const {
    return mColumn == column && mRow == row && mSide == side;
  }
  inline void OpenWay(CStateManager& mgr) {
    DeleteBarrier(mgr);
    mHasGate = false;
  }

  int mColumn;
  int mRow;
  EUpOrRight mSide;
  TUniqueId mGateEffectId;
  float mMsgTimer;
  TUniqueId mActorId;
  CVector3f mActorPos;
  TUniqueId mTriggerId;
  CVector3f mTriggerPos;
  TUniqueId mEffectId;
  CVector3f mEffectPos;
  rstl::vector< TUniqueId > mPuddleObjectIds;
  ushort mNumLoaded;    // new: the objects it has made
  int mActivationDelay; // new: frames until what it made gets its message
  int mActivationTimer;
  bool mHasPuddle : 1;
  bool mHasGate : 1;
  bool mGateActive : 1;

  friend struct SScriptMazeNodeMP1Layout;
};
struct SScriptMazeNodeMP1Layout {
  CHECK_OFFSETOF(CScriptMazeNodeMP1, mColumn, 0x1e8);
  CHECK_OFFSETOF(CScriptMazeNodeMP1, mPuddleObjectIds, 0x230);
  CHECK_OFFSETOF(CScriptMazeNodeMP1, mNumLoaded, 0x240);
  CHECK_OFFSETOF(CScriptMazeNodeMP1, mActivationTimer, 0x248);
};
CHECK_SIZEOF(CScriptMazeNodeMP1, 0x280);
