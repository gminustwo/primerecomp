#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"

class CProjectileMotionSequence;

struct SLdrProjectileMotionSequence final : SLdrIProjectileMotion {
  TSLdrVector< rstl::rc_ptr< SLdrIProjectileMotion > > mMotions;
  bool mAdvanceOnBounce;

  SLdrProjectileMotionSequence();
  SLdrProjectileMotionSequence(SLdrProjectileMotionSequence&& other) = default;
  ~SLdrProjectileMotionSequence() override;
  SLdrProjectileMotionSequence& operator=(SLdrProjectileMotionSequence&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileMotion >& self) const override;
  rstl::auto_ptr< CProjectileMotionSequence > BuildTypedef(const rstl::rc_ptr< SLdrProjectileMotionSequence >& self) const;

  static void Load(SLdrProjectileMotionSequence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionSequence& from, SLdrProjectileMotionSequence& to);
  static SLdrProjectileMotionSequence MakeCopy(const SLdrProjectileMotionSequence& from);
};
CHECK_SIZEOF(SLdrProjectileMotionSequence, 0x38);
