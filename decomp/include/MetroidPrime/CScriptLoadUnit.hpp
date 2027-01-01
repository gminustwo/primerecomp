#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct CScriptLoadUnitResourceData;

// Resources of an area that are loaded together. The names of the fields and of most values are guesses.
class CScriptLoadUnit {
public:
  enum ELoadUnitFlag { kLUF_Unknown0, kLUF_ForGameMode, kLUF_Max };
  enum ELoadState { kLS_Unloaded, kLS_Loading, kLS_Loaded };
  typedef rstl::enum_bit_field< ELoadUnitFlag, ushort, kLUF_Max > TFlags;

  static const rstl::string skLoadUnitEnvVarName; // of the variables that turn load units on

  CScriptLoadUnit(const CScriptLoadUnitResourceData& data, TFlags flags, rstl::vector< CToken >& tokens, bool preload);
  ~CScriptLoadUnit();

  bool ProcessLoads(int most, int& budget);
  bool ProcessUnloads();
  ELoadState GetLoadState() const;
  const rstl::vector< CToken >& GetTokens() const;
  void GetPreloadTokens(rstl::vector< CToken* >& out);
  bool ClearTokens(float seconds);
  void BeginLoading();

  // The game inlines these; the names are guesses.
  inline const CScriptLoadUnitResourceData& GetData() const { return *mData; }
  inline bool IsForGameMode() const { return mFlags.Has(kLUF_ForGameMode); }
  inline bool IsForPreload() const { return mFlags.Has(kLUF_Unknown0) && mFlags.Has(kLUF_ForGameMode); }

private:
  const CScriptLoadUnitResourceData* mData;
  ELoadState mState;
  TFlags mFlags;
  rstl::vector< CToken > mTokens;
  int mFirstToWaitFor; // those before it have loaded
  bool mPreload;
};
CHECK_SIZEOF(CScriptLoadUnit, 0x28);
