#include "Kyoto/NAssetTypesList.hpp"

namespace NAssetTypesList {

static const SAssetTypeInfo skAssetTypes[] = {
    {"Model", 'CMDL', EResourceType(1), 114, 125, 0}, // 0
    {"SkinnedModel", 'SMDL', EResourceType(14), 127, 133, 0},
    {"WorldModel", 'WMDL', EResourceType(6), 118, 124, 0},
    {"VertexAnimatedModel", 'CMDL', EResourceType(46), 114, 125, 0},
    {"Texture", 'TXTR', EResourceType(0), 47, 51, 0},
    {"TextureCube", 'TXTR', EResourceType(18), 47, 51, 0}, // 5
    {"TextureArray", 'TXTR', EResourceType(23), 47, 52, 0},
    {"TextureVolume", 'TXTR', EResourceType(27), 47, 51, 0},
    {"CookedCollision", 'CLSN', EResourceType(10), 11, 22, 1},
    {"DynamicCollision", 'DCLN', EResourceType(5), 9, 18, 1},
    {"GenericParticleSystem", 'GENP', EResourceType(7), 61, 62, 0}, // 10
    {"SwooshParticleSystem", 'SWSH', EResourceType(13), 61, 62, 0},
    {"TransformParticleSystem", 'XFRM', EResourceType(11), 61, 62, 0},
    {"Electric2ParticleSystem", 'ELC2', EResourceType(66), 61, 62, 0},
    {"LooseData", 'LDTA', EResourceType(8), 11, 12, 1},
    {"Room", 'ROOM', EResourceType(4), 147, 160, 0}, // 15
    {"Anim", 'ANIM', EResourceType(2), 25, 25, 1},
    {"Skel", 'SKEL', EResourceType(9), 26, 26, 1},
    {"Sand", 'SAND', EResourceType(15), 34, 34, 1},
    {"Char", 'CHAR', EResourceType(16), 25, 25, 1},
    {"FSM Editor", 'FSMC', EResourceType(17), 23, 23, 1}, // 20
    {"RuleSet", 'RSTC', EResourceType(19), 10, 10, 1},
    {"Material", 'MTRL', EResourceType(20), 168, 168, 0},
    {"Locator", 'LCTR', EResourceType(24), 6, 6, 1},
    {"AudioBusHierarchy", 'CABH', EResourceType(28), 16, 16, 1},
    {"AudioSample", 'CSMP', EResourceType(25), 31, 31, 0}, // 25
    {"StreamingAudioSample", 'CRAS', EResourceType(-1), 31, 31, 0},
    {"AudioSoundEffect", 'CAUD', EResourceType(21), 31, 31, 0},
    {"UniverseInfo", 'UINF', EResourceType(29), 20, 20, 1},
    {"MessageTable", 'MSBT', EResourceType(31), 10, 10, 1},
    {"Pathfinding", 'PATH', EResourceType(32), 73, 74, 1}, // 30
    {"Font", 'FONT', EResourceType(33), 18, 18, 1},
    {"ModConContainer", 'MCON', EResourceType(35), 41, 44, 1},
    {"DependencyGroup", 'DGRP', EResourceType(-1), 3, 3, 1},
    {"Terrain", 'TERR', EResourceType(36), 21, 21, 0},
    {"Occlusion", 'OCCL', EResourceType(37), 19, 19, 1}, // 35
    {"CharacterProject", 'CHPR', EResourceType(38), 96, 98, 1},
    {"MIDI", 'CMID', EResourceType(39), 11, 11, 1},
    {"AudioSampleBank", 'CBNK', EResourceType(41), 12, 12, 1},
    {"Vibration", 'VIBR', EResourceType(42), 4, 4, 1},
    {"SamplerVoiceBank", 'VBNK', EResourceType(45), 11, 11, 1}, // 40
    {"MusicCue", 'MCUE', EResourceType(47), 5, 5, 1},
    {"MIDIBank", 'MDBK', EResourceType(48), 4, 4, 1},
    {"BakedLightingLookup", 'BKLT', EResourceType(49), 4, 4, 1},
    {"GuiFrame", 'GUIF', EResourceType(50), 17, 17, 1},
    {"LegacyFSM", 'LFSM', EResourceType(51), 7, 7, 1}, // 45
    {"LegacyPathfinding", 'LPTH', EResourceType(52), 7, 7, 1},
    {"LegacyPathfinding2", 'LPT2', EResourceType(53), 7, 7, 1},
    {"LegacyFSM2", 'LFS2', EResourceType(54), 7, 7, 1},
    {"LegacyTweak", 'LTWK', EResourceType(55), 7, 7, 1},
    {"LegacyNTweak", 'LNTK', EResourceType(56), 7, 7, 1}, // 50
    {"LegacyScan", 'LSCN', EResourceType(57), 7, 7, 1},
    {"WeaponSystem", 'WPSM', EResourceType(58), 61, 62, 0},
    {"DataEnum", 'ENUM', EResourceType(59), 5, 5, 1},
    {"DecalSystem", 'DPSM', EResourceType(60), 61, 62, 0},
    {"CollisionResponseSystem", 'CRSM', EResourceType(61), 61, 62, 0}, // 55
    {"LegacyUniverseHint", 'LUHR', EResourceType(62), 5, 5, 1},
    {"ElectricSystem", 'ELSM', EResourceType(63), 61, 62, 0},
    {"Map", 'CMAP', EResourceType(64), 13, 13, 1},
    {"LegacyMapUniverse", 'LMPU', EResourceType(65), 7, 7, 1},
    {"LightProbe", 'LTPB', EResourceType(30), 66, 73, 0}, // 60
    {"ReflectionProbe", 'REFL', EResourceType(67), 3, 3, 1},
    {"MaterialInstance", 'MATI', EResourceType(68), 11, 13, 1},
    {"FMV", 'FMV0', EResourceType(69), 7, 7, 0},
    {"InputMacro", 'INPM', EResourceType(70), 3, 3, 1},
    {"VectorField", 'VECF', EResourceType(71), 4, 5, 1}, // 65
    {"SaveGame", 'SVGM', EResourceType(72), 3, 3, 1},
    {"ShaderGraph", 'SHGR', EResourceType(73), 3, 3, 1},
    {"ShaderHint", 'SHNT', EResourceType(74), 4, 4, 1},
};

// By the number of the resource type; the first is for -1.
static const SAssetTypeInfo* const skByResourceType[] = {
    &skAssetTypes[26], &skAssetTypes[4], &skAssetTypes[0], &skAssetTypes[16],
    nullptr, &skAssetTypes[15], &skAssetTypes[9], &skAssetTypes[2],
    &skAssetTypes[10], &skAssetTypes[14], &skAssetTypes[17], &skAssetTypes[8],
    &skAssetTypes[12], nullptr, &skAssetTypes[11], &skAssetTypes[1],
    &skAssetTypes[18], &skAssetTypes[19], &skAssetTypes[20], &skAssetTypes[5],
    &skAssetTypes[21], &skAssetTypes[22], &skAssetTypes[27], nullptr,
    &skAssetTypes[6], &skAssetTypes[23], &skAssetTypes[25], nullptr,
    &skAssetTypes[7], &skAssetTypes[24], &skAssetTypes[28], &skAssetTypes[60],
    &skAssetTypes[29], &skAssetTypes[30], &skAssetTypes[31], nullptr,
    &skAssetTypes[32], &skAssetTypes[34], &skAssetTypes[35], &skAssetTypes[36],
    &skAssetTypes[37], nullptr, &skAssetTypes[38], &skAssetTypes[39],
    nullptr, nullptr, &skAssetTypes[40], &skAssetTypes[3],
    &skAssetTypes[41], &skAssetTypes[42], &skAssetTypes[43], &skAssetTypes[44],
    &skAssetTypes[45], &skAssetTypes[46], &skAssetTypes[47], &skAssetTypes[48],
    &skAssetTypes[49], &skAssetTypes[50], &skAssetTypes[51], &skAssetTypes[52],
    &skAssetTypes[53], &skAssetTypes[54], &skAssetTypes[55], &skAssetTypes[56],
    &skAssetTypes[57], &skAssetTypes[58], &skAssetTypes[59], &skAssetTypes[13],
    &skAssetTypes[61], &skAssetTypes[62], &skAssetTypes[63], &skAssetTypes[64],
    &skAssetTypes[65], &skAssetTypes[66], &skAssetTypes[67], &skAssetTypes[68],
};

uint query_num_asset_type_info_count() { return sizeof(skAssetTypes) / sizeof(skAssetTypes[0]); }

const SAssetTypeInfo* query_asset_type_info_by_index(uint index) { return &skAssetTypes[index]; }

const SAssetTypeInfo* query_asset_type_info_by_type(uint type) {
  switch (type) {
  case 'SMDL':
    return &skAssetTypes[1];
  case 'WMDL':
    return &skAssetTypes[2];
  case 'TXTR':
    return &skAssetTypes[4];
  case 'CLSN':
    return &skAssetTypes[8];
  case 'DCLN':
    return &skAssetTypes[9];
  case 'GENP':
    return &skAssetTypes[10];
  case 'SWSH':
    return &skAssetTypes[11];
  case 'XFRM':
    return &skAssetTypes[12];
  case 'ELC2':
    return &skAssetTypes[13];
  case 'LDTA':
    return &skAssetTypes[14];
  case 'ROOM':
    return &skAssetTypes[15];
  case 'ANIM':
    return &skAssetTypes[16];
  case 'SKEL':
    return &skAssetTypes[17];
  case 'SAND':
    return &skAssetTypes[18];
  case 'CHAR':
    return &skAssetTypes[19];
  case 'FSMC':
    return &skAssetTypes[20];
  case 'RSTC':
    return &skAssetTypes[21];
  case 'MTRL':
    return &skAssetTypes[22];
  case 'LCTR':
    return &skAssetTypes[23];
  case 'CABH':
    return &skAssetTypes[24];
  case 'CSMP':
    return &skAssetTypes[25];
  case 'CRAS':
    return &skAssetTypes[26];
  case 'CAUD':
    return &skAssetTypes[27];
  case 'UINF':
    return &skAssetTypes[28];
  case 'MSBT':
    return &skAssetTypes[29];
  case 'PATH':
    return &skAssetTypes[30];
  case 'FONT':
    return &skAssetTypes[31];
  case 'MCON':
    return &skAssetTypes[32];
  case 'DGRP':
    return &skAssetTypes[33];
  case 'TERR':
    return &skAssetTypes[34];
  case 'OCCL':
    return &skAssetTypes[35];
  case 'CHPR':
    return &skAssetTypes[36];
  case 'CMID':
    return &skAssetTypes[37];
  case 'CBNK':
    return &skAssetTypes[38];
  case 'VIBR':
    return &skAssetTypes[39];
  case 'VBNK':
    return &skAssetTypes[40];
  case 'MCUE':
    return &skAssetTypes[41];
  case 'MDBK':
    return &skAssetTypes[42];
  case 'BKLT':
    return &skAssetTypes[43];
  case 'GUIF':
    return &skAssetTypes[44];
  case 'LFSM':
    return &skAssetTypes[45];
  case 'LPTH':
    return &skAssetTypes[46];
  case 'LPT2':
    return &skAssetTypes[47];
  case 'LFS2':
    return &skAssetTypes[48];
  case 'LTWK':
    return &skAssetTypes[49];
  case 'LNTK':
    return &skAssetTypes[50];
  case 'LSCN':
    return &skAssetTypes[51];
  case 'WPSM':
    return &skAssetTypes[52];
  case 'ENUM':
    return &skAssetTypes[53];
  case 'DPSM':
    return &skAssetTypes[54];
  case 'CRSM':
    return &skAssetTypes[55];
  case 'LUHR':
    return &skAssetTypes[56];
  case 'ELSM':
    return &skAssetTypes[57];
  case 'CMAP':
    return &skAssetTypes[58];
  case 'LMPU':
    return &skAssetTypes[59];
  case 'LTPB':
    return &skAssetTypes[60];
  case 'REFL':
    return &skAssetTypes[61];
  case 'MATI':
    return &skAssetTypes[62];
  case 'FMV0':
    return &skAssetTypes[63];
  case 'INPM':
    return &skAssetTypes[64];
  case 'VECF':
    return &skAssetTypes[65];
  case 'SVGM':
    return &skAssetTypes[66];
  case 'SHGR':
    return &skAssetTypes[67];
  case 'SHNT':
    return &skAssetTypes[68];
  case 'CMDL':
  default:
    return &skAssetTypes[0];
  }
}

const SAssetTypeInfo* query_asset_type_info_by_resource_type(EResourceType type) {
  const uint index = uint(type + 1);
  return index < sizeof(skByResourceType) / sizeof(skByResourceType[0]) ? skByResourceType[int(index)] : nullptr;
}

bool query_asset_type_has_package_dependencies(EAssetTypes type) {
  switch (uint(type)) {
  case 'ANIM':
  case 'CLSN':
  case 'CSMP':
  case 'DCLN':
  case 'PATH':
  case 'SKEL':
  case 'TERR':
  case 'TXTR':
    return false;
  default:
    return true;
  }
}

bool query_asset_type_supports_token_reload(EAssetTypes type) {
  switch (uint(type)) {
  case 'CMDL':
  case 'MATI':
  case 'REFL':
  case 'SMDL':
  case 'TERR':
  case 'TXTR':
  case 'WMDL':
    return true;
  default:
    return false;
  }
}

bool query_asset_type_supports_token_obsolescence(EAssetTypes type) {
  switch (uint(type)) {
  case 'ANIM':
  case 'CAUD':
  case 'CLSN':
  case 'CSMP':
  case 'DCLN':
  case 'GENP':
  case 'PATH':
  case 'SWSH':
  case 'XFRM':
    return true;
  default:
    return false;
  }
}

bool query_asset_type_supports_parent_token_obsolescence(EAssetTypes type) {
  switch (uint(type)) {
  case 'CSMP':
  case 'GENP':
  case 'SWSH':
    return true;
  default:
    return false;
  }
}

uint query_shader_critical_version() { return 21; }

} // namespace NAssetTypesList
