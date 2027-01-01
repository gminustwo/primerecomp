#include "Kyoto/Occlusion/COcclusionBuffer.hpp"

COcclusionBuffer::COcclusionBuffer() : mImpl(NEW uchar(0)) {
  mState.mValid = false;
  mState.mAccumulated = 0;
}

COcclusionBuffer::COcclusionBuffer(COcclusionBuffer&& other) = default;

COcclusionBuffer::COcclusionBuffer(const COcclusionBuffer& other) : COcclusionBuffer() { *this = other; }

COcclusionBuffer::~COcclusionBuffer() {}

COcclusionBuffer& COcclusionBuffer::operator=(COcclusionBuffer&& other) = default;

COcclusionBuffer& COcclusionBuffer::operator=(const COcclusionBuffer& other) {
  *mImpl = *other.mImpl;
  mState.mValid = other.mState.mValid;
  mState.mAccumulated = other.mState.mAccumulated;
  return *this;
}

const uchar* COcclusionBuffer::GetImplPtr() const { return mImpl.get(); }

bool COcclusionBuffer::IsVisible(const CAABox& box) const { return true; }

void COcclusionBuffer::Accumulate(const COcclusionBuffer& other) {}

void COcclusionBuffer::Clear() {
  mState.mAccumulated = 0;
  mState.mValid = false;
}

void COcclusionBuffer::SetValid(bool valid) { mState.mValid = valid; }

void COcclusionBuffer::ResolveValidState(bool valid, uint count) {
  mState.mValid = valid && mState.mAccumulated == count;
}

bool COcclusionBuffer::IsValid() const { return mState.mValid; }

uchar* COcclusionBuffer::ImplPtr() { return mImpl.get(); }

bool COcclusionBuffer::BuildDepthBuffer(int& width, int& height, rstl::vector< float >& depths) const { return false; }
