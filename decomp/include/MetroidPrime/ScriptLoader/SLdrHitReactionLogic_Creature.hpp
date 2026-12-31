#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIHitReactionLogic.hpp"

class CHitReactionLogic_Creature;

struct SLdrHitReactionLogic_Creature final : SLdrIHitReactionLogic {
  float mProceduralKnockbackDuration;
  bool mSnap;
  bool mUseProceduralKnockback;

  SLdrHitReactionLogic_Creature();
  SLdrHitReactionLogic_Creature(SLdrHitReactionLogic_Creature&& other) = default;
  ~SLdrHitReactionLogic_Creature() override;
  SLdrHitReactionLogic_Creature& operator=(SLdrHitReactionLogic_Creature&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IHitReactionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIHitReactionLogic >& self) const override;
  rstl::auto_ptr< CHitReactionLogic_Creature > BuildTypedef(const rstl::rc_ptr< SLdrHitReactionLogic_Creature >& self) const;

  static void Load(SLdrHitReactionLogic_Creature& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHitReactionLogic_Creature& from, SLdrHitReactionLogic_Creature& to);
  static SLdrHitReactionLogic_Creature MakeCopy(const SLdrHitReactionLogic_Creature& from);
};
CHECK_SIZEOF(SLdrHitReactionLogic_Creature, 0x10);
