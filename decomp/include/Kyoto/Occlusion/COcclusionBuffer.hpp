#pragma once

#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;

// A picture of what hides others. The library that draws it isn't in the game, so nothing is ever hidden.
class COcclusionBuffer {
public:
  COcclusionBuffer();
  COcclusionBuffer(COcclusionBuffer&& other);
  COcclusionBuffer(const COcclusionBuffer& other);
  ~COcclusionBuffer();
  COcclusionBuffer& operator=(COcclusionBuffer&& other);
  COcclusionBuffer& operator=(const COcclusionBuffer& other);

  const uchar* GetImplPtr() const;
  bool IsVisible(const CAABox& box) const;
  void Accumulate(const COcclusionBuffer& other);
  void Clear();
  void SetValid(bool valid);
  // Only when that many were put into it.
  void ResolveValidState(bool valid, uint count);
  bool IsValid() const;
  uchar* ImplPtr();
  bool BuildDepthBuffer(int& width, int& height, rstl::vector< float >& depths) const;

private:
  // The names are guesses.
  struct SState {
    bool mValid;
    uint mAccumulated;
  };

  rstl::single_ptr< uchar > mImpl; // stands for the library's buffer
  SState mState;
};
CHECK_SIZEOF(COcclusionBuffer, 0x10);
