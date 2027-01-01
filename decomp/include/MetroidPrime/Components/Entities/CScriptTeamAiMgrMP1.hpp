#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// How many of a group may attack at once, and how often.
class CScriptTeamAiMgrDataMP1 {
public:
  enum ETeamFormation : int;

  CScriptTeamAiMgrDataMP1(uint aiCount, uint meleeCount, uint projectileCount, uint unknownCount,
                          uint maxMeleeAttackers, uint maxProjectileAttackers, ETeamFormation formation,
                          float meleeInterval, float projectileInterval);

private:
  uint mAiCount;
  uint mMeleeCount;
  uint mProjectileCount;
  uint mUnknownCount;
  uint mMaxMeleeAttackers;
  uint mMaxProjectileAttackers;
  ETeamFormation mFormation;
  float mMeleeInterval;
  float mProjectileInterval;
};

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptTeamAiMgrMP1 : public CEntityMP1 {
public:
  CScriptTeamAiMgrMP1(const CEntityInfoMP1& info, const CScriptTeamAiMgrDataMP1& data);
  ~CScriptTeamAiMgrMP1() override;

private:
  char x20_[0x60];
};
CHECK_SIZEOF(CScriptTeamAiMgrMP1, 0x80);
