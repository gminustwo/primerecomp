#include "Kyoto/FileSystem/CFSEntry.hpp"

CFSEntry::CFSEntry(const ulong& handle) : mHandle(handle), mRefCount(0) {}

CFSEntry::~CFSEntry() {}

bool CFSEntry::Validate() { return Open() == NGameFile::kR_Success; }

void CFSEntry::Invalidate() { Close(); }
