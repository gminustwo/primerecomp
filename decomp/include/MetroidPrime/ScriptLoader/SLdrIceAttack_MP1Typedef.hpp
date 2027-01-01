#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"

struct SLdrIceAttack_MP1Typedef final {
  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;
  CObjectId x30_;
  CObjectId x40_;
  CObjectId x50_;
  CObjectId x60_;
  SLdrContactDamage_MP1Typedef mContactDamage;
  CObjectId x98_;
  float xa8_;
  float xac_;
  bool xb0_;

  SLdrIceAttack_MP1Typedef();
  SLdrIceAttack_MP1Typedef(SLdrIceAttack_MP1Typedef&& other) = default;
  ~SLdrIceAttack_MP1Typedef();
  SLdrIceAttack_MP1Typedef& operator=(SLdrIceAttack_MP1Typedef&& other) = default;

  static void Load(SLdrIceAttack_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIceAttack_MP1Typedef& from, SLdrIceAttack_MP1Typedef& to);
  static SLdrIceAttack_MP1Typedef MakeCopy(const SLdrIceAttack_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrIceAttack_MP1Typedef, 0xb4);
