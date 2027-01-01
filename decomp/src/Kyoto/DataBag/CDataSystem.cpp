#include "Kyoto/DataBag/CRotationEval.hpp"

CDataSystem::CDataSystem()
: mInitNodeCount(0)
, mUpdateNodeCount(0)
, mStorageSize(0)
, mInitNodes(nullptr)
, mUpdateNodes(nullptr) {}

CDataSystem::~CDataSystem() {}

void CDataSystem::Init(CDataSystemContext& context) const {
  void** outputs = static_cast< void** >(__builtin_alloca(mInitOutputCount * sizeof(void*)));
  for (int i = 0; i < mInitOutputCount; ++i) {
    outputs[i] = const_cast< uchar* >(context.GetAddress(mInitOutputs[i]));
  }
  for (int i = 0; i < mInitNodeCount; ++i) {
    context.mOutput = outputs[0];
    context.mOutputs = outputs;
    outputs += mInitOutputCounts[i];
    mInitNodes[i]->mEval(mInitNodes[i], context);
  }
}

void CDataSystem::Update(CDataSystemContext& context) const {
  void** outputs = static_cast< void** >(__builtin_alloca(mUpdateOutputCount * sizeof(void*)));
  for (int i = 0; i < mUpdateOutputCount; ++i) {
    outputs[i] = const_cast< uchar* >(context.GetAddress(mUpdateOutputs[i]));
  }
  for (int i = 0; i < mUpdateNodeCount; ++i) {
    context.mOutput = outputs[0];
    context.mOutputs = outputs;
    outputs += mUpdateOutputCounts[i];
    mUpdateNodes[i]->mEval(mUpdateNodes[i], context);
  }
}

CBaseEval::~CBaseEval() {}

bool CBaseEval::IsConst() { return false; }

bool CBaseEval::IsNodeConst() { return false; }

bool CBaseEval::IsInitialOnly() { return false; }

int CBaseEval::GetInputCount() const { return GetEvalClass()->GetInputCount(); }

int CBaseEval::GetOutputCount() const { return GetEvalClass()->GetOutputCount(); }

const EEvalValueType* CBaseEval::GetOutputTypes() const {
  return GetEvalClass()->GetOutputTypes();
}
