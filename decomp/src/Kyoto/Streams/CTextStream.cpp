#include "Kyoto/Streams/CTextStream.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

extern "C" int vsnprintf(char* dest, size_t len, const char* format, __builtin_va_list args);

CTextInStream::CTextInStream(CInputStream& in, int len)
: mLen(len), mEnd(len == 0), mStream(&in) {}

rstl::string CTextInStream::GetNextLine() {
  rstl::string line;
  char buf[128];
  uint count = 0;
  while (!mEnd) {
    const char c = mStream->ReadInt8();
    if (c == '\0') {
      mEnd = true;
      break;
    }
    if (mStream->GetReadPosition() == uint(mLen)) {
      mEnd = true;
    }
    if (c == '\n') {
      break;
    }
    if (count == sizeof(buf)) {
      line.append(buf, sizeof(buf));
      count = 0;
    }
    buf[count++] = c;
  }
  if (count != 0) {
    line.append(buf, count);
  }
  return line;
}

CTextOutStream::CTextOutStream(COutputStream& out) : mStream(out) {}

void CTextOutStream::WriteString(const rstl::string& str) {
  mStream.Put(str.data(), str.length());
}

void CTextOutStream::WriteString(const char* format, ...) {
  char buf[0x400];
  __builtin_va_list args;
  __builtin_va_start(args, format);
  vsnprintf(buf, sizeof(buf), format, args);
  __builtin_va_end(args);
  WriteString(rstl::string(buf));
}
