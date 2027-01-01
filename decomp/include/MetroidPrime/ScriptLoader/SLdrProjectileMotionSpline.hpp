#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"

class CProjectileMotionSpline;

struct SLdrProjectileMotionSpline final : SLdrIProjectileMotion {
  SLdrProjectileMotionCommonData mProjectileMotionCommonData;
  CMayaSpline mXSpline;
  CMayaSpline mYSpline;
  CMayaSpline mZSpline;
  ELdrProjectileSplineSpace mProjectileSplineSpace;

  SLdrProjectileMotionSpline();
  SLdrProjectileMotionSpline(SLdrProjectileMotionSpline&& other) = default;
  ~SLdrProjectileMotionSpline() override;
  SLdrProjectileMotionSpline& operator=(SLdrProjectileMotionSpline&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileMotion >& self) const override;
  rstl::auto_ptr< CProjectileMotionSpline > BuildTypedef(const rstl::rc_ptr< SLdrProjectileMotionSpline >& self) const;

  static void Load(SLdrProjectileMotionSpline& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionSpline& from, SLdrProjectileMotionSpline& to);
  static SLdrProjectileMotionSpline MakeCopy(const SLdrProjectileMotionSpline& from);
};
CHECK_SIZEOF(SLdrProjectileMotionSpline, 0xc0);
