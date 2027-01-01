#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

class CCreatureConditionUnobstructedPath;

struct SLdrCreatureConditionUnobstructedPath final : SLdrICreatureCondition {
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  CVector3f mDirection;
  SLdrFactionFlags mFactionFlags;
  float mMaxDistanceFromMesh;
  float mTolerance;
  float x90_;
  float mDistance;
  ELdrCreatureCondition_Direction mCreatureCondition_Direction;
  float mRadius;
  bool mCheckMesh;
  bool mUpToTarget;
  bool mCheckCreatures;

  SLdrCreatureConditionUnobstructedPath();
  SLdrCreatureConditionUnobstructedPath(SLdrCreatureConditionUnobstructedPath&& other) = default;
  ~SLdrCreatureConditionUnobstructedPath() override;
  SLdrCreatureConditionUnobstructedPath& operator=(SLdrCreatureConditionUnobstructedPath&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionUnobstructedPath > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionUnobstructedPath >& self) const;

  static void Load(SLdrCreatureConditionUnobstructedPath& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionUnobstructedPath& from, SLdrCreatureConditionUnobstructedPath& to);
  static SLdrCreatureConditionUnobstructedPath MakeCopy(const SLdrCreatureConditionUnobstructedPath& from);
};
CHECK_SIZEOF(SLdrCreatureConditionUnobstructedPath, 0xa8);
