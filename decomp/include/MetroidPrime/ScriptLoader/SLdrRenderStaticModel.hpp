#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDepthBiasOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIRenderMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialDataOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModelFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModelSort.hpp"

class CRenderStaticModel;

struct SLdrRenderStaticModel final : SLdrIRenderMethod {
  CObjectId x8_;
  TSLdrVector< SLdrMaterialDataOverride > x18_;
  SLdrDepthBiasOverride mDepthBiasOverride;
  SLdrRenderStaticModelFlags mRenderStaticModelFlags;
  SLdrRenderStaticModelSort mRenderStaticModelSort;

  SLdrRenderStaticModel();
  SLdrRenderStaticModel(SLdrRenderStaticModel&& other) = default;
  ~SLdrRenderStaticModel() override;
  SLdrRenderStaticModel& operator=(SLdrRenderStaticModel&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IRenderMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIRenderMethod >& self) const override;
  rstl::auto_ptr< CRenderStaticModel > BuildTypedef(const rstl::rc_ptr< SLdrRenderStaticModel >& self) const;

  static void Load(SLdrRenderStaticModel& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderStaticModel& from, SLdrRenderStaticModel& to);
  static SLdrRenderStaticModel MakeCopy(const SLdrRenderStaticModel& from);
};
CHECK_SIZEOF(SLdrRenderStaticModel, 0x60);
