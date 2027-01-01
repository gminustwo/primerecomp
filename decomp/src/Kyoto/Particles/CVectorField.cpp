#include "Kyoto/Particles/CVectorField.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Particles/NVectorFieldFormat.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "Simd.hpp"

CVectorField::CVectorField(CInputStream& in)
: mSize(in), mCellsPerUnit(1.f, 1.f, 1.f), mRowStep(0), mBounds(in), mVectors(in) {
  const CVector3f& min = mBounds.GetMinPoint();
  const CVector3f& max = mBounds.GetMaxPoint();
  mRowStep = mSize.GetZ() * mSize.GetX();
  mCellsPerUnit = CVector3f(float(mSize.GetX() - 1) / (max.GetX() - min.GetX()),
                            float(mSize.GetY() - 1) / (max.GetY() - min.GetY()),
                            float(mSize.GetZ() - 1) / (max.GetZ() - min.GetZ()));
}

static inline float32x4_t LoadVector(const CVector3f& v) {
  float32x4_t out = vdupq_n_f32(0.f);
  out = vsetq_lane_f32(v.GetX(), out, 0);
  out = vsetq_lane_f32(v.GetY(), out, 1);
  return vsetq_lane_f32(v.GetZ(), out, 2);
}

static inline float32x4_t LerpVectors(float32x4_t a, float32x4_t b, float t) {
  return vfmaq_n_f32(vmulxq_f32(a, vdupq_n_f32(1.f - t)), b, t);
}

void CVectorField::ComputeFieldVector(const CVector3f& position, CVector3f& out) const {
  CVector3i cell;
  CVector3f t;
  GetCellData(position, cell, t);
  const int x = cell.GetX();
  const int nextX = (x + 1) % mSize.GetX();
  const int y = mRowStep * cell.GetY();
  const int nextY = mRowStep * ((cell.GetY() + 1) % mSize.GetY());
  const int z = mSize.GetX() * cell.GetZ();
  const int nextZ = mSize.GetX() * ((cell.GetZ() + 1) % mSize.GetZ());
  const float32x4_t v000 = LoadVector(mVectors[y + x + z]);
  const float32x4_t v100 = LoadVector(mVectors[y + nextX + z]);
  const float32x4_t v001 = LoadVector(mVectors[y + x + nextZ]);
  const float32x4_t v101 = LoadVector(mVectors[y + nextX + nextZ]);
  const float32x4_t v010 = LoadVector(mVectors[nextY + x + z]);
  const float32x4_t v110 = LoadVector(mVectors[nextY + nextX + z]);
  const float32x4_t v011 = LoadVector(mVectors[nextY + x + nextZ]);
  const float32x4_t v111 = LoadVector(mVectors[nextY + nextX + nextZ]);
  const float32x4_t atX = LerpVectors(LerpVectors(v000, v010, t.GetY()),
                                      LerpVectors(v001, v011, t.GetY()), t.GetZ());
  const float32x4_t atNextX = LerpVectors(LerpVectors(v100, v110, t.GetY()),
                                          LerpVectors(v101, v111, t.GetY()), t.GetZ());
  const float32x4_t result = LerpVectors(atX, atNextX, t.GetX());
  out.SetX(vgetq_lane_f32(result, 0));
  out.SetY(vgetq_lane_f32(result, 1));
  out.SetZ(vgetq_lane_f32(result, 2));
}

static inline int AddIfNegative(int v, int size) { return (size & (v >> 31)) + v; }

void CVectorField::GetCellData(const CVector3f& position, CVector3i& cell,
                               CVector3f& fraction) const {
  const CVector3f place = CVector3f::ByElementMultiply(position, mCellsPerUnit);
  const CVector3i wrapped = CVector3i::FromXYZ(int(__builtin_floorf(place.GetX())) % mSize.GetX(),
                                               int(__builtin_floorf(place.GetY())) % mSize.GetY(),
                                               int(__builtin_floorf(place.GetZ())) % mSize.GetZ());
  cell = CVector3i::FromXYZ(AddIfNegative(wrapped.GetX(), mSize.GetX()),
                            AddIfNegative(wrapped.GetY(), mSize.GetY()),
                            AddIfNegative(wrapped.GetZ(), mSize.GetZ()));
  fraction = CVector3f(place.GetX() - __builtin_floorf(place.GetX()),
                       place.GetY() - __builtin_floorf(place.GetY()),
                       place.GetZ() - __builtin_floorf(place.GetZ()));
}

void CVectorField::PutTo(COutputStream& out) const {
  mSize.PutTo(out);
  mBounds.PutTo(out);
  mVectors.PutTo(out);
}

const CFactoryFnReturn FVectorFieldFactory(const CObjectTag&, const rstl::auto_ptr< uchar >& data, int size,
                                           IObjectStore*) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CVectorField* const field = NEW CVectorField(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CVectorField >(field));
}

SFactoryDefinition get_vector_field_factory() {
  SFactoryDefinition definition;
  definition.mFactory = &FVectorFieldFactory;
  definition.x8_ = 0;
  definition.mType = 'VECF';
  return definition;
}
