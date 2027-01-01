#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionOnPost;

struct SLdrCreatureConditionOnPost final : SLdrICreatureCondition {
  TSLdrVector< CDataEnumValue > mPostTypes;
  ELdrCreatureCondition_Participant mCreatureCondition_Participant;
  float mMaxDistance;

  SLdrCreatureConditionOnPost();
  SLdrCreatureConditionOnPost(SLdrCreatureConditionOnPost&& other) = default;
  ~SLdrCreatureConditionOnPost() override;
  SLdrCreatureConditionOnPost& operator=(SLdrCreatureConditionOnPost&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionOnPost > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionOnPost >& self) const;

  static void Load(SLdrCreatureConditionOnPost& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionOnPost& from, SLdrCreatureConditionOnPost& to);
  static SLdrCreatureConditionOnPost MakeCopy(const SLdrCreatureConditionOnPost& from);
};
CHECK_SIZEOF(SLdrCreatureConditionOnPost, 0x38);
