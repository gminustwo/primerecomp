#pragma once

#include "types.h"

// The materials that are part of the program.
namespace NMaterialStartup {

const uchar* get_startup_archive_compressed_buffer();
ulong get_startup_archive_buffer_compressed_size();
ulong get_startup_archive_buffer_uncompressed_size();

} // namespace NMaterialStartup
