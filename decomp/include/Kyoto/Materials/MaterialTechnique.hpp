#pragma once

#include "rstl/memory_array.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// What a material's shaders are for. The names are the ones in the game's table below; the game can
// have eight more that are only registered while it runs.
enum EMaterialTechnique : int {
  kMT_Invalid = -1,
  kMT_None,
  kMT_DepthOnly,
  kMT_DeferredGBuffer,
  kMT_DeferredInstance,
  kMT_ForwardRender,
  kMT_ParticleTechniqueSprite,
  kMT_ParticleTechniqueSwoosh,
  kMT_ParticleTechniqueModel,
  kMT_Max = 16
};

// The same order as a scene's lists of what to draw. The names are guesses.
enum EMaterialPass : int {
  kMP_Invalid = -1,
  kMP_ZPass,
  kMP_Unsorted,
  kMP_Sorted,
  kMP_DelayedSorted,
  kMP_DepthFxSorted
};

struct SMaterialTechniqueDefinition {
  rstl::string mName;
  rstl::string mIdString; // one letter
  EMaterialTechnique mTechnique;
};
CHECK_SIZEOF(SMaterialTechniqueDefinition, 0x38);

// Files name it by its letter's four characters.
EMaterialTechnique cinput_stream_helper(const TType< EMaterialTechnique >&, CInputStream& in);
void coutput_stream_helper(const EMaterialTechnique& technique, COutputStream& out);

namespace NMaterialTechnique {
// Empty when there is none.
rstl::string get_technique_name(EMaterialTechnique technique);
rstl::string get_technique_id_string(EMaterialTechnique technique);
// Invalid when there is none.
EMaterialTechnique find_technique_from_name(const rstl::string& name);
EMaterialTechnique find_technique_from_id_string(const rstl::string& idString);
void register_technique_overrides(
    const rstl::memory_array< const SMaterialTechniqueDefinition >& overrides);
void clear_technique_overrides();
} // namespace NMaterialTechnique
