#include "Kyoto/Materials/NMaterialStartup.hpp"

namespace NMaterialStartup {

// The archive itself is game data and not in this source, and neither is get_startup_archive_compressed_buffer, which only
// returns where it is: a build has to take it from the player's own copy (0x1d0e7a4 in the program).
ulong get_startup_archive_buffer_compressed_size() { return 0x2a04; }

ulong get_startup_archive_buffer_uncompressed_size() { return 0x5557; }

} // namespace NMaterialStartup
