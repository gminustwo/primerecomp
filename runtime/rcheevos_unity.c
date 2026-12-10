// rcheevos' server API (third_party/rcheevos: RetroAchievements' own library, MIT) in one unit, for
// runtime/retroach.c: the requests to retroachievements.org and the reading of its replies. Only that layer: the
// runtime that evaluates a set's conditions against a console's memory isn't used (PrimeRecomp earns its achievements
// itself, runtime/hle/achievements.c), save the two helpers its leaderboard replies are read with.
#include "../third_party/rcheevos/src/api/rc_api_common.c"
#include "../third_party/rcheevos/src/api/rc_api_runtime.c"
#include "../third_party/rcheevos/src/api/rc_api_user.c"
#include "../third_party/rcheevos/src/runtime/rc_format.c"
#include "../third_party/rcheevos/src/runtime/rc_typed_value.c"
#include "../third_party/rcheevos/src/util/md5.c"
#include "../third_party/rcheevos/src/util/rc_compat.c"
#include "../third_party/rcheevos/src/util/rc_util.c"
