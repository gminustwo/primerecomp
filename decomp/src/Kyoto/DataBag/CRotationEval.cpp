#include "Kyoto/DataBag/CRotationEval.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/SinCos.hpp"

static const float skDegreesToRadians = 0.017453292f;
static const EEvalValueType skRotationOutputs[] = {kEVT_Quaternion};

const CEvalClass CRotationConstEval::sClass(string_hashed_case_l("CRotationConstEval"), 0, 1,
                                            skRotationOutputs);
const CEvalClass CRotationRefEval::sClass(string_hashed_case_l("CRotationRefEval"), 0, 1,
                                          skRotationOutputs);
const CEvalClass CRotationEulerEval::sClass(string_hashed_case_l("CRotationEulerEval"), 3, 1,
                                            skRotationOutputs);

static inline CQuaternion QuatZYX(float xAngle, float yAngle, float zAngle) {
  SSinCos x(xAngle);
  SSinCos y(yAngle);
  SSinCos z(zAngle);
  x.Normalize();
  y.Normalize();
  z.Normalize();
  const float sxsy = x.mSin * y.mSin;
  const float cxsy = x.mCos * y.mSin;
  return CQuaternion::FromMatrix(CMatrix3f(
      y.mCos * z.mCos, sxsy * z.mCos - x.mCos * z.mSin, cxsy * z.mCos + x.mSin * z.mSin, //
      y.mCos * z.mSin, sxsy * z.mSin + x.mCos * z.mCos, cxsy * z.mSin - x.mSin * z.mCos, //
      -y.mSin, x.mSin * y.mCos, x.mCos * y.mCos));
}

// The same as CERotationEuler::QuatGeneric.
static CQuaternion QuatGeneric(ERotationOrder order, float x, float y, float z) {
  static const uchar skXYZ[3] = {0, 1, 2};
  static const uchar skXZY[3] = {0, 2, 1};
  static const uchar skYXZ[3] = {1, 0, 2};
  static const uchar skYZX[3] = {1, 2, 0};
  static const uchar skZXY[3] = {2, 0, 1};
  static const uchar skZYX[3] = {2, 1, 0};
  const uchar* matrices = skZYX;
  switch (order) {
  case kRO_ZYX:
    return QuatZYX(x, y, z);
  case kRO_XYZ:
    matrices = skXYZ;
    break;
  case kRO_XZY:
    matrices = skXZY;
    break;
  case kRO_YXZ:
    matrices = skYXZ;
    break;
  case kRO_YZX:
    matrices = skYZX;
    break;
  case kRO_ZXY:
    matrices = skZXY;
    break;
  }
  const CMatrix3f rotX = CMatrix3f::RotateX(CRelAngle::FromRadians(x));
  const CMatrix3f rotY = CMatrix3f::RotateY(CRelAngle::FromRadians(y));
  const CMatrix3f rotZ = CMatrix3f::RotateZ(CRelAngle::FromRadians(z));
  const CMatrix3f* const all[3] = {&rotX, &rotY, &rotZ};
  return CQuaternion::FromMatrix(*all[matrices[0]] * *all[matrices[1]] * *all[matrices[2]]);
}

CRotationConstEval::CRotationConstEval(const CQuaternion& value) : mValue(value) {}

CRotationConstEval::~CRotationConstEval() {}

SEvalNode* CRotationConstEval::Compile(CEvalCompileContext& context) const {
  SCompNode* node = static_cast< SCompNode* >(context.Alloc(sizeof(SCompNode)));
  node->mEval = reinterpret_cast< SEvalNode::TEval >(SCompNode::Eval);
  node->mValue = mValue;
  return node;
}

bool CRotationConstEval::SCompNode::Eval(const SCompNode* node, CDataSystemContext& context) {
  *static_cast< CQuaternion* >(context.mOutput) = node->mValue;
  return true;
}

const CEvalClass* CRotationConstEval::GetEvalClass() const { return &sClass; }

CRotationRefEval::CRotationRefEval(const CDataAddress& address) : mAddress(address) {}

CRotationRefEval::~CRotationRefEval() {}

SEvalNode* CRotationRefEval::Compile(CEvalCompileContext& context) const {
  SCompNode* node = static_cast< SCompNode* >(context.Alloc(sizeof(SCompNode)));
  node->mEval = reinterpret_cast< SEvalNode::TEval >(SCompNode::Eval);
  node->mAddress = mAddress;
  return node;
}

bool CRotationRefEval::SCompNode::Eval(const SCompNode* node, CDataSystemContext& context) {
  *static_cast< CQuaternion* >(context.mOutput) =
      *reinterpret_cast< const CQuaternion* >(context.GetAddress(node->mAddress));
  return true;
}

const CEvalClass* CRotationRefEval::GetEvalClass() const { return &sClass; }

CRotationEulerEval::CRotationEulerEval(ERotationOrder order, CBaseEval* x, CBaseEval* y,
                                       CBaseEval* z)
: mOrder(order), mAngles{x, y, z} {}

CRotationEulerEval::~CRotationEulerEval() {}

SEvalNode* CRotationEulerEval::Compile(CEvalCompileContext& context) const {
  SCompNode_Generic* node =
      static_cast< SCompNode_Generic* >(context.Alloc(sizeof(SCompNode_Generic)));
  node->mEval = reinterpret_cast< SEvalNode::TEval >(SCompNode_Generic::Eval);
  node->mOrder = mOrder;
  for (int i = 0; i < 3; ++i) {
    node->mAngles[i] = mAngles[i]->Compile(context);
    if (node->mAngles[i] == nullptr) {
      return nullptr;
    }
  }
  return node;
}

bool CRotationEulerEval::SCompNode_Generic::Eval(SCompNode_Generic* node,
                                                 CDataSystemContext& context) {
  CQuaternion* out = static_cast< CQuaternion* >(context.mOutput);
  float x;
  float y;
  float z;
  context.mOutput = &x;
  node->mAngles[0]->mEval(node->mAngles[0], context);
  context.mOutput = &y;
  node->mAngles[1]->mEval(node->mAngles[1], context);
  context.mOutput = &z;
  node->mAngles[1]->mEval(node->mAngles[1], context); // the game's own mistake: not the third
  x *= skDegreesToRadians;
  y *= skDegreesToRadians;
  z *= skDegreesToRadians;
  *out = node->mOrder == kRO_ZYX ? QuatZYX(x, y, z) : QuatGeneric(node->mOrder, x, y, z);
  context.mOutput = out;
  return true;
}

CQuaternion CRotationEulerEval::FromEulerGeneric(ERotationOrder order, float x, float y, float z) {
  return QuatGeneric(order, x, y, z);
}
