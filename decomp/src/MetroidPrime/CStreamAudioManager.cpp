#include "MetroidPrime/NMP1AudioUtils.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/algorithm.hpp"

namespace NMP1AudioUtils {

struct SStreamedFile {
  const char* mName;
  CObjectId mId;
};

// The GameCube game's files of music and what became of them, sorted by name.
static const SStreamedFile sStreamedFiles[] = {
  {"amb_x_elevator_lp_02", CObjectId(CGuid(0x27de9d19, 0x00c0, 0x4e79, 0x8d, 0x85, 0xea, 0xfe, 0x6b, 0xd7, 0x1d, 0x13))},
  {"crash-ship-3", CObjectId(CGuid(0x7f9ebdb7, 0xe9e6, 0x46eb, 0xb0, 0x04, 0x2d, 0xc8, 0x3d, 0x67, 0x7e, 0x0a))},
  {"crash-ship-mae", CObjectId(CGuid(0x51b3e810, 0x7d6b, 0x4b97, 0x8b, 0xcc, 0x65, 0xf5, 0xd2, 0xfb, 0x2d, 0xff))},
  {"CraterReveal2", CObjectId(CGuid(0x1a333be8, 0x0c8d, 0x41c8, 0x80, 0xe1, 0x3b, 0x68, 0xd4, 0x0c, 0x2d, 0x0d))},
  {"cra_main", CObjectId(CGuid(0x2ffcefa9, 0x7bf3, 0x42f6, 0x8a, 0x0f, 0xc3, 0x00, 0x20, 0x6e, 0x4a, 0x98))},
  {"cra_mprime1", CObjectId(CGuid(0x3594e2de, 0x7593, 0x43ea, 0x99, 0x9a, 0x6b, 0xbf, 0xa6, 0x06, 0xf4, 0x4f))},
  {"cra_mprime2", CObjectId(CGuid(0xa663cd4f, 0xc21d, 0x4845, 0xb2, 0x43, 0x3b, 0xe1, 0xed, 0xba, 0x27, 0xd5))},
  {"elevatorambience", CObjectId(CGuid(0x10000000, 0x001a, 0xfd20, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x89))},
  {"end-escape", CObjectId(CGuid(0xae5455ad, 0x07ac, 0x449b, 0xa4, 0xaf, 0x27, 0x3b, 0x87, 0x4b, 0x68, 0x05))},
  {"end-escape-short", CObjectId(CGuid(0x56fd195f, 0xfd09, 0x47cf, 0x9a, 0x8c, 0x80, 0x53, 0xf8, 0xbd, 0x88, 0xc5))},
  {"ending3", CObjectId(CGuid(0x0b2ff7f2, 0xacf5, 0x4488, 0xb6, 0xc3, 0x3d, 0xe9, 0x3d, 0x3d, 0x3c, 0xb8))},
  {"evt_x_event_00", CObjectId(CGuid(0x05bb2a69, 0x1422, 0x4691, 0xb5, 0x0d, 0xc2, 0xcc, 0x7e, 0x85, 0x26, 0x20))},
  {"frontend_1", CObjectId(CGuid(0x44a199c7, 0x8717, 0x4b07, 0x9d, 0x2b, 0xea, 0xb8, 0x27, 0x7f, 0xc5, 0x3f))},
  {"frontend_2", CObjectId(CGuid(0x0b2ff7f2, 0xacf5, 0x4488, 0xb6, 0xc3, 0x3d, 0xe9, 0x3d, 0x3d, 0x3c, 0xb8))},
  {"gen_elevator", CObjectId(CGuid(0x5156ac84, 0x1cd5, 0x4ff0, 0x80, 0xc6, 0x25, 0xa8, 0xb0, 0x3a, 0xb3, 0xed))},
  {"gen_puzzle", CObjectId(CGuid(0x1077bc4a, 0xd19c, 0x42cf, 0x8f, 0xca, 0xa8, 0xe7, 0xc1, 0x40, 0xf9, 0x3b))},
  {"gen_recharge", CObjectId(CGuid(0x3150f05e, 0xb755, 0x40b7, 0x9d, 0x20, 0xe0, 0x98, 0x1c, 0x6c, 0xd3, 0xa0))},
  {"gen_SaveStation", CObjectId(CGuid(0x41d96a31, 0x11c7, 0x4433, 0xb3, 0xac, 0xa2, 0xeb, 0xe7, 0x88, 0xe0, 0x38))},
  {"gen_ShortBattle", CObjectId(CGuid(0x6d41061a, 0x566b, 0x4429, 0xb1, 0x36, 0x47, 0x88, 0x26, 0xa8, 0xd3, 0xeb))},
  {"gen_ShortBattle2", CObjectId(CGuid(0x0d9cfca7, 0x8e44, 0x4ac1, 0xb9, 0xdb, 0xec, 0x16, 0x4b, 0xea, 0x52, 0x5d))},
  {"ice_chapel", CObjectId(CGuid(0xcf47ab58, 0x854a, 0x4e2b, 0x9a, 0xb0, 0xdc, 0x7d, 0xff, 0x7d, 0x54, 0x85))},
  {"ice_connect", CObjectId(CGuid(0x92e07a3b, 0xc1b3, 0x4582, 0xab, 0x6e, 0xd8, 0xc3, 0x86, 0x90, 0x26, 0x6d))},
  {"ice_kincyo", CObjectId(CGuid(0x180e8b5d, 0xb253, 0x43f2, 0xb6, 0x0f, 0xff, 0xe7, 0x90, 0x88, 0x78, 0x93))},
  {"ice_shorelines", CObjectId(CGuid(0xc8b0beae, 0x0e8c, 0x4d50, 0xbf, 0xfa, 0x0d, 0x9b, 0x17, 0x85, 0x70, 0xcd))},
  {"ice_thardus", CObjectId(CGuid(0x13b554d9, 0x2865, 0x455e, 0xb2, 0x58, 0xad, 0x90, 0x9a, 0x6d, 0x7e, 0xca))},
  {"ice_worldmain", CObjectId(CGuid(0x2b92c1ed, 0x747a, 0x4117, 0xbe, 0x08, 0x45, 0x7d, 0x7a, 0xec, 0xb9, 0xbe))},
  {"ice_x_wind_lp_00", CObjectId(CGuid(0x20d2e535, 0x11a4, 0x4f35, 0xab, 0xd2, 0xd4, 0xec, 0x31, 0x03, 0xbf, 0xc2))},
  {"int_biohazard", CObjectId(CGuid(0x19d6bc83, 0x28c2, 0x4d29, 0x82, 0xcf, 0x5a, 0xe4, 0x08, 0x0e, 0x84, 0xd8))},
  {"int_escape", CObjectId(CGuid(0x355dc96f, 0x0f79, 0x4125, 0x8e, 0x81, 0x98, 0x2e, 0x2b, 0x36, 0xcb, 0x85))},
  {"int_introcinema", CObjectId(CGuid(0xcbf27370, 0x7f7a, 0x4e4a, 0xa4, 0x1a, 0xdd, 0xdd, 0x83, 0xb1, 0x4c, 0x53))},
  {"int_introstage", CObjectId(CGuid(0x321463fa, 0x2139, 0x41b7, 0x83, 0x62, 0x92, 0x39, 0x7f, 0x3a, 0x04, 0xd9))},
  {"int_parasitequeen", CObjectId(CGuid(0x6c9f1b0b, 0x5da8, 0x4b64, 0x8c, 0xa1, 0xd5, 0xa4, 0x98, 0x28, 0xbb, 0x1d))},
  {"int_space", CObjectId(CGuid(0x0dc19d56, 0xba24, 0x4776, 0x99, 0x1a, 0xa3, 0x97, 0x47, 0xec, 0xac, 0xe2))},
  {"int_toujou", CObjectId(CGuid(0xa328f09a, 0xbe21, 0x4070, 0x8a, 0x36, 0x06, 0xb4, 0x05, 0x98, 0x90, 0x76))},
  {"itm_x_short_02", CObjectId(CGuid(0x906207aa, 0xc7d7, 0x4cb5, 0xba, 0x56, 0xf0, 0x53, 0x40, 0xeb, 0x43, 0xc4))},
  {"jin_artifact", CObjectId(CGuid(0xa9f7677a, 0xe1a1, 0x4546, 0xab, 0xa3, 0xc7, 0x8f, 0xd5, 0x37, 0x93, 0xa3))},
  {"jin_itemattain", CObjectId(CGuid(0x8c42b0ee, 0x8006, 0x4e4d, 0xa1, 0x9f, 0x9c, 0x9f, 0xbe, 0x44, 0x5b, 0x5a))},
  {"lav_lavamae", CObjectId(CGuid(0x58e9f6c7, 0x9ca9, 0x42c8, 0xb8, 0x39, 0xa7, 0xf5, 0x77, 0xf3, 0x5b, 0xef))},
  {"lav_lavamain", CObjectId(CGuid(0x4470aca3, 0x4c39, 0x422b, 0xa0, 0xcf, 0x8a, 0xac, 0x0b, 0xf0, 0xfb, 0x9b))},
  {"min_dark", CObjectId(CGuid(0xdb1a6d66, 0x35f9, 0x467f, 0x87, 0xc6, 0x35, 0x3d, 0xb1, 0x73, 0x6d, 0x92))},
  {"min_main", CObjectId(CGuid(0x7e894b8d, 0xcbd8, 0x46ad, 0xb2, 0x2e, 0x2d, 0xb1, 0xac, 0x70, 0x31, 0x64))},
  {"min_omegapirate", CObjectId(CGuid(0x09b864d6, 0x1613, 0x4c46, 0xad, 0x56, 0xe6, 0x3c, 0xcf, 0x45, 0x14, 0x8e))},
  {"min_phazon", CObjectId(CGuid(0x070a7c85, 0x228a, 0x44f4, 0x96, 0x83, 0x8d, 0xd3, 0x48, 0x16, 0xc9, 0xbc))},
  {"min_x_wind_lp_01", CObjectId(CGuid(0xdcb9bd45, 0x601f, 0x4e2f, 0x88, 0x82, 0x78, 0x40, 0xa4, 0x20, 0xa7, 0xeb))},
  {"over-craterreveal", CObjectId(CGuid(0x00000000, 0x0000, 0x0000, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00))},
  {"over-ridley", CObjectId(CGuid(0xaf6df6eb, 0x76f9, 0x4840, 0xb4, 0xa5, 0xd8, 0x90, 0x53, 0x81, 0x9b, 0x6a))},
  {"over-ridleydeath", CObjectId(CGuid(0xd8dd0d00, 0x0b61, 0x4e4c, 0x93, 0x19, 0x52, 0xed, 0x68, 0xaa, 0xdb, 0x2a))},
  {"over-stonehenge", CObjectId(CGuid(0x753fc431, 0xf031, 0x48aa, 0x8d, 0xf5, 0x38, 0x9c, 0x73, 0xe5, 0x76, 0xb4))},
  {"over-world", CObjectId(CGuid(0x55beb3bf, 0xaefa, 0x4ef0, 0xa3, 0xe7, 0x4b, 0xc2, 0x3f, 0xd1, 0xbd, 0xb3))},
  {"over-world-daichi", CObjectId(CGuid(0x09c619df, 0x5883, 0x4af0, 0xa9, 0x2d, 0x8b, 0x98, 0xea, 0xcd, 0xef, 0xf9))},
  {"ove_x_stonlasr_lp_01", CObjectId(CGuid(0x2fa62230, 0x57dd, 0x4dcf, 0x82, 0xa8, 0x89, 0xb2, 0x4b, 0x90, 0x49, 0x3c))},
  {"pir_battle3", CObjectId(CGuid(0xe27fa131, 0x9e0b, 0x4243, 0x9b, 0xd6, 0x56, 0xfc, 0xea, 0xcd, 0xa2, 0x32))},
  {"pir_isogi", CObjectId(CGuid(0x993dd1a3, 0x706c, 0x4d2e, 0xab, 0x0e, 0x9d, 0xd2, 0x65, 0xc5, 0x95, 0x74))},
  {"pir_yoin", CObjectId(CGuid(0x8a54c469, 0x765b, 0x4552, 0x98, 0xb8, 0x7b, 0x20, 0xbb, 0xca, 0xe6, 0x61))},
  {"pir_zencyo", CObjectId(CGuid(0x957a08b0, 0x69d4, 0x4612, 0x9f, 0xb0, 0x6d, 0x59, 0x39, 0x84, 0x05, 0x74))},
  {"pvm01", CObjectId(CGuid(0xc104f39e, 0x5af3, 0x42f5, 0xbc, 0xdb, 0xd7, 0xe5, 0xad, 0x3d, 0xc6, 0xa8))},
  {"rid_r_death_01", CObjectId(CGuid(0xba29e2de, 0x4508, 0x479f, 0xbe, 0x3d, 0x2b, 0xf2, 0x82, 0x7c, 0xbf, 0x0a))},
  {"ruins-first", CObjectId(CGuid(0x050d3b34, 0x87d1, 0x4aed, 0xaf, 0x79, 0xa9, 0xdd, 0x1a, 0x58, 0x49, 0xda))},
  {"ruins-naka", CObjectId(CGuid(0x9a8cc9aa, 0x28f3, 0x49a8, 0x8b, 0x41, 0x3a, 0x85, 0xff, 0xda, 0x48, 0x4e))},
  {"ruins-soto-a", CObjectId(CGuid(0x917b570b, 0xd412, 0x425c, 0x96, 0x65, 0x3a, 0xae, 0x8d, 0x1b, 0x72, 0x17))},
  {"ruins-soto-b", CObjectId(CGuid(0x6d17d678, 0xcf06, 0x4b12, 0x91, 0xc8, 0x61, 0xe7, 0xe1, 0x52, 0xcb, 0x8c))},
  {"rui_chozobowling", CObjectId(CGuid(0xc5e603c5, 0x3e00, 0x4603, 0xbd, 0x94, 0x19, 0x4e, 0x6b, 0xee, 0x5c, 0x5e))},
  {"rui_flaaghra", CObjectId(CGuid(0xafa54676, 0xcafa, 0x46a6, 0xbf, 0x0f, 0x74, 0x4a, 0x70, 0x21, 0x90, 0xbf))},
  {"rui_hivetotem", CObjectId(CGuid(0xa3e85046, 0x8116, 0x4ec6, 0x87, 0x92, 0xb9, 0x0f, 0x02, 0xe9, 0xd3, 0x7d))},
  {"rui_monkeylower", CObjectId(CGuid(0x227d6edf, 0x67dd, 0x4e6c, 0xa2, 0x7b, 0x01, 0xa8, 0x81, 0x95, 0x66, 0x55))},
  {"rui_samus", CObjectId(CGuid(0x941064a2, 0x1f88, 0x4d53, 0xae, 0x24, 0x41, 0x74, 0xe7, 0x8b, 0x72, 0x4d))},
  {"samusjak", CObjectId(CGuid(0x5de1a19d, 0xfa9c, 0x495d, 0x85, 0xae, 0x3d, 0x2a, 0x42, 0x43, 0x32, 0x1d))},
  {"sam_samusappear", CObjectId(CGuid(0x1ab2902c, 0x536f, 0x4519, 0xa9, 0xd4, 0xb4, 0x0f, 0x2f, 0xd0, 0x65, 0x03))},
  {"tha_b_enraged_00", CObjectId(CGuid(0x10000000, 0x001a, 0xfd20, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x36))},
  {"tha_r_death_00", CObjectId(CGuid(0xa8886e84, 0x4ff8, 0x4196, 0xb2, 0x78, 0x89, 0x35, 0x2c, 0x4c, 0x4e, 0x91))},
  {"vox_craterend_00", CObjectId(CGuid(0xe9a96c40, 0x6c22, 0x4b18, 0xa0, 0x5f, 0xe4, 0x05, 0x24, 0x65, 0x5b, 0x9c))},
  {"vox_intro_01", CObjectId(CGuid(0xb116db3c, 0x49d5, 0x4298, 0x82, 0xa3, 0xc9, 0xd4, 0xca, 0x05, 0x90, 0x5b))},
  {"vox_x_crashed_00", CObjectId(CGuid(0x9e9a9b8c, 0x3e6c, 0x4201, 0xa6, 0x88, 0x28, 0x4f, 0x18, 0xc9, 0xc3, 0x3e))},
  {"vox_x_crater_00", CObjectId(CGuid(0x62414271, 0x51d0, 0x4ba5, 0x93, 0xb2, 0x56, 0x51, 0x40, 0x68, 0xa4, 0x40))},
  {"vox_x_crater_01", CObjectId(CGuid(0xf32bd90f, 0xaa18, 0x4cfb, 0x83, 0xc3, 0x82, 0x5c, 0xa6, 0x8f, 0x04, 0x8d))},
  {"vox_x_danger_00", CObjectId(CGuid(0x7fab5f91, 0x8f9d, 0x466c, 0xbd, 0x82, 0xd3, 0xaf, 0x5b, 0x2a, 0x89, 0xf7))},
  {"vox_x_doors_00", CObjectId(CGuid(0x33ec71f8, 0x4013, 0x4939, 0xb4, 0x3b, 0x80, 0xdb, 0xed, 0xe1, 0x8f, 0xbb))},
  {"vox_x_doors_01", CObjectId(CGuid(0x840490f8, 0x751b, 0x4385, 0xac, 0x27, 0xdc, 0x64, 0x84, 0x33, 0xba, 0xca))},
  {"vox_x_frigate_01", CObjectId(CGuid(0x140c5caa, 0x3f0f, 0x40d8, 0x8b, 0xb1, 0x83, 0xf4, 0x21, 0x3e, 0x83, 0x30))},
  {"vox_x_gameend_00", CObjectId(CGuid(0x94fb6902, 0x3a9c, 0x41b6, 0xb3, 0x8a, 0xaf, 0xbb, 0xcd, 0xdb, 0x37, 0xce))},
  {"vox_x_gameend_01", CObjectId(CGuid(0x6f613877, 0x82d5, 0x4496, 0xa7, 0xc1, 0x25, 0x67, 0xc9, 0x97, 0x89, 0x86))},
  {"vox_x_hazard_00", CObjectId(CGuid(0xd5035f4c, 0x0f24, 0x4d86, 0x8d, 0xf6, 0x23, 0x8e, 0xec, 0xc8, 0x61, 0x1d))},
  {"vox_x_heatdam_00", CObjectId(CGuid(0xd514e57a, 0x7b84, 0x4918, 0xa9, 0x8c, 0x46, 0x20, 0x34, 0x29, 0x5b, 0x3c))},
  {"vox_x_heatdoor_00", CObjectId(CGuid(0x2431d787, 0x363b, 0x407b, 0xb4, 0xcb, 0x3a, 0xd6, 0xb4, 0x3a, 0x38, 0xbe))},
  {"vox_x_ice_00", CObjectId(CGuid(0x5328db38, 0xcab1, 0x4db2, 0x8c, 0x0e, 0x94, 0xb3, 0x1b, 0x6c, 0x30, 0x67))},
  {"vox_x_ice_01", CObjectId(CGuid(0xe9b204fa, 0x0df6, 0x46a3, 0x8e, 0xb2, 0xe8, 0xaf, 0xae, 0x80, 0xae, 0x1a))},
  {"vox_x_introcine_00", CObjectId(CGuid(0xffbfb602, 0x37d2, 0x4270, 0xbc, 0xe9, 0xaa, 0x28, 0x33, 0x55, 0xa8, 0x8a))},
  {"vox_x_lava_00", CObjectId(CGuid(0xe9ab467f, 0xb3a9, 0x4d20, 0xb4, 0xde, 0x7c, 0x2f, 0x90, 0x40, 0xda, 0xbb))},
  {"vox_x_lava_01", CObjectId(CGuid(0x7d30264e, 0x00d7, 0x413d, 0xa6, 0x4f, 0xae, 0x44, 0x9e, 0xfb, 0x6d, 0x09))},
  {"vox_x_malcbeam_00", CObjectId(CGuid(0x4c7742a1, 0xa173, 0x45be, 0xaa, 0x2c, 0x11, 0xa0, 0x65, 0xb9, 0x6c, 0x61))},
  {"vox_x_malgrapl_00", CObjectId(CGuid(0x834f76c7, 0xb95d, 0x4422, 0xb5, 0x6d, 0xe8, 0x0c, 0x0a, 0x2b, 0xc6, 0xf3))},
  {"vox_x_malmissil_00", CObjectId(CGuid(0xe625801f, 0xbc42, 0x48e2, 0x91, 0xee, 0x56, 0xc5, 0xbb, 0xda, 0xe8, 0xf4))},
  {"vox_x_malmorph_00", CObjectId(CGuid(0x27f96008, 0xc906, 0x4042, 0x87, 0x58, 0x5c, 0x30, 0xc4, 0x6c, 0x2d, 0x38))},
  {"vox_x_malvaria_00", CObjectId(CGuid(0xd4cfd65a, 0x7b4a, 0x45a7, 0x81, 0xfd, 0x96, 0xca, 0x05, 0x07, 0xfc, 0x15))},
  {"vox_x_mines_00", CObjectId(CGuid(0xe57d98b1, 0x5416, 0x4bff, 0xa6, 0x19, 0x89, 0x7d, 0x9e, 0x80, 0x8c, 0x3f))},
  {"vox_x_mines_01", CObjectId(CGuid(0x771a7489, 0xdc44, 0x4f10, 0xa7, 0x1d, 0x57, 0xda, 0x75, 0x53, 0x56, 0x58))},
  {"vox_x_over_00", CObjectId(CGuid(0xc9e6fad1, 0x27ad, 0x4c72, 0xa7, 0xda, 0x0b, 0x8f, 0x11, 0x1d, 0x41, 0xef))},
  {"vox_x_over_01", CObjectId(CGuid(0x597c3d18, 0x03d0, 0x4aab, 0xac, 0x86, 0xd2, 0xfb, 0xb2, 0x63, 0x76, 0xf4))},
  {"vox_x_radiatn_00", CObjectId(CGuid(0x1a62bc5b, 0xdce1, 0x4dac, 0xb7, 0x70, 0x25, 0x6c, 0x34, 0x78, 0xa1, 0xcd))},
  {"vox_x_ruins_00", CObjectId(CGuid(0xd071bc9b, 0x5ff9, 0x4470, 0xbc, 0x04, 0x56, 0x08, 0x6c, 0xfa, 0xcc, 0x99))},
  {"vox_x_ruins_01", CObjectId(CGuid(0x151706b6, 0x4829, 0x4894, 0xb0, 0xbc, 0x88, 0xa7, 0x54, 0x0c, 0xe8, 0xfc))},
};

struct SCompareStreamedFiles {
  inline bool operator()(const SStreamedFile& file, const rstl::string& name) const {
    return CStringExtras::CompareCaseInsensitive(rstl::string_l(file.mName), name) < 0;
  }
  inline bool operator()(const rstl::string& name, const SStreamedFile& file) const {
    return CStringExtras::CompareCaseInsensitive(name, rstl::string_l(file.mName)) < 0;
  }
};

// Music in stereo has two files with a line between them, the second one's name ending in R.
static const CObjectId& FindResourceForFile(const rstl::string& file) {
  ulong start = 0;
  int suffix = 0;
  const ulong line = file.find('|');
  if (line != rstl::string::npos) {
    suffix = 1;
    start = line + 1;
  }
  const ulong slash = file.rfind('/');
  if (slash != rstl::string::npos) {
    start = slash + 1;
  }
  ulong count = rstl::string::npos;
  const ulong dot = file.rfind('.');
  if (dot != rstl::string::npos) {
    count = dot - start;
  }
  const rstl::string name = file.substr(start, count - suffix);

  const SStreamedFile* const end = sStreamedFiles + sizeof(sStreamedFiles) / sizeof(sStreamedFiles[0]);
  const SStreamedFile* const found = rstl::binary_find(&sStreamedFiles[0], end, name, SCompareStreamedFiles());
  return found != end ? found->mId : CObjectId::Invalid();
}

// What a channel does. The names are guesses.
enum EPlayState { kPS_Stopped, kPS_Queued, kPS_Loading, kPS_FadingIn, kPS_Playing, kPS_FadingOut, kPS_FadingToSilence };

struct SSoftwareStream {
  SSoftwareStream()
  : mArea(CObjectId::Invalid())
  , mMusic(true)
  , mNextState(kPS_Stopped)
  , mState(kPS_Stopped)
  , mVolume(0)
  , mFadeIn(0.f)
  , mFadeOut(0.f)
  , mFade(0.f) {}
  // One that waits until the channel is free.
  SSoftwareStream(const rstl::string& file, const CObjectId& area, uchar volume, float fadeIn, float fadeOut, bool music)
  : mFile(file.data())
  , mArea(area)
  , mMusic(music)
  , mSound(TOptionalToken< CAudioSoundEffect >::GetCachedObjLocked(*gpResourceStore, FindResourceForFile(file),
                                                                   CObjectId::Invalid()))
  , mNextState(kPS_Stopped)
  , mState(kPS_Queued)
  , mVolume(volume)
  , mFadeIn(fadeIn)
  , mFadeOut(fadeOut)
  , mFade(0.f) {
    if (!mSound.valid()) {
      mFile = rstl::string();
      mState = kPS_Stopped;
    }
  }
  // One that starts as soon as it is loaded.
  SSoftwareStream(const char* file, const CObjectId& area, const TCachedToken< CAudioSoundEffect >& sound, int volume,
                  float fadeIn, float fadeOut, bool music)
  : mFile(file)
  , mArea(area)
  , mMusic(music)
  , mSound(sound)
  , mNextState(fadeIn > 0.f ? kPS_FadingIn : kPS_Playing)
  , mState(kPS_Loading)
  , mVolume(volume)
  , mFadeIn(fadeIn)
  , mFadeOut(fadeOut)
  , mFade(fadeIn > 0.f ? 0.f : 1.f) {}

  SSoftwareStream& operator=(SSoftwareStream&& other) {
    mFile = rstl::move(other.mFile);
    mArea = other.mArea;
    mMusic = other.mMusic;
    if (&mSound != &other.mSound) {
      if (other.mSound.valid()) {
        mSound.assign(rstl::move(*other.mSound));
      } else {
        mSound.clear();
      }
    }
    mHandle = other.mHandle;
    mNextState = other.mNextState;
    mState = other.mState;
    mVolume = other.mVolume;
    mFadeIn = other.mFadeIn;
    mFadeOut = other.mFadeOut;
    mFade = other.mFade;
    return *this;
  }

  rstl::string mFile;
  CObjectId mArea;
  bool mMusic;
  rstl::optional_object< TCachedToken< CAudioSoundEffect > > mSound;
  CAudioHandle mHandle;
  EPlayState mNextState; // once it is loaded
  EPlayState mState;
  int mVolume;
  float mFadeIn;
  float mFadeOut;
  float mFade; // from 0 to 1
};
CHECK_SIZEOF(SSoftwareStream, 0x68);

int CStreamAudioManager::mGlobalVolume = 0x7f;
int CStreamAudioManager::mForegroundVolume = 0x7f;
bool CStreamAudioManager::mEnable = true;
bool CStreamAudioManager::mForegroundEnable = true;
int CStreamAudioManager::mDisableAudioForIOWinRefCount;

rstl::single_ptr< ISlot > mUpdateCallback;
rstl::single_ptr< ISlot > mShutdownCallback;

static SSoftwareStream sStreams[2];
static SSoftwareStream sQueuedStreams[2];

CObjectId CStreamAudioManager::GetResourceForFile(const rstl::string& file) { return FindResourceForFile(file); }

const CObjectId& CStreamAudioManager::GetAreaAssetId() { return CObjectId::Invalid(); }

void CStreamAudioManager::Shutdown() {
  StopAudio();
  mUpdateCallback.reset(nullptr);
  mShutdownCallback.reset(nullptr);
}

void CStreamAudioManager::StopAudio() {
  for (int i = 0; i < 2; ++i) {
    StopSoftwareNow(ESoftwareChannel(i));
    sStreams[i] = SSoftwareStream();
    sQueuedStreams[i] = SSoftwareStream();
  }
}

void CStreamAudioManager::StopSoftwareNow(ESoftwareChannel channel) {
  sStreams[channel].mHandle.ForceStop();
  sStreams[channel] = SSoftwareStream();
}

void CStreamAudioManager::StopForegroundAudio() {
  StopSoftwareNow(kSC_OneShot);
  sStreams[kSC_OneShot] = SSoftwareStream();
  sQueuedStreams[kSC_OneShot] = SSoftwareStream();
}

void CStreamAudioManager::ContinueAudio() {}

void CStreamAudioManager::EnableAudioForIOWin() {
  mDisableAudioForIOWinRefCount = rstl::max_val(mDisableAudioForIOWinRefCount, 1) - 1;
}

void CStreamAudioManager::DisableAudioForIOWin() { ++mDisableAudioForIOWinRefCount; }

inline float CStreamAudioManager::GetTargetVolume(int volume, bool music) {
  if (music) {
    if (!mEnable || mDisableAudioForIOWinRefCount != 0) {
      return 0.f;
    }
    return ConvertVolume(uchar(volume * mGlobalVolume / 0x7f));
  }
  if (!mForegroundEnable || mDisableAudioForIOWinRefCount != 0) {
    return 0.f;
  }
  return ConvertVolume(uchar(volume * mForegroundVolume / 0x7f));
}

// A script's way to say that the channel should stop.
static inline bool IsStop(const rstl::string& file) {
  return file.length() == 2 && file.data()[0] == 'S' && file.data()[1] == 'W';
}

void CStreamAudioManager::PlaySoftwareAudio(ESoftwareChannel channel, const rstl::string& file, const CObjectId& area,
                                            float fadeIn, float fadeOut, uchar volume, bool music) {
  if (mUpdateCallback.get() == nullptr) {
    mUpdateCallback = CAudioManager::AddPostScriptingUpdateCallback(TFunctorR< void, float >(&Update));
    mShutdownCallback = CAudioManager::AddShutdownCallback(TFunctorR< void >(&Shutdown));
  }

  SSoftwareStream& stream = sStreams[channel];
  const bool same = CStringExtras::CompareCaseInsensitive(stream.mFile, file) == 0;
  if (!same && stream.mState != kPS_Stopped) {
    sQueuedStreams[channel] = SSoftwareStream(file, area, volume, fadeIn, fadeOut, music);
    StopSoftwareAudio(channel, stream.mFile);
  } else if (stream.mState != kPS_Stopped) {
    stream.mFadeIn = fadeIn;
    stream.mFadeOut = fadeOut;
    stream.mVolume = volume;
    if (stream.mState == kPS_FadingOut) {
      if (!(fadeIn > __FLT_EPSILON__)) {
        stream.mFade = 1.f;
        stream.mState = kPS_Playing;
      } else {
        stream.mState = kPS_FadingIn;
      }
      sQueuedStreams[channel] = SSoftwareStream();
    }
  } else if (IsStop(file)) {
    stream.mHandle.Stop();
    stream.mHandle.SetNull();
    stream = SSoftwareStream();
  } else {
    const CObjectId& id = FindResourceForFile(file);
    if (id == CObjectId::Invalid()) {
      stream = SSoftwareStream();
      return;
    }
    const rstl::optional_object< TCachedToken< CAudioSoundEffect > > sound =
        TOptionalToken< CAudioSoundEffect >::GetCachedObjLocked(*gpResourceStore, id, CObjectId::Invalid());
    if (sound.valid()) {
      stream = SSoftwareStream(file.data(), area, *sound, volume, fadeIn, fadeOut, music);
    } else {
      stream = SSoftwareStream();
    }
  }
}

void CStreamAudioManager::Update(float dt) {
  UpdateSoftwareChannel(kSC_Looped, dt);
  UpdateSoftwareChannel(kSC_OneShot, dt);
}

void CStreamAudioManager::StopSoftwareAudio(ESoftwareChannel channel, const rstl::string& file) {
  SSoftwareStream& stream = sStreams[channel];
  SSoftwareStream& queued = sQueuedStreams[channel];
  if (CStringExtras::CompareCaseInsensitive(queued.mFile, file) == 0) {
    queued = SSoftwareStream();
    return;
  }
  if (CStringExtras::CompareCaseInsensitive(stream.mFile, file) != 0 || !stream.mHandle.IsValid() ||
      stream.mState == kPS_Stopped) {
    return;
  }
  if (__builtin_fabsf(stream.mFadeOut) < 0.00001f) {
    StopSoftwareNow(channel);
  } else if (stream.mState != kPS_FadingOut) {
    stream.mState = kPS_FadingOut;
  }
}

void CStreamAudioManager::FadeOutSoftwareAudio(ESoftwareChannel channel, float time) {
  SSoftwareStream& stream = sStreams[channel];
  switch (stream.mState) {
  case kPS_FadingIn:
  case kPS_Playing:
  case kPS_FadingToSilence:
    stream.mFadeOut = time;
    stream.mState = kPS_FadingToSilence;
    break;
  default:
    break;
  }
}

void CStreamAudioManager::FadeInSoftwareAudio(ESoftwareChannel channel, float time) {
  SSoftwareStream& stream = sStreams[channel];
  switch (stream.mState) {
  case kPS_FadingIn:
  case kPS_FadingOut:
  case kPS_FadingToSilence:
    stream.mFadeIn = time;
    stream.mState = kPS_FadingIn;
    break;
  default:
    break;
  }
}

void CStreamAudioManager::SetGlobalVolume(int volume) { mGlobalVolume = volume > 0x7e ? 0x7f : volume; }

int CStreamAudioManager::GetGlobalVolume() { return mGlobalVolume; }

void CStreamAudioManager::UpdateSoftwareChannel(ESoftwareChannel channel, float dt) {
  SSoftwareStream& stream = sStreams[channel];
  int volume = 0;
  switch (stream.mState) {
  case kPS_Loading: {
    const CAudioSoundEffect* const sound = stream.mSound->TryCache();
    if (sound != nullptr && sound->TryCacheDependencies()) {
      NAudioManager::SSoundParameters parameters;
      parameters.x74_ = 2;
      parameters.x78_ = 2;
      if (stream.mNextState == kPS_FadingIn) {
        parameters.x24_ = 1.f / 65535.f; // as good as nothing, but it plays
      } else {
        volume = stream.mVolume;
        parameters.x24_ = GetTargetVolume(volume, stream.mMusic);
      }
      stream.mHandle = sound->Play(parameters);
      if (stream.mHandle.IsValid()) {
        if (stream.mMusic) {
          stream.mHandle.MarkAsMusic();
        }
        stream.mState = stream.mNextState;
      } else {
        stream.mState = kPS_Stopped;
      }
    }
    break;
  }
  case kPS_FadingIn:
    stream.mFade += dt / stream.mFadeIn;
    if (stream.mFade >= 1.f) {
      stream.mFade = 1.f;
      stream.mState = kPS_Playing;
      volume = stream.mVolume;
    } else {
      volume = int(stream.mFade * float(stream.mVolume));
    }
    break;
  case kPS_Playing:
    if (stream.mHandle.IsPlaying()) {
      volume = stream.mVolume;
      break;
    }
    StopSoftwareNow(channel);
    [[fallthrough]];
  case kPS_Stopped: {
    SSoftwareStream& queued = sQueuedStreams[channel];
    if (queued.mState == kPS_Queued) {
      stream = SSoftwareStream(queued.mFile.data(), queued.mArea, *queued.mSound, queued.mVolume, queued.mFadeIn,
                               queued.mFadeOut, queued.mMusic);
      queued = SSoftwareStream();
    }
    return;
  }
  case kPS_FadingOut:
    stream.mFade -= dt / stream.mFadeOut;
    if (stream.mFade <= 0.f) {
      StopSoftwareNow(channel);
    } else {
      volume = int(stream.mFade * float(stream.mVolume));
    }
    break;
  case kPS_FadingToSilence:
    stream.mFade -= dt / stream.mFadeOut;
    if (stream.mFade <= 0.f) {
      stream.mFade = 0.f;
    } else {
      volume = int(stream.mFade * float(stream.mVolume));
    }
    break;
  default:
    volume = stream.mVolume;
    break;
  }
  if (stream.mHandle.IsValid()) {
    stream.mHandle.SetVolume(GetTargetVolume(volume, stream.mMusic));
  }
}

rstl::string CStreamAudioManager::GetSoftwareStream(ESoftwareChannel channel) {
  if (sStreams[channel].mState != kPS_Stopped) {
    return sStreams[channel].mFile;
  }
  return rstl::string(rstl::string::literal_t(), "");
}

void CStreamAudioManager::StopNonMusicAudio() {
  for (int i = 0; i < 2; ++i) {
    if (sQueuedStreams[i].mState != kPS_Stopped && !sQueuedStreams[i].mMusic) {
      sQueuedStreams[i] = SSoftwareStream();
    }
    if (sStreams[i].mState != kPS_Stopped && !sStreams[i].mMusic) {
      StopSoftwareAudio(ESoftwareChannel(i), sStreams[i].mFile);
    }
  }
}

bool CStreamAudioManager::IsAudioPlayingInChannel(ESoftwareChannel channel) {
  return sStreams[channel].mState != kPS_Stopped;
}

} // namespace NMP1AudioUtils
