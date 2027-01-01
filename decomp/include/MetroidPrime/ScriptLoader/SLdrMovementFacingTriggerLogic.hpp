#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIGameTriggerLogic.hpp"

class CMovementFacingTriggerLogic;

struct SLdrMovementFacingTriggerLogic final : SLdrIGameTriggerLogic {
  float mAngle;
  float mMinSpeed;
  float mMinDistance;

  SLdrMovementFacingTriggerLogic();
  SLdrMovementFacingTriggerLogic(SLdrMovementFacingTriggerLogic&& other) = default;
  ~SLdrMovementFacingTriggerLogic() override;
  SLdrMovementFacingTriggerLogic& operator=(SLdrMovementFacingTriggerLogic&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IGameTriggerLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrIGameTriggerLogic >& self) const override;
  rstl::auto_ptr< CMovementFacingTriggerLogic > BuildTypedef(const rstl::rc_ptr< SLdrMovementFacingTriggerLogic >& self) const;

  static void Load(SLdrMovementFacingTriggerLogic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMovementFacingTriggerLogic& from, SLdrMovementFacingTriggerLogic& to);
  static SLdrMovementFacingTriggerLogic MakeCopy(const SLdrMovementFacingTriggerLogic& from);
};
CHECK_SIZEOF(SLdrMovementFacingTriggerLogic, 0x18);
