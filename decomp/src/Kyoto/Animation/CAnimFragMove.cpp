#include "Kyoto/Animation/CAnimFragMove.hpp"

#include "Kyoto/Animation/CAnimCompStreamObj.hpp"
#include "Kyoto/Animation/CAnimFragMem.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimGridInst.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

CAnimFragMoveData* CAnimFragMoveData::New(CAnimGraph& graph, const CCoordsNoScale* coords, uchar parts) {
  return new (graph.MoveMem().Alloc(sizeof(CAnimFragMoveData))) CAnimFragMoveData(coords, parts);
}

uchar CAnimFragMoveData::SolveMove(CCoordsNoScale* to) {
  *to = *mCoords;
  return mParts;
}

CAnimFragMoveBlend* CAnimFragMoveBlend::New(CAnimGraph& graph, CAnimFragMove* a, CAnimFragMove* b, const CGraphNode* node,
                                            FAnimFragMoveBlend blend, bool blendTranslation, bool blendRotation) {
  return new (graph.MoveMem().Alloc(sizeof(CAnimFragMoveBlend)))
      CAnimFragMoveBlend(a, b, node, blend, blendTranslation, blendRotation);
}

uchar CAnimFragMoveBlend::SolveMove(CCoordsNoScale* to) {
  CCoordsNoScale from;
  uchar parts = mA->SolveMove(&from);
  parts |= mB->SolveMove(to);
  const float blend = mBlend(mNode);
  if ((parts & kP_Translation) != 0 && mBlendTranslation) {
    to->Translation() = (1.f - blend) * from.GetTranslation() + blend * to->GetTranslation();
  }
  if ((parts & kP_Rotation) != 0 && mBlendRotation) {
    to->Rotation() = CQuaternion::Slerp(from.GetRotation(), to->GetRotation(), blend);
  }
  return parts;
}

CAnimFragMoveGrid::CAnimFragMoveGrid(CAnimGridInst* grid) : CAnimFragMove(0), mGrid(grid) {}

CAnimFragMoveGrid* CAnimFragMoveGrid::New(CAnimGraph& graph, CAnimGridInst* grid) {
  return new (graph.MoveMem().Alloc(sizeof(CAnimFragMoveGrid))) CAnimFragMoveGrid(grid);
}

uchar CAnimFragMoveGrid::SolveMove(CCoordsNoScale* to) {
  const CAnimGridInst* const grid = mGrid;
  const int count = grid->GetActiveCount();
  uint parts = 0;
  const CCoordsNoScale* first = &CCoordsNoScale::sIdentity;
  if (const CAnimMovementInst* movement = grid->GetActiveObject(0)->GetMovementInst()) {
    parts = movement->GetParts();
    first = &movement->GetMovement();
  }
  *to = *first;
  if (count > 1) {
    float total = grid->GetWeight(0);
    for (int i = 1; i != count; ++i) {
      const CCoordsNoScale* other = &CCoordsNoScale::sIdentity;
      if (const CAnimMovementInst* movement = grid->GetActiveObject(i)->GetMovementInst()) {
        parts |= movement->GetParts();
        other = &movement->GetMovement();
      }
      const float weight = grid->GetWeight(i);
      total += weight;
      const float blend = weight * FastReciprocalF(total);
      if ((parts & kP_Rotation) != 0) {
        to->Rotation() = CQuaternion::Slerp(to->GetRotation(), other->GetRotation(), blend);
      }
      if ((parts & kP_Translation) != 0) {
        to->Translation() = (1.f - blend) * to->GetTranslation() + blend * other->GetTranslation();
      }
    }
  }
  mParts = parts;
  return parts;
}

CAnimFragMoveAdd* CAnimFragMoveAdd::New(CAnimGraph& graph, CAnimFragMove* a, CAnimFragMove* b, const CGraphNode* node,
                                        FAnimFragMoveBlend blend) {
  return new (graph.MoveMem().Alloc(sizeof(CAnimFragMoveAdd))) CAnimFragMoveAdd(a, b, node, blend);
}

uchar CAnimFragMoveAdd::SolveMove(CCoordsNoScale* to) {
  CCoordsNoScale other;
  uchar parts = mA->SolveMove(to);
  parts |= mB->SolveMove(&other);
  const float blend = mBlend != nullptr ? mBlend(mNode) : 1.f;
  if ((parts & kP_Translation) != 0) {
    to->Translation() = blend * other.GetTranslation() + to->GetTranslation();
  }
  if ((parts & kP_Rotation) != 0) {
    const CQuaternion& a = to->GetRotation();
    const CQuaternion& b = other.GetRotation();
    float w = (1.f - blend) + blend * b.GetScalar();
    float x = blend * b.AxisX();
    float y = blend * b.AxisY();
    float z = blend * b.AxisZ();
    const float scale = CMath::InvSqrtF(w * w + x * x + y * y + z * z);
    w *= scale;
    x *= scale;
    y *= scale;
    z *= scale;
    to->Rotation() = CQuaternion(a.GetScalar() * w - (x * a.AxisX() + y * a.AxisY() + z * a.AxisZ()),
                                 a.GetScalar() * x + w * a.AxisX() + z * a.AxisY() - y * a.AxisZ(),
                                 a.GetScalar() * y + w * a.AxisY() + x * a.AxisZ() - z * a.AxisX(),
                                 y * a.AxisX() + (a.GetScalar() * z + w * a.AxisZ()) - x * a.AxisY());
  }
  return parts;
}
