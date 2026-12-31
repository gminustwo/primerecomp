#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptActorRotateMP1 : public CEntityMP1 {
public:
  CScriptActorRotateMP1(const CEntityInfoMP1& info, const CVector3f& rotation, float maxTime, bool updateActors,
                        bool updateOnCreation, bool updateActive);
  ~CScriptActorRotateMP1() override;

private:
  char x20_[0x28];
};
CHECK_SIZEOF(CScriptActorRotateMP1, 0x48);
