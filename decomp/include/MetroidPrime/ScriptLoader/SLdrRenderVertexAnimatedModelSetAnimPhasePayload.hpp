#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderVertexAnimatedModelSetAnimPhasePayload final : STypedefInterfaceProperties {
  rstl::string x8_;
  ELdrVertexAnimationPlayDirection mVertexAnimationPlayDirection;
  ELdrVertexAnimationPlayWrapMode mVertexAnimationPlayWrapMode;
  uint x28_;
  bool x2c_;

  SLdrRenderVertexAnimatedModelSetAnimPhasePayload();
  SLdrRenderVertexAnimatedModelSetAnimPhasePayload(SLdrRenderVertexAnimatedModelSetAnimPhasePayload&& other) = default;
  ~SLdrRenderVertexAnimatedModelSetAnimPhasePayload() override;
  SLdrRenderVertexAnimatedModelSetAnimPhasePayload& operator=(SLdrRenderVertexAnimatedModelSetAnimPhasePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRenderVertexAnimatedModelSetAnimPhasePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderVertexAnimatedModelSetAnimPhasePayload& from, SLdrRenderVertexAnimatedModelSetAnimPhasePayload& to);
  static SLdrRenderVertexAnimatedModelSetAnimPhasePayload MakeCopy(const SLdrRenderVertexAnimatedModelSetAnimPhasePayload& from);
};
CHECK_SIZEOF(SLdrRenderVertexAnimatedModelSetAnimPhasePayload, 0x30);
