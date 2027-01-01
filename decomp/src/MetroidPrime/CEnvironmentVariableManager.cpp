#include "MetroidPrime/CEnvironmentVariableManager.hpp"

#include "rstl/reserve_by_doubling.hpp"

CEnvironmentVariableManager::SEnvironmentVar::SEnvironmentVar()
: mId(CGuid::skInvalidGuidBase), mFlags(0), mValue(0), mDefault(0), mMinimum(0), mMaximum(0) {}

CEnvironmentVariableManager::CEnvironmentVariableManager() {}

CEnvironmentVariableManager::~CEnvironmentVariableManager() {}

void CEnvironmentVariableManager::SetVariables(rstl::vector< SEnvironmentVar >& vars) { mVars.swap(vars); }

void CEnvironmentVariableManager::AddMissingVariables(const rstl::vector< SEnvironmentVar >& vars) {
  mVars.reserve(ulong(long(vars.size())));
  for (const SEnvironmentVar& var : vars) {
    if (Var(var.mId) == nullptr) {
      rstl::reserve_by_doubling(mVars, ulong(long(mVars.size()) + 1), 1);
      mVars.push_back(var);
    }
  }
}

CEnvironmentVariableManager::SEnvironmentVar* CEnvironmentVariableManager::Var(const CGuid& id) {
  for (SEnvironmentVar& var : mVars) {
    if (var.mId == id) {
      return &var;
    }
  }
  return nullptr;
}

void CEnvironmentVariableManager::ResetValuesToDefault() {
  for (SEnvironmentVar& var : mVars) {
    var.mValue = var.mDefault;
  }
}

void CEnvironmentVariableManager::RemoveValues() { mVars.clear(); }

rstl::optional_object< int > CEnvironmentVariableManager::GetValue(const CGuid& id) const {
  const SEnvironmentVar* const var = GetVar(id);
  return var != nullptr ? rstl::optional_object< int >(var->mValue) : rstl::optional_object< int >();
}

const CEnvironmentVariableManager::SEnvironmentVar* CEnvironmentVariableManager::GetVar(const CGuid& id) const {
  for (int i = 0; i < mVars.size(); ++i) {
    if (mVars[i].mId == id) {
      return &mVars[i];
    }
  }
  return nullptr;
}

bool CEnvironmentVariableManager::SetValue(const CGuid& id, int value, int* from, int* to) {
  SEnvironmentVar* const var = Var(id);
  if (var == nullptr) {
    return false;
  }
  if (from != nullptr) {
    *from = var->mValue;
  }
  var->mValue = ConstrainValue(*var, value);
  if (to != nullptr) {
    *to = var->mValue;
  }
  return true;
}

int CEnvironmentVariableManager::ConstrainValue(const SEnvironmentVar& var, int value) const {
  if ((var.mFlags & SEnvironmentVar::kF_HasMinimum) != 0 && value < var.mMinimum) {
    value = var.mMinimum;
  }
  if ((var.mFlags & SEnvironmentVar::kF_HasMaximum) != 0 && value > var.mMaximum) {
    value = var.mMaximum;
  }
  return value;
}

bool CEnvironmentVariableManager::AddNewValue(const CGuid& id, int value, const rstl::string& name, int flags,
                                              int byDefault, int minimum, int maximum) {
  if (Var(id) != nullptr || id == CGuid::skInvalidGuidBase) {
    return false;
  }
  SEnvironmentVar var;
  var.mId = id;
  var.mName = name;
  var.mFlags = flags;
  var.mValue = value;
  var.mDefault = byDefault;
  var.mMinimum = minimum;
  var.mMaximum = maximum;
  rstl::reserve_by_doubling(mVars, ulong(long(mVars.size()) + 1), 1);
  mVars.push_back(var);
  return true;
}

bool CEnvironmentVariableManager::AddToValue(const CGuid& id, int value, int* from, int* to) {
  SEnvironmentVar* const var = Var(id);
  if (var == nullptr) {
    return false;
  }
  if (from != nullptr) {
    *from = var->mValue;
  }
  var->mValue = ConstrainValue(*var, var->mValue + value);
  if (to != nullptr) {
    *to = var->mValue;
  }
  return true;
}
