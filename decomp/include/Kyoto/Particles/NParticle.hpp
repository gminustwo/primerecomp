#pragma once

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "types.h"

class CResourceLoaderManager;

namespace NParticle {
void register_loaders(CResourceLoaderManager* manager);
void set_hardware_mode(NHardwareContext::EMode mode);

bool is_alpha_blended(EBlendMode mode);
// The kinds that the files of swooshes and electric arcs know.
EBlendMode swoosh_blend_to_particle_blend(int mode);
EBlendMode electric2_blend_to_particle_blend(int mode);

void set_decal_box_height(float height);
float get_decal_box_height();
void set_decal_trace_distance(float distance);
float get_decal_trace_distance();
} // namespace NParticle
