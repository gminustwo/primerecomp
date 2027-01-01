#include "Kyoto/Math/CColorGradient.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CColorGradient::CColorGradient() : mCurves(4) {}

CColorGradient::CColorGradient(CInputStream& in) : mCurves(in) {}

void CColorGradient::AssignFromStream(CInputStream& in, rstl::owned_memory_arena_allocator* arena) {
  const int count = in.ReadInt32();
  mCurves.clear();
  for (int i = 0; i < count; ++i) {
    mCurves.emplace_back(in, arena);
  }
}

rstl::memory_description CColorGradient::CalculateAllocatedMemorySize(CInputStream& in) {
  const int count = in.ReadInt32();
  rstl::memory_description size;
  for (int i = 0; i < count; ++i) {
    size += CMayaSpline::CalculateAllocatedMemorySize(in);
  }
  return size;
}

CColor4f CColorGradient::EvaluateAt(float time) const {
  const float r = mCurves[0].EvaluateAt(time, nullptr);
  const float g = mCurves[1].EvaluateAt(time, nullptr);
  const float b = mCurves[2].EvaluateAt(time, nullptr);
  const float a = mCurves[3].EvaluateAt(time, nullptr);
  return CColor4f(r, g, b, a);
}

void CColorGradient::PutTo(COutputStream& out) const {
  out.WriteInt32(mCurves.size());
  for (const CMayaSpline& curve : mCurves) {
    curve.PutTo(out);
  }
}
