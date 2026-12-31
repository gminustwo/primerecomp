#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

struct SLdrCreatureEvadeBehavior final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > x8_;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > x30_;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > x58_;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > x80_;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > xa8_;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > xd0_;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > xf8_;
  float x120_;
  float mCooldown;
  int mNumEvadesBeforeMajor;
  float mNumEvadesTime;
  bool x130_;
  bool x131_;
  bool x132_;
  bool x133_;
  bool x134_;
  bool x135_;
  bool x136_;
  bool x137_;

  SLdrCreatureEvadeBehavior();
  SLdrCreatureEvadeBehavior(SLdrCreatureEvadeBehavior&& other) = default;
  ~SLdrCreatureEvadeBehavior() override;
  SLdrCreatureEvadeBehavior& operator=(SLdrCreatureEvadeBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureEvadeBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureEvadeBehavior& from, SLdrCreatureEvadeBehavior& to);
  static SLdrCreatureEvadeBehavior MakeCopy(const SLdrCreatureEvadeBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureEvadeBehavior, 0x138);
