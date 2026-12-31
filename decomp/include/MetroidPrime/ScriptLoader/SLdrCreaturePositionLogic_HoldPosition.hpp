#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonPositioningData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreaturePositionLogic.hpp"

class CCreaturePositionLogic_HoldPosition;

struct SLdrCreaturePositionLogic_HoldPosition final : SLdrICreaturePositionLogic {
  SLdrCommonPositioningData mCommonPositioningData;

  SLdrCreaturePositionLogic_HoldPosition();
  SLdrCreaturePositionLogic_HoldPosition(SLdrCreaturePositionLogic_HoldPosition&& other) = default;
  ~SLdrCreaturePositionLogic_HoldPosition() override;
  SLdrCreaturePositionLogic_HoldPosition& operator=(SLdrCreaturePositionLogic_HoldPosition&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreaturePositionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreaturePositionLogic >& self) const override;
  rstl::auto_ptr< CCreaturePositionLogic_HoldPosition > BuildTypedef(const rstl::rc_ptr< SLdrCreaturePositionLogic_HoldPosition >& self) const;

  static void Load(SLdrCreaturePositionLogic_HoldPosition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositionLogic_HoldPosition& from, SLdrCreaturePositionLogic_HoldPosition& to);
  static SLdrCreaturePositionLogic_HoldPosition MakeCopy(const SLdrCreaturePositionLogic_HoldPosition& from);
};
CHECK_SIZEOF(SLdrCreaturePositionLogic_HoldPosition, 0x10);
