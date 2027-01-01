#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

class CScriptConditionFacingOther;

struct SLdrScriptConditionFacingOther final : SLdrIScriptCondition {
  SLdrMinMaxDouble mMinMaxDouble;
  ELdrFacingOtherDirection mFacingOtherDirection;
  float mAngle;
  float mMinPitch;
  float mMaxPitch;
  float mPredictionTime;
  bool mUseSingleAngle;
  bool mCheckPitch;
  bool mPredictPosition;

  SLdrScriptConditionFacingOther();
  SLdrScriptConditionFacingOther(SLdrScriptConditionFacingOther&& other) = default;
  ~SLdrScriptConditionFacingOther() override;
  SLdrScriptConditionFacingOther& operator=(SLdrScriptConditionFacingOther&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptCondition >& self) const override;
  rstl::auto_ptr< CScriptConditionFacingOther > BuildTypedef(const rstl::rc_ptr< SLdrScriptConditionFacingOther >& self) const;

  static void Load(SLdrScriptConditionFacingOther& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptConditionFacingOther& from, SLdrScriptConditionFacingOther& to);
  static SLdrScriptConditionFacingOther MakeCopy(const SLdrScriptConditionFacingOther& from);
};
CHECK_SIZEOF(SLdrScriptConditionFacingOther, 0x28);
