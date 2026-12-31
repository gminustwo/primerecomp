#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDepthBiasOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIRenderMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialDataOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModelFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModelSort.hpp"

class CRenderVertexAnimatedModel;

struct SLdrRenderVertexAnimatedModel final : SLdrIRenderMethod {
  CObjectId x8_;
  rstl::string x18_;
  TSLdrVector< SLdrMaterialDataOverride > x30_;
  SLdrDepthBiasOverride mDepthBiasOverride;
  SLdrRenderVertexAnimatedModelFlags mRenderVertexAnimatedModelFlags;
  SLdrRenderVertexAnimatedModelSort mRenderVertexAnimatedModelSort;
  ELdrVertexAnimationPlayDirection mVertexAnimationPlayDirection;
  ELdrVertexAnimationPlayWrapMode mVertexAnimationPlayWrapMode;
  float x74_;
  uint x78_;
  bool x7c_;

  SLdrRenderVertexAnimatedModel();
  SLdrRenderVertexAnimatedModel(SLdrRenderVertexAnimatedModel&& other) = default;
  ~SLdrRenderVertexAnimatedModel() override;
  SLdrRenderVertexAnimatedModel& operator=(SLdrRenderVertexAnimatedModel&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IRenderMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIRenderMethod >& self) const override;
  rstl::auto_ptr< CRenderVertexAnimatedModel > BuildTypedef(const rstl::rc_ptr< SLdrRenderVertexAnimatedModel >& self) const;

  static void Load(SLdrRenderVertexAnimatedModel& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderVertexAnimatedModel& from, SLdrRenderVertexAnimatedModel& to);
  static SLdrRenderVertexAnimatedModel MakeCopy(const SLdrRenderVertexAnimatedModel& from);
};
CHECK_SIZEOF(SLdrRenderVertexAnimatedModel, 0x80);
