#pragma once

#include "types.h"

// The kinds of files there are.
namespace NAssetTypesList {

enum EAssetTypes : uint; // the four letters that a type's files have in their header
enum EResourceType : int; // -1 for those without a number

// The struct's and the fields' names are guesses.
struct SAssetTypeInfo {
  const char* mName;
  uint mType;
  EResourceType mResourceType;
  uint mVersion;
  uint mWriterVersion;
  uint x18_; // 0 for models, textures, sounds, particles... 1 for the others
};
CHECK_SIZEOF(SAssetTypeInfo, 0x20);

// By the four letters; a model's for unknown ones.
const SAssetTypeInfo* query_asset_type_info_by_type(uint type);
uint query_num_asset_type_info_count();
const SAssetTypeInfo* query_asset_type_info_by_index(uint index);
const SAssetTypeInfo* query_asset_type_info_by_resource_type(EResourceType type); // null for unknown ones
bool query_asset_type_has_package_dependencies(EAssetTypes type);
bool query_asset_type_supports_token_reload(EAssetTypes type);
bool query_asset_type_supports_token_obsolescence(EAssetTypes type);
bool query_asset_type_supports_parent_token_obsolescence(EAssetTypes type);
uint query_shader_critical_version();

} // namespace NAssetTypesList
