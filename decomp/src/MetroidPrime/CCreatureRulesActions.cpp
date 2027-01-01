#include "MetroidPrime/CCreatureRulesActions.hpp"

#include "MetroidPrime/CRuleAction.hpp"
#include "MetroidPrime/NRulesUtils.hpp"
#include "rstl/algorithm.hpp"

static const uint skActions[] = {
    'NONE', 'APCL', 'SBRK', 'OBMP', 'SBMP', 'OCTR', 'SCTR', 'OCBR', 'SCBR', 'TCHD', 'ODAM', 'SDAM',
    'SSDM', 'SDIS', 'SEXP', 'SHTR', 'OHTR', 'HRLS', 'HHRS', 'HKRS', 'HRLO', 'SGRP', 'OGRP', 'OIKI',
    'SIKI', 'OKIL', 'SKIL', 'OKNO', 'SKNO', 'AKBO', 'SNDF', 'SNDR', 'OFLI', 'OPUS', 'SPUS', 'OTRM',
    'ORFL', 'SRFL', 'SRLR', 'SEVA', 'SEVU', 'SFLI', 'OSLV', 'AFTO', 'SSTR', 'OSTR', 'SSRO', 'OSRO',
    'SDAR', 'ODAR', 'SAHR', 'OAHR', 'SDEA', 'ODEA', 'HPRS', 'HPRO', 'TBRK', 'PAUS', 'MESS', 'MESA',
    'MESP', 'SE00', 'SE01', 'SE02', 'SE03', 'SE04', 'SE05', 'SE06', 'SE07', 'SE08', 'SE09', 'SE10',
    'SE11', 'SE12', 'SE13', 'SE14', 'SE15', 'SE16', 'SE17', 'SE18', 'SE19', 'SE20',
};

static const NRulesUtils::SActionResult skOtherContactTypes[] = {
    {'OKIL', EContactType(17), nullptr, 0}, {'OIKI', EContactType(16), nullptr, 0},
    {'OCTR', EContactType(4), nullptr, 0}, {'OCBR', EContactType(34), nullptr, 0},
    {'ODAM', EContactType(6), nullptr, 0}, {'OKNO', EContactType(18), nullptr, 0},
    {'OBMP', EContactType(1), nullptr, 0}, {'OHTR', EContactType(14), nullptr, 0},
    {'HRLO', EContactType(10), nullptr, 0}, {'OFLI', EContactType(8), nullptr, 0},
    {'APCL', EContactType(2), nullptr, 0}, {'OSLV', EContactType(22), nullptr, 0},
    {'OGRP', EContactType(26), nullptr, 0}, {'OTRM', EContactType(21), nullptr, 0},
    {'ORFL', EContactType(15), nullptr, 0}, {'AKBO', EContactType(13), nullptr, 0},
    {'OSTR', EContactType(27), nullptr, 0}, {'OSRO', EContactType(28), nullptr, 0},
    {'ODAR', EContactType(30), nullptr, 0}, {'OAHR', EContactType(31), nullptr, 0},
    {'ODEA', EContactType(32), nullptr, 0}, {'HPRO', EContactType(33), nullptr, 0},
    {'SKIL', EContactType(3), nullptr, 0}, {'SIKI', EContactType(3), nullptr, 0},
    {'SDAM', EContactType(3), nullptr, 0},
};

static const NRulesUtils::SActionResult skSelfContactTypes[] = {
    {'SKIL', EContactType(17), nullptr, 0}, {'SIKI', EContactType(16), nullptr, 0},
    {'SCTR', EContactType(4), nullptr, 0}, {'SCBR', EContactType(34), nullptr, 0},
    {'TCHD', EContactType(5), nullptr, 0}, {'SDAM', EContactType(6), nullptr, 0},
    {'SSDM', EContactType(29), nullptr, 0}, {'SRLR', EContactType(0), nullptr, 0},
    {'SBMP', EContactType(1), nullptr, 0}, {'SHTR', EContactType(14), nullptr, 0},
    {'HRLS', EContactType(10), nullptr, 0}, {'HHRS', EContactType(11), nullptr, 0},
    {'HKRS', EContactType(12), nullptr, 0}, {'SKNO', EContactType(18), nullptr, 0},
    {'SGRP', EContactType(26), nullptr, 0}, {'SPUS', EContactType(20), nullptr, 0},
    {'SDIS', EContactType(0), nullptr, 0}, {'SFLI', EContactType(8), nullptr, 0},
    {'APCL', EContactType(2), nullptr, 0}, {'SEXP', EContactType(7), nullptr, 0},
    {'SRFL', EContactType(15), nullptr, 0}, {'SBRK', EContactType(9), nullptr, 0},
    {'SEVA', EContactType(19), nullptr, 0}, {'SEVU', EContactType(23), nullptr, 0},
    {'SNDF', EContactType(24), nullptr, 0}, {'SNDR', EContactType(24), nullptr, 0},
    {'SSTR', EContactType(27), nullptr, 0}, {'SSRO', EContactType(28), nullptr, 0},
    {'SDAR', EContactType(30), nullptr, 0}, {'SAHR', EContactType(31), nullptr, 0},
    {'SDEA', EContactType(32), nullptr, 0}, {'HPRS', EContactType(33), nullptr, 0},
    {'OKIL', EContactType(3), nullptr, 0}, {'OIKI', EContactType(3), nullptr, 0},
    {'ODAM', EContactType(3), nullptr, 0}, {'AFTO', EContactType(25), nullptr, 0},
};

CCreatureRulesActions::CCreatureRulesActions()
: mHasNone(false), mHasTriggerBreakpoint(false), mHasPauseGame(false), mScriptEventOffset(-1) {}

CCreatureRulesActions::~CCreatureRulesActions() {}

void CCreatureRulesActions::Initialize() { InitializeActionResultMap(); }

void CCreatureRulesActions::InitializeActionResultMap() {
  mActions.reserve(sizeof(skActions) / sizeof(skActions[0]));
  for (uint name : skActions) {
    mActions.push_back(CRuleSetEvaluator::SActionResultPair(name));
  }
  rstl::sort(mActions.begin(), mActions.end());
  mHasNone = false;
  mHasTriggerBreakpoint = false;
  mHasPauseGame = false;
  mScriptEventOffset = -1;
}

void CCreatureRulesActions::Clear() {
  mHasNone = false;
  mHasTriggerBreakpoint = false;
  mHasPauseGame = false;
  mScriptEventOffset = -1;
  for (CRuleSetEvaluator::SActionResultPair& action : mActions) {
    action.mRun = false;
  }
}

CRuleSetEvaluator::EActionResult CCreatureRulesActions::UpdateActionIfPresent(const CRuleAction& action) {
  const auto it = rstl::binary_find(mActions.begin(), mActions.end(), action.GetName(), CRuleSetEvaluator::SNameLess());
  if (it == mActions.end()) {
    return CRuleSetEvaluator::kAR_Unknown;
  }
  it->mRun = true;
  switch (action.GetName()) {
  case 'MESS':
    return CRuleSetEvaluator::kAR_Message;
  case 'MESA':
    return CRuleSetEvaluator::kAR_MessageA;
  case 'MESP':
    return CRuleSetEvaluator::kAR_MessageP;
  case 'NONE':
    mHasNone = true;
    break;
  case 'TBRK':
    mHasTriggerBreakpoint = true;
    break;
  case 'PAUS':
    mHasPauseGame = true;
    break;
  case 'SE00':
    mScriptEventOffset = 0;
    break;
  case 'SE01':
    mScriptEventOffset = 1;
    break;
  case 'SE02':
    mScriptEventOffset = 2;
    break;
  case 'SE03':
    mScriptEventOffset = 3;
    break;
  case 'SE04':
    mScriptEventOffset = 4;
    break;
  case 'SE05':
    mScriptEventOffset = 5;
    break;
  case 'SE06':
    mScriptEventOffset = 6;
    break;
  case 'SE07':
    mScriptEventOffset = 7;
    break;
  case 'SE08':
    mScriptEventOffset = 8;
    break;
  case 'SE09':
    mScriptEventOffset = 9;
    break;
  case 'SE10':
    mScriptEventOffset = 10;
    break;
  case 'SE11':
    mScriptEventOffset = 11;
    break;
  case 'SE12':
    mScriptEventOffset = 12;
    break;
  case 'SE13':
    mScriptEventOffset = 13;
    break;
  case 'SE14':
    mScriptEventOffset = 14;
    break;
  case 'SE15':
    mScriptEventOffset = 15;
    break;
  case 'SE16':
    mScriptEventOffset = 16;
    break;
  case 'SE17':
    mScriptEventOffset = 17;
    break;
  case 'SE18':
    mScriptEventOffset = 18;
    break;
  case 'SE19':
    mScriptEventOffset = 19;
    break;
  case 'SE20':
    mScriptEventOffset = 20;
    break;
  }
  return CRuleSetEvaluator::kAR_Done;
}

TContactTypes CCreatureRulesActions::GetOtherContactType() const {
  return NRulesUtils::build_contact_flags(mActions, skOtherContactTypes, sizeof(skOtherContactTypes) / sizeof(skOtherContactTypes[0]));
}

TContactTypes CCreatureRulesActions::GetSelfContactType() const {
  return NRulesUtils::build_contact_flags(mActions, skSelfContactTypes, sizeof(skSelfContactTypes) / sizeof(skSelfContactTypes[0]));
}

bool CCreatureRulesActions::HasNoneResult() const { return mHasNone; }

bool CCreatureRulesActions::HasTriggerBreakpoint() const { return mHasTriggerBreakpoint; }

bool CCreatureRulesActions::HasPauseGame() const { return mHasPauseGame; }

int CCreatureRulesActions::GetScriptEventOffset() const { return mScriptEventOffset; }
