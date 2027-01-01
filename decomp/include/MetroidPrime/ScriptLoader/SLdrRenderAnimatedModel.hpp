#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDepthBiasOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIRenderMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialDataOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelAnimState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelSort.hpp"

class CRenderAnimatedModel;

struct SLdrRenderAnimatedModel final : SLdrIRenderMethod {
  CObjectId x8_;
  rstl::string x18_;
  TSLdrVector< SLdrMaterialDataOverride > x30_;
  SLdrDepthBiasOverride mDepthBiasOverride;
  SLdrRenderAnimatedModelFlags mRenderAnimatedModelFlags;
  SLdrRenderAnimatedModelSort mRenderAnimatedModelSort;
  TSLdrVector< SLdrRenderAnimatedModelAnimState > x70_;
  TSLdrVector< rstl::string > x98_;
  uint xc0_;
  float xc4_;
  uint xc8_;
  bool xcc_;
  bool xcd_;
  bool xce_;
  bool xcf_;
  bool xd0_;
  bool xd1_;
  bool xd2_;
  bool xd3_;
  bool xd4_;

  SLdrRenderAnimatedModel();
  SLdrRenderAnimatedModel(SLdrRenderAnimatedModel&& other) = default;
  ~SLdrRenderAnimatedModel() override;
  SLdrRenderAnimatedModel& operator=(SLdrRenderAnimatedModel&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IRenderMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIRenderMethod >& self) const override;
  rstl::auto_ptr< CRenderAnimatedModel > BuildTypedef(const rstl::rc_ptr< SLdrRenderAnimatedModel >& self) const;

  static void Load(SLdrRenderAnimatedModel& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderAnimatedModel& from, SLdrRenderAnimatedModel& to);
  static SLdrRenderAnimatedModel MakeCopy(const SLdrRenderAnimatedModel& from);
};
CHECK_SIZEOF(SLdrRenderAnimatedModel, 0xd8);
