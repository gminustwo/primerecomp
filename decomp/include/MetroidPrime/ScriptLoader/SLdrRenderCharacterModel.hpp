#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIRenderMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelAnimState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelSort.hpp"

class CRenderCharacterModel;

struct SLdrRenderCharacterModel final : SLdrIRenderMethod {
  CObjectId x8_;
  CGuid x18_;
  rstl::string x28_;
  SLdrRenderAnimatedModelFlags mRenderAnimatedModelFlags;
  SLdrRenderAnimatedModelSort mRenderAnimatedModelSort;
  TSLdrVector< SLdrRenderAnimatedModelAnimState > x58_;
  bool x80_;
  bool x81_;

  SLdrRenderCharacterModel();
  SLdrRenderCharacterModel(SLdrRenderCharacterModel&& other) = default;
  ~SLdrRenderCharacterModel() override;
  SLdrRenderCharacterModel& operator=(SLdrRenderCharacterModel&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IRenderMethod > BuildTypedefInterface(const rstl::rc_ptr< SLdrIRenderMethod >& self) const override;
  rstl::auto_ptr< CRenderCharacterModel > BuildTypedef(const rstl::rc_ptr< SLdrRenderCharacterModel >& self) const;

  static void Load(SLdrRenderCharacterModel& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderCharacterModel& from, SLdrRenderCharacterModel& to);
  static SLdrRenderCharacterModel MakeCopy(const SLdrRenderCharacterModel& from);
};
CHECK_SIZEOF(SLdrRenderCharacterModel, 0x88);
