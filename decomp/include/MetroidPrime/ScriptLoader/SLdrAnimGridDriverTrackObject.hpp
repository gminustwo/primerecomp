#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimGridAxisTrackingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAnimationGridDriver.hpp"

class CAnimGridDriverTrackObject;

struct SLdrAnimGridDriverTrackObject final : SLdrIAnimationGridDriver {
  SLdrAnimGridAxisTrackingData x8_;
  SLdrAnimGridAxisTrackingData x1c_;
  rstl::string x30_;
  uint x48_;
  float x4c_;
  float x50_;
  int x54_;
  int x58_;
  int x5c_;
  bool x60_;
  bool x61_;
  bool x62_;

  SLdrAnimGridDriverTrackObject();
  SLdrAnimGridDriverTrackObject(SLdrAnimGridDriverTrackObject&& other) = default;
  ~SLdrAnimGridDriverTrackObject() override;
  SLdrAnimGridDriverTrackObject& operator=(SLdrAnimGridDriverTrackObject&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IAnimationGridDriver > BuildTypedefInterface(const rstl::rc_ptr< SLdrIAnimationGridDriver >& self) const override;
  rstl::auto_ptr< CAnimGridDriverTrackObject > BuildTypedef(const rstl::rc_ptr< SLdrAnimGridDriverTrackObject >& self) const;

  static void Load(SLdrAnimGridDriverTrackObject& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimGridDriverTrackObject& from, SLdrAnimGridDriverTrackObject& to);
  static SLdrAnimGridDriverTrackObject MakeCopy(const SLdrAnimGridDriverTrackObject& from);
};
CHECK_SIZEOF(SLdrAnimGridDriverTrackObject, 0x68);
