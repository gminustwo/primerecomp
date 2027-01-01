#include "Kyoto/Materials/CShaderDefines.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CShaderDefines::CShaderDefines() : mTotalLength(0) {}

CShaderDefines::CShaderDefines(CInputStream& in) {
  mNames.insert(in);
  mTotalLength = in.ReadUint32();
}

CShaderDefines::CShaderDefines(std::initializer_list< const char* > names) : mTotalLength(0) {
  for (const char* name : names) {
    AddDefine(rstl::string(name));
  }
}

void CShaderDefines::AddDefine(const rstl::string& name) {
  if (mNames.insert(name).second) {
    mTotalLength += uint(name.length());
  }
}

CShaderDefines::CShaderDefines(CShaderDefines&& other)
: mNames(rstl::move(other.mNames)), mTotalLength(other.mTotalLength) {}

CShaderDefines::CShaderDefines(const CShaderDefines& other)
: mNames(other.mNames), mTotalLength(other.mTotalLength) {}

CShaderDefines& CShaderDefines::operator=(CShaderDefines&& other) {
  mNames = rstl::move(other.mNames);
  mTotalLength = other.mTotalLength;
  return *this;
}

CShaderDefines& CShaderDefines::operator=(const CShaderDefines& other) {
  mNames = other.mNames;
  mTotalLength = other.mTotalLength;
  return *this;
}

CShaderDefines::~CShaderDefines() {}

void CShaderDefines::PutTo(COutputStream& out) const {
  mNames.PutTo(out);
  out.WriteUint32(mTotalLength);
}

void CShaderDefines::Merge(const CShaderDefines& other) {
  for (const rstl::string& name : other.mNames) {
    AddDefine(name);
  }
}

bool CShaderDefines::HasDefine(const rstl::string& name) const {
  return mNames.find(name) != mNames.end();
}

rstl::string CShaderDefines::BuildSourceString() const {
  rstl::string result;
  result.reserve(ulong(long(mNames.size())) * 10 + mTotalLength);
  for (const rstl::string& name : mNames) {
    result += "#define ";
    result += name;
    result += "\r\n";
  }
  return result;
}

rstl::string CShaderDefines::BuildCommentString() const {
  rstl::string result;
  result.reserve(ulong(long(mNames.size())) + mTotalLength + 22);
  result += "// defined symbols: ";
  for (const rstl::string& name : mNames) {
    result += name;
    result += " ";
  }
  result += "\n";
  return result;
}

rstl::string CShaderDefines::BuildSimpleString() const {
  rstl::string result;
  result.reserve(uint(mNames.size()) + mTotalLength);
  for (const rstl::string& name : mNames) {
    result += name;
    result += " ";
  }
  return result;
}

rstl::vector< rstl::string > CShaderDefines::BuildStringVector() const {
  rstl::vector< rstl::string > result;
  result.reserve(ulong(long(mNames.size())));
  ulong count = 0;
  for (rstl::set< rstl::string >::const_iterator it = mNames.begin(); it != mNames.end(); ++it) {
    ++count;
  }
  result.insert_into(result.begin(), count, mNames.begin());
  return result;
}

bool CShaderDefines::operator==(const CShaderDefines& other) const {
  return mNames.size() == other.mNames.size() &&
         rstl::mismatch(mNames.begin(), mNames.end(), other.mNames.begin()).first == mNames.end();
}
