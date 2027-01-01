#include "Kyoto/DataBag/CRotationEval.hpp"

CEvalClass::CEvalClass(const CStringHashedCase& name, int inputs, int outputs,
                       const EEvalValueType* outputTypes)
: mInputs(inputs), mOutputs(outputs), mOutputTypes(outputTypes), mName(name) {}

CEvalClass::~CEvalClass() {}

CEvalCompileContext::CEvalCompileContext(CDataSystemCompiler* compiler, ECompileStage stage)
: mCompiler(compiler), mStage(stage) {}

CEvalCompileContext::~CEvalCompileContext() {}

void* CEvalCompileContext::Alloc(int size) {
  uchar* const block = static_cast< uchar* >(
      CMemory::Alloc(size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8"));
  mBlocks.reserve(mBlocks.size() + 1);
  mBlocks.push_back(block);
  return block;
}

bool CEvalCompileContext::GetParentedInit() const { return mVar.mParentedInit; }

void CEvalCompileContext::InitVarAddress(CDataAddress* var, const CDataAddress& address) {
  mCompiler->AddPatchAddress(var, address);
  *var = address;
}

void CDataSystemCompiler::AddPatchAddress(CDataAddress* var, const CDataAddress& address) {
  int index = -1;
  for (int i = 0; i < mStorage.size(); ++i) {
    if (address.mOffset == mStorage[i].mOffset) {
      index = i;
      break;
    }
  }
  mPatches.reserve(mPatches.size() + 1);
  mPatches.push_back(SPatch{index, var});
}

CDataAddress CEvalCompileContext::AddVar(EEvalValueType type) {
  return *mCompiler->AddStorage(type);
}

CDataAddress* CDataSystemCompiler::AddStorage(EEvalValueType type) {
  const CDataAddress address(mStorage.size(), type);
  mStorage.reserve(mStorage.size() + 1);
  mStorage.push_back(address);
  return &mStorage.back();
}

CDataSystemCompiler::CDataSystemCompiler() {}

CDataSystemCompiler::~CDataSystemCompiler() {}

CDataSystemCompiler::SVarNode* CDataSystemCompiler::AddEvalData(CBaseEval* eval,
                                                                const CDataAddress& address) {
  SVarNode* const node = NEW SVarNode(eval);
  node->mOutputCount = 1;
  node->mOutputs[0] = address;
  mNodes.reserve(mNodes.size() + 1);
  mNodes.push_back(node);
  return node;
}

CDataSystemCompiler::SVarNode* CDataSystemCompiler::AddEvalData_3(CBaseEval* eval,
                                                                  const CDataAddress& a,
                                                                  const CDataAddress& b,
                                                                  const CDataAddress& c) {
  SVarNode* const node = NEW SVarNode(eval);
  node->mOutputCount = 3;
  node->mOutputs[0] = a;
  node->mOutputs[1] = b;
  node->mOutputs[2] = c;
  mNodes.reserve(mNodes.size() + 1);
  mNodes.push_back(node);
  return node;
}

// Unfinished in the game: the nodes are compiled, but the system only learns how much it stores.
CDataSystem* CDataSystemCompiler::Compile() {
  for (int i = 0; i < mNodes.size(); ++i) {
    mNodes[i]->mEval->IsInitialOnly();
  }
  rstl::vector< SVarNode* > init;
  init.reserve(mNodes.size());
  rstl::vector< SVarNode* > update;
  for (int i = 0; i < mNodes.size(); ++i) {
    init.push_back(mNodes[i]);
    if (!mNodes[i]->mEval->IsInitialOnly()) {
      update.push_back(mNodes[i]);
    }
  }
  CEvalCompileContext context(this, kCS_Init);
  rstl::vector< SVarNode* > unused;
  for (int i = 0; i < init.size(); ++i) {
    init[i]->Compile(context);
  }
  for (int i = 0; i < update.size(); ++i) {
    update[i]->Compile(context);
  }
  int size = 0;
  for (int i = 0; i < mStorage.size(); ++i) {
    size += CEvalValues::sTypeToDataSizeTable[mStorage[i].mType];
  }
  CDataSystem* const system = NEW CDataSystem;
  system->mStorageSize = size;
  return system;
}

SEvalNode* CDataSystemCompiler::SVarNode::Compile(CEvalCompileContext& context) {
  context.mVar.mParentedInit = mEval->IsInitialOnly();
  context.mVar.mOutputs = mOutputs;
  mNode = mEval->Compile(context);
  return mNode;
}

CDataSystemCompiler::SVarNode::SVarNode(CBaseEval* eval)
: mEval(eval), mOutputCount(0), mNode(nullptr) {}

const int CEvalValues::sTypeToDataSizeTable[] = {1, 4, 4, 12, 16, 40, 48};
