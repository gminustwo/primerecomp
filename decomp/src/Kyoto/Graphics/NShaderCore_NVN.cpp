#include "Kyoto/Graphics/NShaderCore_NVN.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NShaderCore {

SBinding_NVN::SBinding_NVN() : mIndex(0xffff) {}

SBinding_NVN::SBinding_NVN(CInputStream& in) : mIndex(in.ReadUint16()) {}

SBinding_NVN::SBinding_NVN(ushort index) : mIndex(index) {}

void SBinding_NVN::PutTo(COutputStream& out) const { out.WriteUint16(mIndex); }

bool SBinding_NVN::IsValid() const { return mIndex != 0xffff; }

SResource_NVN::SResource_NVN(EResType_NVN type) : mType(type) {}

SResource_NVN::SResource_NVN(CInputStream& in) {
  mType = EResType_NVN(in.ReadUint32());
  mVertex = SBinding_NVN(in);
  mFragment = SBinding_NVN(in);
  mGeometry = SBinding_NVN(in);
  mCompute = SBinding_NVN(in);
}

void SResource_NVN::PutTo(COutputStream& out) const {
  out.WriteUint32(uint(mType));
  mVertex.PutTo(out);
  mFragment.PutTo(out);
  mGeometry.PutTo(out);
  mCompute.PutTo(out);
}

SDebugData_NVN::SDebugData_NVN() {}

void SDebugData_NVN::PutTo(COutputStream& out) const {
  mStages[0].PutTo(out);
  mStages[1].PutTo(out);
  mStages[2].PutTo(out);
  mStages[3].PutTo(out);
}

SAdditionalDataHeader_NVN::SAdditionalDataHeader_NVN() : x0_(0) {}

void SAdditionalDataHeader_NVN::PutTo(COutputStream& out) const {
  out.WriteUint32(x0_);
  mConstantBuffers.PutTo(out);
  mInputs.PutTo(out);
  mShaderData.PutTo(out);
  x1c_.PutTo(out);
  mArrays.PutTo(out);
  mVertexBuffers.PutTo(out);
  mFragmentBuffers.PutTo(out);
  mGeometryBuffers.PutTo(out);
  mComputeBuffers.PutTo(out);
  mUniforms.PutTo(out);
  mResources.PutTo(out);
}

} // namespace NShaderCore
