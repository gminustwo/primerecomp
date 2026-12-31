#pragma once

#include "Kyoto/CGuid.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Numbers that the level's scripts keep, saved with the game. The names of the fields are guesses.
class CEnvironmentVariableManager {
public:
  struct SEnvironmentVar {
    enum EFlags { kF_HasMinimum = 1, kF_HasMaximum = 2 };

    SEnvironmentVar();

    CGuid mId;
    rstl::string mName;
    uint mFlags;
    int mValue;
    int mDefault;
    int mMinimum;
    int mMaximum;
  };

  CEnvironmentVariableManager();
  ~CEnvironmentVariableManager();

  void SetVariables(rstl::vector< SEnvironmentVar >& vars);
  void AddMissingVariables(const rstl::vector< SEnvironmentVar >& vars);
  bool AddNewValue(const CGuid& id, int value, const rstl::string& name, int flags, int byDefault, int minimum,
                   int maximum); // false when there is one already
  SEnvironmentVar* Var(const CGuid& id); // null when there is none
  const SEnvironmentVar* GetVar(const CGuid& id) const;
  void ResetValuesToDefault();
  void RemoveValues();
  rstl::optional_object< int > GetValue(const CGuid& id) const;
  // Whether there is such a variable; from and to get its values before and after.
  bool SetValue(const CGuid& id, int value, int* from, int* to);
  bool AddToValue(const CGuid& id, int value, int* from, int* to);

  inline const rstl::vector< SEnvironmentVar >& GetVariables() const { return mVars; }

private:
  int ConstrainValue(const SEnvironmentVar& var, int value) const;

  rstl::vector< SEnvironmentVar > mVars;
};
CHECK_SIZEOF(CEnvironmentVariableManager::SEnvironmentVar, 0x40);
CHECK_SIZEOF(CEnvironmentVariableManager, 0x10);
