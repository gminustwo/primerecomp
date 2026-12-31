#pragma once

#include "rstl/initializer_list.hpp"
#include "rstl/set.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// The names a shader's source is built with, each defined to nothing.
class CShaderDefines {
public:
  CShaderDefines();
  CShaderDefines(CInputStream& in);
  CShaderDefines(std::initializer_list< const char* > names);
  CShaderDefines(CShaderDefines&& other);
  CShaderDefines(const CShaderDefines& other);
  ~CShaderDefines();

  CShaderDefines& operator=(CShaderDefines&& other);
  CShaderDefines& operator=(const CShaderDefines& other);

  void PutTo(COutputStream& out) const;

  void AddDefine(const rstl::string& name);
  void Merge(const CShaderDefines& other);
  bool HasDefine(const rstl::string& name) const;

  rstl::string BuildSourceString() const;
  rstl::string BuildCommentString() const;
  rstl::string BuildSimpleString() const;
  rstl::vector< rstl::string > BuildStringVector() const;

  bool operator==(const CShaderDefines& other) const;

private:
  rstl::set< rstl::string > mNames;
  uint mTotalLength;
};
CHECK_SIZEOF(CShaderDefines, 0x28);
