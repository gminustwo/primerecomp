#pragma once

#include "Kyoto/Graphics/NShaderCore.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// What shader files say of a shader for NVN. The fields' names are guesses.
namespace NShaderCore {

// The place of something in one stage of a shader.
struct SBinding_NVN {
  SBinding_NVN();
  SBinding_NVN(CInputStream& in);
  SBinding_NVN(ushort index);
  void PutTo(COutputStream& out) const;
  bool IsValid() const;

  ushort mIndex; // 0xffff: the stage doesn't use it
};
CHECK_SIZEOF(SBinding_NVN, 0x2);

enum EResType_NVN : int { kRT_Texture };

struct SResource_NVN {
  SResource_NVN(EResType_NVN type);
  SResource_NVN(CInputStream& in);
  void PutTo(COutputStream& out) const;

  EResType_NVN mType;
  SBinding_NVN mVertex;
  SBinding_NVN mFragment;
  SBinding_NVN mGeometry;
  SBinding_NVN mCompute;
};
CHECK_SIZEOF(SResource_NVN, 0xc);

struct SDebugData_NVN {
  SDebugData_NVN();
  void PutTo(COutputStream& out) const;

  SPerfData mStages[4];
};
CHECK_SIZEOF(SDebugData_NVN, 0x18);

// At the start of a shader's additional data. The offsets count from its end, those of the arrays
// from the start of the block that has them all.
struct SAdditionalDataHeader_NVN {
  SAdditionalDataHeader_NVN();
  void PutTo(COutputStream& out) const;

  uint x0_;
  SDataOffsetAndCount mConstantBuffers;
  SDataOffsetAndCount mInputs;
  SDataOffsetAndCount mShaderData; // for the shader itself
  SDataOffsetAndCount x1c_;
  SDataOffsetAndCount mArrays;
  SDataOffsetAndCount mVertexBuffers;
  SDataOffsetAndCount mFragmentBuffers;
  SDataOffsetAndCount mGeometryBuffers;
  SDataOffsetAndCount mComputeBuffers;
  SDataOffsetAndCount mUniforms;
  SDataOffsetAndCount mResources;
};
CHECK_SIZEOF(SAdditionalDataHeader_NVN, 0x5c);

} // namespace NShaderCore
