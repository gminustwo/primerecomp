#pragma once

#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// One stage of a shader, as text or compiled. The names of the enumerators and fields are guesses.
class CShaderPart {
public:
  enum ESource { kSo_0, kSo_Archive };
  enum EState { kSt_Text, kSt_Compiled };

  CShaderPart(ESource source, const rstl::string& name, const rstl::string& text);
  CShaderPart(ESource source, EState state, const rstl::string& name,
              const rstl::rc_ptr< uchar >& data, uint size);
  CShaderPart(CInputStream& in);

  void PutTo(COutputStream& out) const;

  rstl::string GetAsString() const;

  inline EState GetState() const { return mState; }
  inline const rstl::string& GetName() const { return mName; }
  inline uint GetSize() const { return mSize; }
  inline const rstl::rc_ptr< uchar >& GetData() const { return mData; }

private:
  ESource mSource;
  EState mState;
  rstl::string mName;
  uint mSize;
  rstl::rc_ptr< uchar > mData;
};
CHECK_SIZEOF(CShaderPart, 0x38);
