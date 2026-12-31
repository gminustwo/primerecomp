#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrImpulseDriverCondition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrImpulseDriverImpulseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrImpulseDriverSoundData.hpp"

struct SLdrImpulseDriver final : SGOComponentProperties {
  SLdrImpulseDriverImpulseData x8_;
  SLdrImpulseDriverImpulseData x20_;
  SLdrImpulseDriverSoundData x38_;
  SLdrImpulseDriverSoundData x40_;
  SLdrImpulseDriverSoundData x48_;
  TSLdrVector< SLdrImpulseDriverCondition > x50_;
  float x78_;
  float x7c_;
  float x80_;
  float x84_;
  float x88_;
  float x8c_;
  float x90_;
  bool x94_;
  bool x95_;
  bool x96_;
  bool x97_;

  SLdrImpulseDriver();
  SLdrImpulseDriver(SLdrImpulseDriver&& other) = default;
  ~SLdrImpulseDriver() override;
  SLdrImpulseDriver& operator=(SLdrImpulseDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrImpulseDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrImpulseDriver& from, SLdrImpulseDriver& to);
  static SLdrImpulseDriver MakeCopy(const SLdrImpulseDriver& from);
};
CHECK_SIZEOF(SLdrImpulseDriver, 0x98);
