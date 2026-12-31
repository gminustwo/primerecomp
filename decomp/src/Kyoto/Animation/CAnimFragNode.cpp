#include "Kyoto/Animation/CAnimFragNode.hpp"

#include "Kyoto/Animation/CAnimCompStreamObj.hpp"
#include "Kyoto/Animation/CAnimFragMem.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimGridInst.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

// Everything without a name in the game is named by guess here.

typedef void (*FAnimFragCopy)(CAnimFragData& to, const CAnimFragData& from);

// Takes the highest bit out.
static inline uint NextBit(uint& bits) {
  const uint bit = 31 - __builtin_clz(bits);
  bits &= ~(1u << bit);
  return bit;
}

template < typename T >
static inline T* Values(CAnimFragData& data) {
  return static_cast< T* >(data.GetData());
}

template < typename T >
static inline const T* Values(const CAnimFragData& data) {
  return static_cast< const T* >(data.GetData());
}

// Which values are there comes behind the values.
template < typename T >
static inline uint ValueMask(const CAnimFragData& data, uint count) {
  return *reinterpret_cast< const uint* >(Values< T >(data) + count);
}

static inline CQuaternion Multiply(const CQuaternion& a, const CQuaternion& b) {
  return CQuaternion(a.GetScalar() * b.GetScalar() - (a.AxisX() * b.AxisX() + a.AxisY() * b.AxisY() + a.AxisZ() * b.AxisZ()),
                     a.AxisX() * b.GetScalar() + a.GetScalar() * b.AxisX() + a.AxisY() * b.AxisZ() - a.AxisZ() * b.AxisY(),
                     a.AxisY() * b.GetScalar() + a.GetScalar() * b.AxisY() + a.AxisZ() * b.AxisX() - a.AxisX() * b.AxisZ(),
                     a.AxisX() * b.AxisY() + (a.AxisZ() * b.GetScalar() + a.GetScalar() * b.AxisZ()) - a.AxisY() * b.AxisX());
}

static void CopyStates(CAnimFragData& to, const CAnimFragData& from) {
  uint* const bits = Values< uint >(to);
  *bits = (*bits & ~from.GetMask()) | (from.GetMask() & *Values< uint >(from));
}

static void CopyFloats(CAnimFragData& to, const CAnimFragData& from) {
  for (uint bits = from.GetMask(); bits != 0;) {
    const uint i = NextBit(bits);
    Values< float >(to)[i] = Values< float >(from)[i];
  }
}

static void CopyCoords(CAnimFragData& to, const CAnimFragData& from) {
  for (uint bits = from.GetMask(); bits != 0;) {
    const uint i = NextBit(bits);
    Values< CCoords >(to)[i] = Values< CCoords >(from)[i];
  }
}

static const FAnimFragCopy sCopy[5] = {CopyStates, CopyFloats, CopyCoords, nullptr, CopyCoords};

static void BlendStates(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  *Values< uint >(to) = *Values< uint >(blend < 0.5f ? a : b);
}

static void BlendFloats(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  for (uint i = 0; i < to.GetCount(); ++i) {
    Values< float >(to)[i] = (1.f - blend) * Values< float >(a)[i] + Values< float >(b)[i] * blend;
  }
}

static inline CVector3f Mix(const CVector3f& a, const CVector3f& b, float blend) {
  return a * (1.f - blend) + b * blend;
}

static inline void Mix(CCoords& to, const CCoords& a, const CCoords& b, float blend) {
  to.mScale = Mix(a.mScale, b.mScale, blend);
  to.mTranslation = Mix(a.mTranslation, b.mTranslation, blend);
  to.mRotation = CQuaternion::Slerp(a.mRotation, b.mRotation, blend);
}

static void BlendCoords(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  for (uint i = 0; i < to.GetCount(); ++i) {
    Mix(Values< CCoords >(to)[i], Values< CCoords >(a)[i], Values< CCoords >(b)[i], blend);
  }
}

static void BlendCoordsNoScale(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  for (uint i = 0; i < to.GetCount(); ++i) {
    CCoordsNoScale& out = Values< CCoordsNoScale >(to)[i];
    const CCoordsNoScale& x = Values< CCoordsNoScale >(a)[i];
    const CCoordsNoScale& y = Values< CCoordsNoScale >(b)[i];
    out.Translation() = Mix(x.GetTranslation(), y.GetTranslation(), blend);
    out.Rotation() = CQuaternion::Slerp(x.GetRotation(), y.GetRotation(), blend);
  }
}

static void BlendStateLists(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  const int count = b.GetSize() / 4;
  for (int i = 0; i < count; ++i) {
    Values< uint >(to)[i] = Values< uint >(a)[i] | Values< uint >(b)[i];
  }
}

static const FAnimFragBlend sBlend[7] = {BlendStates, BlendFloats,        nullptr, BlendCoords,
                                         BlendCoordsNoScale, BlendStateLists, nullptr};

static void MaskedBlendStates(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  const uint maskA = Values< uint >(a)[1];
  const uint maskB = Values< uint >(b)[1];
  const uint x = maskA & *Values< uint >(a);
  const uint y = maskB & *Values< uint >(b);
  const uint first = blend >= 0.5f ? y : x; // wins where both have one
  const uint second = blend >= 0.5f ? x : y;
  uint* const bits = Values< uint >(to);
  *bits = (*bits & ~(maskB | maskA)) | first | (second & ~(maskB & maskA));
}

static void MaskedBlendFloats(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  const float* const x = Values< float >(a);
  const float* const y = Values< float >(b);
  const uint maskA = ValueMask< float >(a, to.GetCount());
  const uint maskB = ValueMask< float >(b, to.GetCount());
  for (uint bits = maskB | maskA; bits != 0;) {
    const uint i = NextBit(bits);
    const float* const from = (maskA >> i & 1) != 0 ? x : y;
    const float* const other = (maskB >> i & 1) != 0 ? y : x;
    Values< float >(to)[i] = (1.f - blend) * from[i] + other[i] * blend;
  }
}

static void MaskedBlendCoords(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  const CCoords* const x = Values< CCoords >(a);
  const CCoords* const y = Values< CCoords >(b);
  const uint maskA = ValueMask< CCoords >(a, to.GetCount());
  const uint maskB = ValueMask< CCoords >(b, to.GetCount());
  for (uint bits = maskB | maskA; bits != 0;) {
    const uint i = NextBit(bits);
    CCoords& out = Values< CCoords >(to)[i];
    if ((maskA & maskB & 1u << i) != 0) {
      Mix(out, x[i], y[i], blend);
    } else {
      out = ((maskB >> i & 1) != 0 ? y : x)[i];
    }
  }
}

static const FAnimFragBlend sMaskedBlend[5] = {MaskedBlendStates, MaskedBlendFloats, MaskedBlendCoords, nullptr,
                                               MaskedBlendCoords};

static void AddStates(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  uint bits = *Values< uint >(a);
  if (blend >= 0.5f) {
    bits ^= *Values< uint >(b);
  }
  *Values< uint >(to) = bits;
}

static void AddFloats(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  for (uint i = 0; i < to.GetCount(); ++i) {
    Values< float >(to)[i] = Values< float >(a)[i] + Values< float >(b)[i] * blend;
  }
}

// A part of what the second one does, on top of the first one.
static inline void AddPart(CCoords& to, const CCoords& a, const CCoords& b, float blend) {
  const float rest = 1.f - blend;
  to.mTranslation = b.mTranslation * blend + a.mTranslation;
  to.mScale.SetX(a.mScale.GetX() * (rest + b.mScale.GetX() * blend));
  to.mScale.SetY(a.mScale.GetY() * (rest + b.mScale.GetY() * blend));
  to.mScale.SetZ(a.mScale.GetZ() * (rest + b.mScale.GetZ() * blend));
  const float w = rest + b.mRotation.GetScalar() * blend;
  const float x = b.mRotation.AxisX() * blend;
  const float y = b.mRotation.AxisY() * blend;
  const float z = b.mRotation.AxisZ() * blend;
  const float scale = CMath::InvSqrtF(w * w + x * x + y * y + z * z);
  to.mRotation = Multiply(a.mRotation, CQuaternion(w * scale, x * scale, y * scale, z * scale));
}

static void AddCoords(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  if (blend == 1.f) {
    for (uint i = 0; i < to.GetCount(); ++i) {
      CCoords& out = Values< CCoords >(to)[i];
      const CCoords& x = Values< CCoords >(a)[i];
      const CCoords& y = Values< CCoords >(b)[i];
      out.mScale = CVector3f::ByElementMultiply(x.mScale, y.mScale);
      out.mTranslation = x.mTranslation + y.mTranslation;
      out.mRotation = Multiply(x.mRotation, y.mRotation);
    }
  } else {
    for (uint i = 0; i < to.GetCount(); ++i) {
      AddPart(Values< CCoords >(to)[i], Values< CCoords >(a)[i], Values< CCoords >(b)[i], blend);
    }
  }
}

static const FAnimFragBlend sAdd[6] = {AddStates, AddFloats, nullptr, AddCoords, nullptr, nullptr};

static void MaskedAddStates(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  const uint maskA = Values< uint >(a)[1];
  const uint maskB = Values< uint >(b)[1];
  const uint x = maskA & *Values< uint >(a);
  uint* const bits = Values< uint >(to);
  // Below half, what both of them have is lost.
  uint result = (*bits & ~(maskB | maskA)) | (x & ~(maskB & maskA));
  if (!(blend < 0.5f)) {
    result |= ((*Values< uint >(b) & maskB) ^ x) & maskB & maskA;
  }
  *bits = result;
}

static void MaskedAddFloats(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  const float* const x = Values< float >(a);
  const float* const y = Values< float >(b);
  const uint maskA = ValueMask< float >(a, to.GetCount());
  const uint maskB = ValueMask< float >(b, to.GetCount());
  for (uint bits = maskB | maskA; bits != 0;) {
    const uint i = NextBit(bits);
    const float* const from = (maskA >> i & 1) != 0 ? x : y;
    const float* const other = (maskB >> i & 1) != 0 ? y : x;
    Values< float >(to)[i] = from[i] + other[i] * blend;
  }
}

static void MaskedAddCoords(CAnimFragData& to, const CAnimFragData& a, const CAnimFragData& b, float blend) {
  const CCoords* const x = Values< CCoords >(a);
  const CCoords* const y = Values< CCoords >(b);
  const uint maskA = ValueMask< CCoords >(a, to.GetCount());
  const uint maskB = ValueMask< CCoords >(b, to.GetCount());
  for (uint bits = maskB | maskA; bits != 0;) {
    const uint i = NextBit(bits);
    CCoords& out = Values< CCoords >(to)[i];
    if ((1u << i & maskA & maskB) != 0) {
      AddPart(out, x[i], y[i], blend);
    } else if ((1u << i & maskA) != 0) {
      out = x[i];
    }
  }
}

static const FAnimFragBlend sMaskedAdd[3] = {MaskedAddStates, MaskedAddFloats, MaskedAddCoords};

static inline uint DoBlend(uint frags, uint masked, CAnimFragData** to, CAnimFragData** from, CAnimFragData** other,
                           float blend, const FAnimFragBlend* functions, const FAnimFragBlend* maskedFunctions) {
  uint bits = frags & ~masked;
  do {
    while (bits != 0) {
      const uint i = NextBit(bits);
      functions[to[i]->GetKind()](*to[i], *from[i], *other[i], blend);
    }
    bits = masked & frags;
    masked = 0;
    functions = maskedFunctions;
  } while (bits != 0);
  return frags;
}

CAnimFragNodeData::~CAnimFragNodeData() {}

CAnimFragNodeData* CAnimFragNodeData::New(CAnimFragMem& mem, CGraphNode* node, uint frags, CAnimFragData** data) {
  CAnimFragNodeData* const result =
      new (mem.Alloc(sizeof(CAnimFragNodeData))) CAnimFragNodeData(node, frags, data);
  result->mSolve = Solve;
  result->mSetup = SetupData;
  return result;
}

uint CAnimFragNodeData::SetupData(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done,
                                  CAnimFragData** to) {
  node->SetFrags(node->GetFrags() & ~done);
  if (to != nullptr) {
    for (uint bits = node->GetFrags(); bits != 0;) {
      const uint i = NextBit(bits);
      to[i] = node->GetData()[i];
    }
  }
  return node->GetFrags();
}

uint CAnimFragNodeData::Solve(CAnimFragNodeBase* node, uint done, uint masked) {
  const uint frags = node->GetFrags() & ~done;
  for (uint bits = frags & masked; bits != 0;) {
    CAnimFragData* const data = node->GetData()[NextBit(bits)];
    sCopy[data->GetKind()](*data, *data);
  }
  return frags;
}

CAnimFragNodePair::CAnimFragNodePair(CAnimFragNode* a, CAnimFragNode* b)
: CAnimFragNode(a->GetFrags() | b->GetFrags(), nullptr), mA(a), mB(b) {}

CAnimFragNodePair::~CAnimFragNodePair() {
  mA->~CAnimFragNode();
  mB->~CAnimFragNode();
}

uint CAnimFragNodePair::SetupData(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done,
                                  CAnimFragData** to) {
  CAnimFragNodePair* const self = static_cast< CAnimFragNodePair* >(node);
  self->mData = to;
  if (to == nullptr) {
    self->mData = static_cast< CAnimFragData** >(mem.Alloc(graph.GetFragCount() * sizeof(CAnimFragData*)));
  }
  const uint a = self->mA->Setup(graph, mem, done, nullptr);
  const uint b = self->mB->Setup(graph, mem, done, nullptr);
  self->mFrags = b | a;
  const uint one = b ^ a;
  if (one != 0) { // what only one of them has goes on as it is
    for (uint bits = one & a; bits != 0;) {
      const uint i = NextBit(bits);
      self->mData[i] = self->mA->GetData()[i];
    }
    for (uint bits = one & b; bits != 0;) {
      const uint i = NextBit(bits);
      self->mData[i] = self->mB->GetData()[i];
    }
  }
  for (uint bits = b & a; bits != 0;) {
    const uint i = NextBit(bits);
    const SAnimFragInfo& info = graph.GetFragInfos()[i];
    CAnimFragData* const data = static_cast< CAnimFragData* >(mem.Alloc(info.mSize + sizeof(CAnimFragData)));
    self->mData[i] = data;
    data->SetInfo(info);
    if (info.x1_7_) {
      data->SetMask(self->mB->GetData()[i]->GetMask() | self->mA->GetData()[i]->GetMask());
    }
  }
  return self->mFrags;
}

uint blend_test(CAnimFragData** to, CAnimFragData** from, CAnimFragData** other, const FAnimFragBlend* functions,
                const FAnimFragBlend* maskedFunctions, float blend, uint frags, uint masked) {
  return DoBlend(frags, masked, to, from, other, blend, functions, maskedFunctions);
}

uint CAnimFragNode::Blend(uint frags, uint masked, CAnimFragData** from, CAnimFragData** other, float blend,
                          const FAnimFragBlend* functions, const FAnimFragBlend* maskedFunctions) {
  return DoBlend(frags, masked, mData, from, other, blend, functions, maskedFunctions);
}

uint CAnimFragNodePair::ResolveBlend(uint frags, uint masked, float blend, const FAnimFragBlend* functions,
                                     const FAnimFragBlend* maskedFunctions) {
  return DoBlend(frags, masked, mData, mA->GetData(), mB->GetData(), blend, functions, maskedFunctions);
}

inline uint CAnimFragNodePair::SolveBoth(uint done, uint masked, float blend, const FAnimFragBlend* functions,
                                         const FAnimFragBlend* maskedFunctions) {
  const uint a = mA->Solve(done, masked);
  const uint b = mB->Solve(done, masked);
  DoBlend(b & a, masked, mData, mA->GetData(), mB->GetData(), blend, functions, maskedFunctions);
  return b | a;
}

CAnimFragBlendInfluence* CAnimFragBlendInfluence::New(CAnimFragMem& mem, const CGraphNode* node,
                                                      CAnimFragNodeBlend::FBlend blend, CAnimFragBlendInfluence* next) {
  return new (mem.Alloc(sizeof(CAnimFragBlendInfluence))) CAnimFragBlendInfluence(node, blend, next);
}

CAnimFragNodeBlend::CAnimFragNodeBlend(CAnimFragNode* a, CAnimFragNode* b, const CGraphNode* node, FBlend blend)
: CAnimFragNodePair(a, b), mNode(node), mBlend(blend) {}

uint CAnimFragNodeBlend::Solve(CAnimFragNodeBase* node, uint done, uint masked) {
  CAnimFragNodeBlend* const self = static_cast< CAnimFragNodeBlend* >(node);
  const float blend = self->mBlend(self->mNode);
  return self->SolveBoth(done, masked, blend, sBlend, sMaskedBlend);
}

CAnimFragNodeBlend* CAnimFragNodeBlend::New(CAnimFragMem& mem, CAnimFragNode* a, CAnimFragNode* b,
                                            const CGraphNode* node, FBlend blend) {
  CAnimFragNodeBlend* const result =
      new (mem.Alloc(sizeof(CAnimFragNodeBlend))) CAnimFragNodeBlend(a, b, node, blend);
  result->mSolve = Solve;
  result->mSetup = SetupData;
  return result;
}

CAnimFragNodeReplace::CAnimFragNodeReplace(CAnimFragNode* a, CAnimFragNode* b, CAnimFragBlendInfluence* influence)
: CAnimFragNodePair(a, b), mInfluence(influence) {}

CAnimFragNodeReplace* CAnimFragNodeReplace::New(CAnimFragMem& mem, CAnimFragNode* a, CAnimFragNode* b,
                                                CAnimFragBlendInfluence* influence) {
  CAnimFragNodeReplace* const result =
      new (mem.Alloc(sizeof(CAnimFragNodeReplace))) CAnimFragNodeReplace(a, b, influence);
  result->mSolve = Solve;
  result->mSetup = CAnimFragNodePair::SetupData;
  return result;
}

uint CAnimFragNodeReplace::Solve(CAnimFragNodeBase* node, uint done, uint masked) {
  CAnimFragNodeReplace* const self = static_cast< CAnimFragNodeReplace* >(node);
  const float blend = self->mInfluence != nullptr ? self->mInfluence->GetBlendValue() : 1.f;
  return self->SolveBoth(done, masked, blend, sBlend, sMaskedBlend);
}

uint CAnimFragNodeReplace::SetupData(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done,
                                     CAnimFragData** to) {
  CAnimFragNodePair::SetupData(node, graph, mem, done, to);
  return node->GetFrags();
}

float CAnimFragBlendInfluence::GetBlendValue() {
  const float blend = mBlend(mNode);
  return mNext != nullptr ? blend * mNext->GetBlendValue() : blend;
}

CAnimFragNodeAdd::CAnimFragNodeAdd(CAnimFragNode* a, CAnimFragNode* b, CAnimFragBlendInfluence* influence)
: CAnimFragNodePair(a, b), mInfluence(influence) {}

CAnimFragNodeAdd* CAnimFragNodeAdd::New(CAnimFragMem& mem, CAnimFragNode* a, CAnimFragNode* b,
                                        CAnimFragBlendInfluence* influence) {
  CAnimFragNodeAdd* const result = new (mem.Alloc(sizeof(CAnimFragNodeAdd))) CAnimFragNodeAdd(a, b, influence);
  result->mSolve = Solve;
  result->mSetup = SetupData;
  return result;
}

uint CAnimFragNodeAdd::Solve(CAnimFragNodeBase* node, uint done, uint masked) {
  CAnimFragNodeAdd* const self = static_cast< CAnimFragNodeAdd* >(node);
  const float blend = self->mInfluence != nullptr ? self->mInfluence->GetBlendValue() : 1.f;
  return self->SolveBoth(done, masked, blend, sAdd, sMaskedAdd);
}

CAnimFragNodeGrid::CAnimFragNodeGrid(CAnimGridInst* grid) : CAnimFragNode(0, nullptr), mGrid(grid) {}

CAnimFragNodeGrid::~CAnimFragNodeGrid() {}

CAnimFragNodeGrid* CAnimFragNodeGrid::New(CAnimFragMem& mem, CAnimGridInst* grid) {
  CAnimFragNodeGrid* const result = new (mem.Alloc(sizeof(CAnimFragNodeGrid))) CAnimFragNodeGrid(grid);
  result->mSolve = Solve;
  result->mSetup = SetupData;
  return result;
}

uint CAnimFragNodeGrid::SetupData(CAnimFragNodeBase* node, const CAnimGraph& graph, CAnimFragMem& mem, uint done,
                                  CAnimFragData** to) {
  CAnimFragNodeGrid* const self = static_cast< CAnimFragNodeGrid* >(node);
  self->mFrags = self->mGrid->GetObject(0)->GetFragBits() & ~done;
  self->mData = to;
  if (to == nullptr) {
    self->mData = static_cast< CAnimFragData** >(mem.Alloc(graph.GetFragCount() * sizeof(CAnimFragData*)));
  }
  uint bits = self->mFrags;
  do { // the game doesn't expect an animation without any
    const int i = NextBit(bits);
    const SAnimFragInfo& info = graph.GetFragInfos()[i];
    CAnimFragData* const data = static_cast< CAnimFragData* >(mem.Alloc(info.mSize + sizeof(CAnimFragData)));
    self->mData[i] = data;
    data->SetInfo(info);
  } while (bits != 0);
  return self->mFrags;
}

uint CAnimFragNodeGrid::Solve(CAnimFragNodeBase* node, uint done, uint masked) {
  CAnimFragNodeGrid* const self = static_cast< CAnimFragNodeGrid* >(node);
  const CAnimGridInst* const grid = self->mGrid;
  const int count = grid->GetActiveCount();
  CAnimFragData** from = grid->GetActiveObject(0)->ResultData();
  const uint frags = self->mFrags & ~done;
  if (count != 0) {
    if (count == 1) {
      DoBlend(frags, masked, self->mData, from, from, 0.f, sBlend, sMaskedBlend);
    } else {
      float total = grid->GetWeight(0);
      for (int i = 1; i != count; ++i) {
        CAnimFragData** const other = grid->GetActiveObject(i)->ResultData();
        const float weight = grid->GetWeight(i);
        total += weight;
        DoBlend(frags, masked, self->mData, from, other, weight * FastReciprocalF(total), sBlend, sMaskedBlend);
        from = self->mData;
      }
    }
  }
  return frags;
}

uint CAnimFragNodeGrid::SolveSinglePoint(uint frags, uint masked, CAnimFragData** from) {
  return DoBlend(frags, masked, mData, from, from, 0.f, sBlend, sMaskedBlend);
}
