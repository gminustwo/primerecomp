#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSequenceAnimation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"

class CCreatureActionAnimSequence;

struct SLdrCreatureActionAnimSequence final : SLdrICreatureAction {
  SLdrCommonActionData mCommonActionData;
  TSLdrVector< SLdrCreatureActionSequenceAnimation > mAnimations;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > mFollowUpActions;
  rstl::rc_ptr< STypedefInterfaceProperties > mFollowUpActionSelector;
  uint mActionAnimSet;
  ELdrActionAnimationChannel mActionAnimationChannel;

  SLdrCreatureActionAnimSequence();
  SLdrCreatureActionAnimSequence(SLdrCreatureActionAnimSequence&& other) = default;
  ~SLdrCreatureActionAnimSequence() override;
  SLdrCreatureActionAnimSequence& operator=(SLdrCreatureActionAnimSequence&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureAction > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureAction >& self) const override;
  rstl::auto_ptr< CCreatureActionAnimSequence > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionAnimSequence >& self) const;

  static void Load(SLdrCreatureActionAnimSequence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionAnimSequence& from, SLdrCreatureActionAnimSequence& to);
  static SLdrCreatureActionAnimSequence MakeCopy(const SLdrCreatureActionAnimSequence& from);
};
CHECK_SIZEOF(SLdrCreatureActionAnimSequence, 0x110);
