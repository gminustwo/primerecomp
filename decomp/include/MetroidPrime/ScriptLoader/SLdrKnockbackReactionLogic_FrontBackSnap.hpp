#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIKnockbackReactionLogic.hpp"

class CKnockbackReactionLogic_FrontBackSnap;

struct SLdrKnockbackReactionLogic_FrontBackSnap final : SLdrIKnockbackReactionLogic {
  SLdrKnockbackReactionLogic_FrontBackSnap();
  SLdrKnockbackReactionLogic_FrontBackSnap(SLdrKnockbackReactionLogic_FrontBackSnap&& other) = default;
  ~SLdrKnockbackReactionLogic_FrontBackSnap() override;
  SLdrKnockbackReactionLogic_FrontBackSnap& operator=(SLdrKnockbackReactionLogic_FrontBackSnap&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IKnockbackReactionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIKnockbackReactionLogic >& self) const override;
  rstl::auto_ptr< CKnockbackReactionLogic_FrontBackSnap > BuildTypedef(const rstl::rc_ptr< SLdrKnockbackReactionLogic_FrontBackSnap >& self) const;

  static void Load(SLdrKnockbackReactionLogic_FrontBackSnap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrKnockbackReactionLogic_FrontBackSnap& from, SLdrKnockbackReactionLogic_FrontBackSnap& to);
  static SLdrKnockbackReactionLogic_FrontBackSnap MakeCopy(const SLdrKnockbackReactionLogic_FrontBackSnap& from);
};
CHECK_SIZEOF(SLdrKnockbackReactionLogic_FrontBackSnap, 0x8);
