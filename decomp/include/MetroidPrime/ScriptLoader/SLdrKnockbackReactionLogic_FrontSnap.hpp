#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIKnockbackReactionLogic.hpp"

class CKnockbackReactionLogic_FrontSnap;

struct SLdrKnockbackReactionLogic_FrontSnap final : SLdrIKnockbackReactionLogic {
  SLdrKnockbackReactionLogic_FrontSnap();
  SLdrKnockbackReactionLogic_FrontSnap(SLdrKnockbackReactionLogic_FrontSnap&& other) = default;
  ~SLdrKnockbackReactionLogic_FrontSnap() override;
  SLdrKnockbackReactionLogic_FrontSnap& operator=(SLdrKnockbackReactionLogic_FrontSnap&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IKnockbackReactionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIKnockbackReactionLogic >& self) const override;
  rstl::auto_ptr< CKnockbackReactionLogic_FrontSnap > BuildTypedef(const rstl::rc_ptr< SLdrKnockbackReactionLogic_FrontSnap >& self) const;

  static void Load(SLdrKnockbackReactionLogic_FrontSnap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrKnockbackReactionLogic_FrontSnap& from, SLdrKnockbackReactionLogic_FrontSnap& to);
  static SLdrKnockbackReactionLogic_FrontSnap MakeCopy(const SLdrKnockbackReactionLogic_FrontSnap& from);
};
CHECK_SIZEOF(SLdrKnockbackReactionLogic_FrontSnap, 0x8);
