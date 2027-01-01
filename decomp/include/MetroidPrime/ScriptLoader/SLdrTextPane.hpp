#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/NUITextPaneGOC.hpp"
#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTextPane final : SGOComponentProperties {
  rstl::string x8_;
  CObjectId x20_;
  CColor4f x30_;
  CColor4f x40_;
  CColor4f x50_;
  CColor4f x60_;
  CColor4f x70_;
  CVector3f x80_;
  TSLdrVector< NUITextPaneGOC::ETextPaneSourceType > x90_;
  TSLdrVector< int > xb8_;
  ELdrTextPaneJustHorz mTextPaneJustHorz;
  ELdrTextPaneJustVert mTextPaneJustVert;
  float xe8_;
  float xec_;
  int xf0_;
  float xf4_;
  float xf8_;
  float xfc_;
  ELdrRenderTargetScene mRenderTargetScene;
  uint x104_;
  uint x108_;
  bool x10c_;
  bool x10d_;
  bool x10e_;
  bool x10f_;
  bool x110_;
  bool x111_;
  bool x112_;
  bool x113_;
  bool x114_;
  bool x115_;
  bool x116_;
  bool x117_;
  bool x118_;
  bool x119_;
  bool x11a_;

  SLdrTextPane();
  SLdrTextPane(SLdrTextPane&& other) = default;
  ~SLdrTextPane() override;
  SLdrTextPane& operator=(SLdrTextPane&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTextPane& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTextPane& from, SLdrTextPane& to);
  static SLdrTextPane MakeCopy(const SLdrTextPane& from);
};
CHECK_SIZEOF(SLdrTextPane, 0x120);
