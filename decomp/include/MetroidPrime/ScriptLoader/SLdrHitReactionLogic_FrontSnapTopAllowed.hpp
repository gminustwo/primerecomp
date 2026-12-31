#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIHitReactionLogic.hpp"

class CHitReactionLogic_FrontSnapTopAllowed;

struct SLdrHitReactionLogic_FrontSnapTopAllowed final : SLdrIHitReactionLogic {
  bool mSnap;
  bool mSnapTop;

  SLdrHitReactionLogic_FrontSnapTopAllowed();
  SLdrHitReactionLogic_FrontSnapTopAllowed(SLdrHitReactionLogic_FrontSnapTopAllowed&& other) = default;
  ~SLdrHitReactionLogic_FrontSnapTopAllowed() override;
  SLdrHitReactionLogic_FrontSnapTopAllowed& operator=(SLdrHitReactionLogic_FrontSnapTopAllowed&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IHitReactionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIHitReactionLogic >& self) const override;
  rstl::auto_ptr< CHitReactionLogic_FrontSnapTopAllowed > BuildTypedef(const rstl::rc_ptr< SLdrHitReactionLogic_FrontSnapTopAllowed >& self) const;

  static void Load(SLdrHitReactionLogic_FrontSnapTopAllowed& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHitReactionLogic_FrontSnapTopAllowed& from, SLdrHitReactionLogic_FrontSnapTopAllowed& to);
  static SLdrHitReactionLogic_FrontSnapTopAllowed MakeCopy(const SLdrHitReactionLogic_FrontSnapTopAllowed& from);
};
CHECK_SIZEOF(SLdrHitReactionLogic_FrontSnapTopAllowed, 0x10);
