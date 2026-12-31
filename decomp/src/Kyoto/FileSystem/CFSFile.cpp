#include "Kyoto/FileSystem/CFSFile.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/FileSystem/CFSBuffer.hpp"
#include "Kyoto/FileSystem/NFSPlatform.hpp"
#include "Kyoto/FileSystem/NFSUtility.hpp"
#include "rstl/algorithm.hpp"

CFSFile::CFSFile(const ulong& handle) : CFSEntry(handle) {}

CFSFileWritable::CFSFileWritable(const ulong& handle) : CFSFile(handle), mState(kS_New) {}

NGameFile::EResult CFSFileWritable::Open() {
  bool exists = false;
  NGameFile::EResult result = NFSPlatform::get_path_exists(&exists, GetPath());
  if (result != NGameFile::kR_Success) {
    return result;
  }
  if (!exists) {
    result = NFSPlatform::create_entry_recursively(GetPath(), NGameFile::kET_File);
    if (result != NGameFile::kR_Success) {
      return result;
    }
  }
  return NGameFile::kR_Success;
}

void CFSFileWritable::Close() { SetClosed(); }

NGameFile::EResult CFSFileWritable::SetClosed() {
  if (mState != kS_Closed) {
    NFSPlatform::close_file(GetSystemHandle());
    mState = kS_Closed;
  }
  return NGameFile::kR_Success;
}

NGameFile::EResult CFSFileWritable::Read(ulong* readLen, ulong offset, void* dest, ulong len) {
  NGameFile::EResult result = SetReading();
  if (result != NGameFile::kR_Success) {
    return result;
  }
  result = NFSPlatform::read_file(readLen, GetSystemHandle(), offset, dest, len);
  if (result != NGameFile::kR_Success) {
    return result;
  }
  return *readLen < len ? NGameFile::kR_EndOfFile : NGameFile::kR_Success;
}

NGameFile::EResult CFSFileWritable::SetReading() {
  switch (mState) {
  case kS_Reading:
    return NGameFile::kR_Success;
  case kS_Writing:
    SetClosed();
    break;
  default:
    break;
  }
  void* handle = GetSystemHandle();
  NGameFile::EResult result = NFSPlatform::open_file(handle, GetPath(), NGameFile::kFM_Read);
  if (result != NGameFile::kR_Success) {
    return result;
  }
  mState = kS_Reading;
  return NGameFile::kR_Success;
}

NGameFile::EResult CFSFileWritable::Write(ulong offset, const void* src, ulong len) {
  NGameFile::EResult result = SetWriting();
  if (result != NGameFile::kR_Success) {
    return result;
  }
  return NFSPlatform::write_file(GetSystemHandle(), offset, src, len);
}

NGameFile::EResult CFSFileWritable::SetWriting() {
  NGameFile::EFileMode mode = NGameFile::kFM_ReadWrite;
  switch (mState) {
  case kS_New:
    mode = NGameFile::kFM_Write;
    break;
  case kS_Reading:
    SetClosed();
    break;
  case kS_Writing:
    return NGameFile::kR_Success;
  default:
    break;
  }
  void* handle = GetSystemHandle();
  NGameFile::EResult result = NFSPlatform::open_file(handle, GetPath(), mode);
  if (result != NGameFile::kR_Success) {
    return result;
  }
  mState = kS_Writing;
  return NGameFile::kR_Success;
}

NGameFile::EResult CFSFileWritable::Flush() {
  NGameFile::EResult result = SetWriting();
  if (result != NGameFile::kR_Success) {
    return result;
  }
  return NFSPlatform::flush_file(GetSystemHandle());
}

NGameFile::EResult CFSFileWritable::SetSize(ulong size) {
  NGameFile::EResult result = SetWriting();
  if (result != NGameFile::kR_Success) {
    return result;
  }
  return NFSPlatform::set_file_size(GetSystemHandle(), size);
}

NGameFile::EResult CFSFileWritable::GetSize(ulong* size) {
  NGameFile::EResult result = SetReading();
  if (result != NGameFile::kR_Success) {
    return result;
  }
  return NFSPlatform::get_file_size(size, GetSystemHandle());
}

CFSFileReadOnly::CFSFileReadOnly(const ulong& handle) : CFSFile(handle), mSize(0) {}

NGameFile::EResult CFSFileReadOnly::Open() {
  void* handle = GetSystemHandle();
  NGameFile::EResult result = NFSPlatform::open_file(handle, GetPath(), NGameFile::kFM_Read);
  if (result != NGameFile::kR_Success) {
    return result;
  }
  return NFSPlatform::get_file_size(&mSize, GetSystemHandle());
}

void CFSFileReadOnly::Close() { NFSPlatform::close_file(GetSystemHandle()); }

// Other builds name the path in messages.
static NGameFile::EResult ReadChunk(ulong* readLen, void* systemHandle, const rstl::string&,
                                    const ulong& handle, ulong offset, void* dest, ulong len) {
  ulong chunk = NFSUtility::get_read_chunk(handle);
  return NFSPlatform::read_file(readLen, systemHandle, offset, dest,
                                chunk == 0 ? len : rstl::min_val(chunk, len));
}

// What fits in the buffer fills it from offset on, so that the reads after this one find it there.
static NGameFile::EResult ReadThrough(ulong* readLen, void* systemHandle, const rstl::string& path,
                                      const ulong& handle, ulong offset, void* dest, ulong len,
                                      CFSBuffer& buffer) {
  if (buffer.GetSize() <= len) {
    return ReadChunk(readLen, systemHandle, path, handle, offset, dest, len);
  }
  ulong filled = 0;
  void* memory = buffer.Invalidate();
  NGameFile::EResult result =
      NFSPlatform::read_file(&filled, systemHandle, offset, memory, buffer.GetSize());
  if (result != NGameFile::kR_Success) {
    return result;
  }
  buffer.Validate(handle, offset, filled);
  buffer.CalcIntersection(handle, offset, len);
  ulong start = 0;
  ulong size = 0;
  if (!buffer.GetIntersectionRange(start, size)) {
    return NGameFile::kR_Success;
  }
  const void* src = buffer.GetIntersectionMemory();
  if (src == nullptr) {
    return NGameFile::kR_EndOfFile;
  }
  CBasics::FastMemCopy(dest, src, uint(size));
  *readLen = size;
  return NGameFile::kR_Success;
}

NGameFile::EResult CFSFileReadOnly::Read(ulong* readLen, ulong offset, void* dest, ulong len) {
  ulong done = 0;
  NGameFile::EResult result;
  if (CFSBuffer* buffer = NFSUtility::acquire_read_buffer(ulong(mHandle), offset, len)) {
    ulong start = 0;
    ulong size = 0;
    if (buffer->GetIntersectionRange(start, size)) {
      // The middle comes from the buffer; what is before and after it is read.
      const ulong begin = reinterpret_cast< ulong >(dest);
      const ulong end = begin + len;
      const ulong from = begin + start - offset;
      const ulong to = from + size;
      ulong read = 0;
      if (const void* src = buffer->GetIntersectionMemory()) {
        CBasics::FastMemCopy(reinterpret_cast< void* >(from), src, uint(size));
        read = size;
        result = NGameFile::kR_Success;
      } else {
        result = NGameFile::kR_EndOfFile;
      }
      done += read;
      if (from > begin) {
        read = 0;
        void* handle = GetSystemHandle();
        result = ReadThrough(&read, handle, GetPath(), ulong(mHandle), offset, dest, from - begin,
                             *buffer);
        done += read;
      }
      if (to < end) {
        read = 0;
        const ulong next = start + size;
        void* handle = GetSystemHandle();
        result = ReadThrough(&read, handle, GetPath(), ulong(mHandle), next,
                             reinterpret_cast< void* >(to), end - to, *buffer);
        done += read;
      }
    } else {
      void* handle = GetSystemHandle();
      result = ReadThrough(&done, handle, GetPath(), ulong(mHandle), offset, dest, len, *buffer);
    }
    NFSUtility::release_read_buffer(buffer);
  } else {
    void* handle = GetSystemHandle();
    result = ReadChunk(&done, handle, GetPath(), ulong(mHandle), offset, dest, len);
  }
  if (result == NGameFile::kR_Success) {
    if (done < len) {
      result = NGameFile::kR_EndOfFile;
    }
    if (readLen != nullptr) {
      *readLen = done;
    }
  }
  return result;
}

NGameFile::EResult CFSFileReadOnly::Write(ulong, const void*, ulong) {
  return NGameFile::kR_OutOfRange;
}

NGameFile::EResult CFSFileReadOnly::Flush() { return NGameFile::kR_OutOfRange; }

NGameFile::EResult CFSFileReadOnly::SetSize(ulong) { return NGameFile::kR_OutOfRange; }

NGameFile::EResult CFSFileReadOnly::GetSize(ulong* size) {
  *size = mSize;
  return NGameFile::kR_Success;
}
