#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Materials/IFeatureDefinition.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NMaterialUtil {

// A feature under the letters a material's file has for it.
struct SFeatureDefinitionEntry {
  SFeatureDefinitionEntry();
  SFeatureDefinitionEntry(const CFourCC& type, rstl::rc_ptr< IFeatureDefinition >&& definition);

  CFourCC mType;
  rstl::rc_ptr< IFeatureDefinition > mDefinition;
};
CHECK_SIZEOF(SFeatureDefinitionEntry, 0x18);

typedef void (*TEnumerateFeatureDefinitionEntriesFunc)(
    rstl::vector< SFeatureDefinitionEntry >& entries);

// What fills the cache: the renderer's own features, unless a program sets something else first.
NMaterialUtil::TEnumerateFeatureDefinitionEntriesFunc
get_enumerate_feature_definition_entries_callback();
void set_enumerate_feature_definition_entries_callback(TEnumerateFeatureDefinitionEntriesFunc func);

// All features there are, sorted by their letters.
class CFeatureDefinitionCache {
public:
  struct SFeatureDefinitionEntryEqual4CC {
    bool operator()(const SFeatureDefinitionEntry& a, const SFeatureDefinitionEntry& b) const;
  };
  struct SFeatureDefinitionEntrySort {
    bool operator()(const CFourCC& a, const SFeatureDefinitionEntry& b) const;
    bool operator()(const SFeatureDefinitionEntry& a, const CFourCC& b) const;
    bool operator()(const SFeatureDefinitionEntry& a, const SFeatureDefinitionEntry& b) const;
  };

  CFeatureDefinitionCache();
  ~CFeatureDefinitionCache();

  static void DefaultAddRendererFeatureDefinitions(rstl::vector< SFeatureDefinitionEntry >& entries);

  // Points to nothing when there is no such feature.
  const rstl::rc_ptr< IFeatureDefinition >& GetFeatureDefinitionPtr(const CFourCC& type) const;

  static const CFeatureDefinitionCache* Instance();
  static const CFeatureDefinitionCache& GetInstance();

private:
  rstl::vector< SFeatureDefinitionEntry > mEntries;

  static CFeatureDefinitionCache* spInstance;
  static const rstl::rc_ptr< IFeatureDefinition > sNullFeatureDefinitionPtr;
};
CHECK_SIZEOF(CFeatureDefinitionCache, 0x10);

} // namespace NMaterialUtil
