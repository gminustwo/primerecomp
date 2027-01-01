#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioBusController final : SGOComponentProperties {
  CObjectId x8_;
  TSLdrVector< uchar > x18_;
  rstl::string x40_;
  rstl::string x58_;
  ELdrAudioBusSettingsApplyMode mAudioBusSettingsApplyMode;
  float x74_;
  float x78_;
  int x7c_;
  float x80_;
  int x84_;
  uint x88_;
  int x8c_;
  bool x90_;
  bool x91_;
  bool x92_;
  bool x93_;
  bool x94_;
  bool x95_;

  SLdrAudioBusController();
  SLdrAudioBusController(SLdrAudioBusController&& other) = default;
  ~SLdrAudioBusController() override;
  SLdrAudioBusController& operator=(SLdrAudioBusController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioBusController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioBusController& from, SLdrAudioBusController& to);
  static SLdrAudioBusController MakeCopy(const SLdrAudioBusController& from);
};
CHECK_SIZEOF(SLdrAudioBusController, 0x98);
