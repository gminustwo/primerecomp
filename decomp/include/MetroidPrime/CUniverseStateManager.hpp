#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEnvironmentVariableManager.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputBitStream;
class CInputStream;
class COutputBitStream;
class COutputStream;
class CUniverseState;

// What the game remembers of an area. The names of the fields are guesses.
class CAreaState {
public:
  explicit CAreaState(const CGuid& id);
  explicit CAreaState(const CAreaInfo& info);
  CAreaState(CInputBitStream& in, uint version);
  ~CAreaState();

  void PutTo(COutputBitStream& out) const;

  inline const CGuid& GetId() const { return mId; }

  inline CEnvironmentVariableManager& EnvironmentVars() { return mEnvironmentVars; }
  inline const CEnvironmentVariableManager& GetEnvironmentVars() const { return mEnvironmentVars; }

private:
  // Only their ids and values: the rest comes with the area.
  void ReadEnvironmentVars(CInputStream& in);
  void WriteEnvironmentVars(COutputStream& out) const;

  CGuid mId;
  int x10_; // CAreaInfo's x28_; -1 when that isn't known
  CEnvironmentVariableManager mEnvironmentVars;
};
CHECK_SIZEOF(CAreaState, 0x28);

// What the game knows of all areas and what it remembers of them. The names of the fields are guesses.
class CUniverseStateManager {
public:
  explicit CUniverseStateManager(const rstl::ncrc_ptr< CUniverseInfo >& info);
  ~CUniverseStateManager();

  void LoadStateFromStream(CInputBitStream& in, uint version);
  void PutStateToStream(COutputBitStream& out) const;
  void SetUniverseInfo(const rstl::ncrc_ptr< CUniverseInfo >& info);
  const CAreaInfo* GetAreaInfo(const CObjectId& area) const;
  const CAreaState* GetAreaState(const CObjectId& area) const; // null when there is none
  CAreaState* AreaState(const CObjectId& area);
  CAreaState* ParentAreaStateByGuid(const CGuid& area);
  // The invalid id when it has none.
  const CGuid& GetParentRoomByGuid(const CGuid& area) const;
  const CGuid& GetParentZone(const CObjectId& area) const;
  const CGuid& GetParentHubOrLevel(const CObjectId& area) const;
  // The value it has then.
  int GetOrCreateEnvironmentVar(const CObjectId& area, const CGuid& id, int value, const rstl::string& name,
                                int flags, int byDefault, int minimum, int maximum);
  bool SetEnvironmentVar(const CObjectId& area, const CGuid& id, int value, const rstl::string& name, int flags,
                         int byDefault, int minimum, int maximum);
  void SetEnvironmentVarName(const CObjectId& area, const CGuid& id, const rstl::string& name);
  CUniverseState& UniverseState();
  const CUniverseState& GetUniverseState() const;
  void ResetUniverseState();
  void ConstructAreaStateIfRequired(const CObjectId& area);

  inline const rstl::ncrc_ptr< CUniverseInfo >& GetUniverseInfo() const { return mUniverseInfo; }

private:
  rstl::ncrc_ptr< CUniverseInfo > mUniverseInfo;
  rstl::single_ptr< CUniverseState > mUniverseState;
};
CHECK_SIZEOF(CUniverseStateManager, 0x18);
