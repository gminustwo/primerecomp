#pragma once

#include "rstl/string.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Reads a text line by line.
class CTextInStream {
public:
  // len is where the text ends, counted in bytes the stream has read.
  CTextInStream(CInputStream& in, int len);

  // The next line without its line break; empty past the end. A 0 ends the text too.
  rstl::string GetNextLine();
  inline bool IsEOF() const { return mEnd; }

private:
  int mLen;
  bool mEnd;
  CInputStream* mStream;

  friend struct STextInStreamLayout;
};

struct STextInStreamLayout {
  CHECK_OFFSETOF(CTextInStream, mEnd, 0x4);
  CHECK_OFFSETOF(CTextInStream, mStream, 0x8);
};
CHECK_SIZEOF(CTextInStream, 0x10);

class CTextOutStream {
public:
  CTextOutStream(COutputStream& out);

  void WriteString(const rstl::string& str);
  void WriteString(const char* format, ...);

private:
  COutputStream& mStream;
};
CHECK_SIZEOF(CTextOutStream, 0x8);
