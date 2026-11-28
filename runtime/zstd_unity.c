// zstd's decompressor (third_party/zstd: zstd 1.5.7's lib/common and lib/decompress, BSD) in one unit, for the .nup
// game packages' files (runtime/nup.c). The x86-64 assembly Huffman loop is left out (ZSTD_DISABLE_ASM, the Makefile):
// its C version is the same everywhere.
#include "../third_party/zstd/common/debug.c"
#include "../third_party/zstd/common/entropy_common.c"
#include "../third_party/zstd/common/error_private.c"
#include "../third_party/zstd/common/fse_decompress.c"
#include "../third_party/zstd/common/xxhash.c"
#include "../third_party/zstd/common/zstd_common.c"
#include "../third_party/zstd/decompress/huf_decompress.c"
#include "../third_party/zstd/decompress/zstd_ddict.c"
#include "../third_party/zstd/decompress/zstd_decompress.c"
#include "../third_party/zstd/decompress/zstd_decompress_block.c"
