#pragma once

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "MetroidPrime/CSceneGameDataMP1.hpp"
#include "MetroidPrime/NCustomRenderMPT.hpp"
#include "MetroidPrime/NRenderThermalVisor.hpp"
#include "rstl/optional_object.hpp"

// What both kinds of particle nodes do for Prime 1's commands. The game has it inlined; the names are guesses.

// One of those registered while the game runs: only commands for the thermal visor are drawn with it.
static const EMaterialTechnique kMT_ThermalMP1 = EMaterialTechnique(8);

static inline void set_draw_params_from_flags(CParticleDrawParams& params, const CModelFlagsMPT& flags) {
  if (flags.GetOtherFlags().Has(EModelFlagMPT(16))) {
    params.mBlendMode = kBM_Mode13;
  }
}

// Colors by heat, where the scene has the thermal visor's data.
static inline void append_thermal_material(CMaterialInstance& instance, NRenderThermalVisor::SVFXOverrideMtrlData& data,
                                           const CScene& scene, const CSceneRenderContext& renderContext, float heat) {
  if (const CSceneGameDataMP1* gameData =
          static_cast< const CSceneGameDataMP1* >(scene.GetSceneGameDataInterfacePtr())) {
    if (const NRenderThermalVisor::IData* thermal = gameData->mThermalData) {
      NRenderThermalVisor::append_vfx_mtrl(instance, data, heat,
                                           renderContext.mTonemapParams.GetInverseExposure(kEU_Auto), *thermal);
    }
  }
}
