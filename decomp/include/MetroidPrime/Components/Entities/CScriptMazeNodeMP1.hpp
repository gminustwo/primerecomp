#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptMazeNodeMP1.hpp"
#include "types.h"

class CTransform4f;
class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptMazeNodeMP1 : public CEntityMP1 {
public:
  enum EUpOrRight { kUOR_Unknown0 }; // its values are not known yet

  CScriptMazeNodeMP1(const CEntityInfoMP1& info, const CTransform4f& xf, int col, int row, EUpOrRight side,
                     const CVector3f& actorPos, const CVector3f& triggerPos, const CVector3f& effectPos, int a);
  ~CScriptMazeNodeMP1() override;

private:
  char x20_[0x260];
};
CHECK_SIZEOF(CScriptMazeNodeMP1, 0x280);
