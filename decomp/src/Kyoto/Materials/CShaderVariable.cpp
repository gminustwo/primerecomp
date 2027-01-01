#include "Kyoto/Materials/CShaderVariable.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CShaderVariable::CShaderVariable() : mValue(-1) {}

CShaderVariable::CShaderVariable(EType type, ushort index) : mValue(short((type & 1) | index << 1)) {}

CShaderVariable::CShaderVariable(CInputStream& in) : mValue(short(in.ReadUint16())) {}

void CShaderVariable::PutTo(COutputStream& out) const { out.WriteUint16(ushort(mValue)); }
