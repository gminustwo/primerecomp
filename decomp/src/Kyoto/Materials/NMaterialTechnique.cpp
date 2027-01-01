#include "Kyoto/Materials/MaterialTechnique.hpp"

#include "Kyoto/Basics/CCharExtras.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/reserved_vector.hpp"

static const SMaterialTechniqueDefinition kCoreTechniques[] = {
    {rstl::string_l("None"), rstl::string_l("x"), kMT_None},
    {rstl::string_l("DepthOnly"), rstl::string_l("z"), kMT_DepthOnly},
    {rstl::string_l("DeferredGBuffer"), rstl::string_l("g"), kMT_DeferredGBuffer},
    {rstl::string_l("DeferredInstance"), rstl::string_l("i"), kMT_DeferredInstance},
    {rstl::string_l("ForwardRender"), rstl::string_l("f"), kMT_ForwardRender},
    {rstl::string_l("ParticleTechniqueSprite"), rstl::string_l("s"), kMT_ParticleTechniqueSprite},
    {rstl::string_l("ParticleTechniqueSwoosh"), rstl::string_l("w"), kMT_ParticleTechniqueSwoosh},
    {rstl::string_l("ParticleTechniqueModel"), rstl::string_l("m"), kMT_ParticleTechniqueModel},
};

static rstl::reserved_vector< SMaterialTechniqueDefinition, kMT_Max > sTechniqueOverrides;

// The game's own techniques first, then the registered ones. Null when none matches.
template < typename Matches >
static inline const SMaterialTechniqueDefinition* find_definition(const Matches& matches) {
  for (const SMaterialTechniqueDefinition& definition : kCoreTechniques) {
    if (matches(definition)) {
      return &definition;
    }
  }
  for (const SMaterialTechniqueDefinition& definition : sTechniqueOverrides) {
    if (matches(definition)) {
      return &definition;
    }
  }
  return nullptr;
}

static inline const SMaterialTechniqueDefinition* find_definition(EMaterialTechnique technique) {
  if (uint(technique) >= kMT_Max) {
    return nullptr;
  }
  return find_definition([technique](const SMaterialTechniqueDefinition& definition) {
    return definition.mTechnique == technique;
  });
}

static inline EMaterialTechnique find_technique_from_letter(char letter) {
  const SMaterialTechniqueDefinition* definition =
      find_definition([letter](const SMaterialTechniqueDefinition& definition) {
        return definition.mIdString[0] == letter;
      });
  return definition != nullptr ? definition->mTechnique : kMT_Invalid;
}

EMaterialTechnique cinput_stream_helper(const TType< EMaterialTechnique >&, CInputStream& in) {
  return find_technique_from_letter(in.Get< char >());
}

void coutput_stream_helper(const EMaterialTechnique& technique, COutputStream& out) {
  const SMaterialTechniqueDefinition* definition = find_definition(technique);
  out.WriteUint8(definition != nullptr ? definition->mIdString[0] : '\0');
}

namespace NMaterialTechnique {

rstl::string get_technique_name(EMaterialTechnique technique) {
  if (const SMaterialTechniqueDefinition* definition = find_definition(technique)) {
    return definition->mName;
  }
  return rstl::string(rstl::string::literal_t(), "");
}

EMaterialTechnique find_technique_from_name(const rstl::string& name) {
  const SMaterialTechniqueDefinition* definition =
      find_definition([&name](const SMaterialTechniqueDefinition& definition) {
        return definition.mName == name;
      });
  return definition != nullptr ? definition->mTechnique : kMT_Invalid;
}

rstl::string get_technique_id_string(EMaterialTechnique technique) {
  if (const SMaterialTechniqueDefinition* definition = find_definition(technique)) {
    return definition->mIdString;
  }
  return rstl::string(rstl::string::literal_t(), "");
}

EMaterialTechnique find_technique_from_id_string(const rstl::string& idString) {
  if (idString.size() != 1) {
    return kMT_Invalid;
  }
  return find_technique_from_letter(idString[0]);
}

void register_technique_overrides(
    const rstl::memory_array< const SMaterialTechniqueDefinition >& overrides) {
  for (const SMaterialTechniqueDefinition& added : overrides) {
    if (added.mIdString.size() != 1 ||
        !CCharExtras::Is(added.mIdString[0], CCharExtras::kCF_Letter)) {
      return;
    }
    if (find_definition([&added](const SMaterialTechniqueDefinition& definition) {
          return definition.mName == added.mName || definition.mIdString == added.mIdString ||
                 definition.mTechnique == added.mTechnique;
        }) != nullptr) {
      return;
    }
  }
  for (const SMaterialTechniqueDefinition& added : overrides) {
    sTechniqueOverrides.push_back(added);
  }
}

void clear_technique_overrides() { sTechniqueOverrides.clear(); }

} // namespace NMaterialTechnique
