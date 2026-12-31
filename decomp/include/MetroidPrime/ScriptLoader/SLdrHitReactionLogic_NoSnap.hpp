#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIHitReactionLogic.hpp"

class CHitReactionLogic_NoSnap;

struct SLdrHitReactionLogic_NoSnap final : SLdrIHitReactionLogic {
  SLdrHitReactionLogic_NoSnap();
  SLdrHitReactionLogic_NoSnap(SLdrHitReactionLogic_NoSnap&& other) = default;
  ~SLdrHitReactionLogic_NoSnap() override;
  SLdrHitReactionLogic_NoSnap& operator=(SLdrHitReactionLogic_NoSnap&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IHitReactionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIHitReactionLogic >& self) const override;
  rstl::auto_ptr< CHitReactionLogic_NoSnap > BuildTypedef(const rstl::rc_ptr< SLdrHitReactionLogic_NoSnap >& self) const;

  static void Load(SLdrHitReactionLogic_NoSnap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHitReactionLogic_NoSnap& from, SLdrHitReactionLogic_NoSnap& to);
  static SLdrHitReactionLogic_NoSnap MakeCopy(const SLdrHitReactionLogic_NoSnap& from);
};
CHECK_SIZEOF(SLdrHitReactionLogic_NoSnap, 0x8);
