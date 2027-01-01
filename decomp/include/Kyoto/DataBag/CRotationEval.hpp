#pragma once

#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDataSystemCompiler;
class CEvalCompileContext;

enum ERotationOrder : uchar { kRO_ZYX, kRO_XYZ, kRO_XZY, kRO_YXZ, kRO_YZX, kRO_ZXY };

// The numbers are known, the names are guesses.
enum EEvalValueType : uchar { kEVT_Real32 = 0, kEVT_Quaternion = 4 };

// Where a value is: in which of the context's blocks, and how far into it.
struct CDataAddress {
  inline CDataAddress() : mOffset(0), mBlock(0), mType(0), x3_(0), x4_(0) {}
  inline CDataAddress(int offset, EEvalValueType type)
  : mOffset(offset), mBlock(0), mType(type), x3_(0), x4_(0) {}

  uint mOffset : 16;
  uint mBlock : 4;
  uint mType : 4; // an EEvalValueType
  uint x3_ : 2;
  ushort x4_ : 10;
};
CHECK_SIZEOF(CDataAddress, 0x8);

class CDataSystemContext {
public:
  inline const uchar* GetAddress(const CDataAddress& address) const {
    return mBlocks[address.mBlock] + address.mOffset;
  }

  void* x0_;
  uchar* mBlocks[1]; // as many as the system has
  void* mOutput;     // where the next value goes; also the second block
  void** mOutputs;   // all of the current step's
};

class CEvalValues {
public:
  static const int sTypeToDataSizeTable[]; // by EEvalValueType
};

// What there is to know about a kind of evaluator.
class CEvalClass {
public:
  CEvalClass(const CStringHashedCase& name, int inputs, int outputs,
             const EEvalValueType* outputTypes);
  ~CEvalClass();

  inline int GetInputCount() const { return mInputs; }
  inline int GetOutputCount() const { return mOutputs; }
  inline const EEvalValueType* GetOutputTypes() const { return mOutputTypes; }

private:
  short mInputs;
  short mOutputs;
  const EEvalValueType* mOutputTypes;
  CStringHashedCase mName;
};
CHECK_SIZEOF(CEvalClass, 0x30);

// A step of a compiled evaluation starts with its function.
struct SEvalNode {
  typedef bool (*TEval)(const SEvalNode* node, CDataSystemContext& context);

  TEval mEval;
};

// Works a value out of others. It is compiled to nodes first.
class CBaseEval {
public:
  virtual ~CBaseEval();
  virtual SEvalNode* Compile(CEvalCompileContext& context) const = 0; // null: it can't
  virtual bool IsConst();
  virtual bool IsNodeConst();
  virtual bool IsInitialOnly();
  virtual int GetInputCount() const;
  virtual const EEvalValueType* GetInputTypes() const = 0; // a guess; none has it
  virtual int GetOutputCount() const;
  virtual const EEvalValueType* GetOutputTypes() const;
  virtual const CEvalClass* GetEvalClass() const = 0;
};

class CRotationConstEval : public CBaseEval {
public:
  struct SCompNode : SEvalNode {
    static bool Eval(const SCompNode* node, CDataSystemContext& context);

    CQuaternion mValue;
  };

  CRotationConstEval(const CQuaternion& value);
  ~CRotationConstEval() override;
  SEvalNode* Compile(CEvalCompileContext& context) const override;
  const CEvalClass* GetEvalClass() const override;

  static const CEvalClass sClass;

private:
  CQuaternion mValue;
};
CHECK_SIZEOF(CRotationConstEval, 0x18);

class CRotationRefEval : public CBaseEval {
public:
  struct SCompNode : SEvalNode {
    static bool Eval(const SCompNode* node, CDataSystemContext& context);

    CDataAddress mAddress;
  };

  CRotationRefEval(const CDataAddress& address);
  ~CRotationRefEval() override;
  SEvalNode* Compile(CEvalCompileContext& context) const override;
  const CEvalClass* GetEvalClass() const override;

  static const CEvalClass sClass;

private:
  CDataAddress mAddress;
};
CHECK_SIZEOF(CRotationRefEval, 0x10);

// Three angles in degrees.
class CRotationEulerEval : public CBaseEval {
public:
  struct SCompNode_Generic : SEvalNode {
    static bool Eval(SCompNode_Generic* node, CDataSystemContext& context);

    ERotationOrder mOrder;
    SEvalNode* mAngles[3];
  };

  CRotationEulerEval(ERotationOrder order, CBaseEval* x, CBaseEval* y, CBaseEval* z);
  ~CRotationEulerEval() override;
  SEvalNode* Compile(CEvalCompileContext& context) const override; // the game never makes one
  static CQuaternion FromEulerGeneric(ERotationOrder order, float x, float y, float z); // radians

  static const CEvalClass sClass;

private:
  ERotationOrder mOrder;
  CBaseEval* mAngles[3];
};
CHECK_SIZEOF(CRotationEulerEval, 0x28);

enum ECompileStage : uchar { kCS_Init, kCS_Update }; // the names are guesses

// What an evaluator needs while it is compiled.
class CEvalCompileContext {
public:
  CEvalCompileContext(CDataSystemCompiler* compiler, ECompileStage stage);
  ~CEvalCompileContext();
  void* Alloc(int size);
  bool GetParentedInit() const;
  void InitVarAddress(CDataAddress* var, const CDataAddress& address);
  CDataAddress AddVar(EEvalValueType type);

  CDataSystemCompiler* mCompiler;
  ECompileStage mStage;
  struct {
    bool mParentedInit;
    const CDataAddress* mOutputs; // where the evaluator's values go
  } mVar;
  rstl::vector< uchar* > mBlocks;
};
CHECK_SIZEOF(CEvalCompileContext, 0x30);

// The compiled evaluators, and where they put what they work out.
class CDataSystem {
public:
  CDataSystem();
  ~CDataSystem();
  void Init(CDataSystemContext& context) const;
  void Update(CDataSystemContext& context) const;

  uchar mInitNodeCount;
  uchar mInitOutputCount;
  uchar mUpdateNodeCount;
  uchar mUpdateOutputCount;
  int mStorageSize;
  CDataAddress* mInitOutputs;
  uchar* mInitOutputCounts; // each node's
  SEvalNode** mInitNodes;
  CDataAddress* mUpdateOutputs;
  uchar* mUpdateOutputCounts;
  SEvalNode** mUpdateNodes;
  long x38_;
};
CHECK_SIZEOF(CDataSystem, 0x40);

class CDataSystemCompiler {
public:
  struct SVarNode {
    SVarNode(CBaseEval* eval);
    SEvalNode* Compile(CEvalCompileContext& context);

    CBaseEval* mEval;
    int mOutputCount;
    CDataAddress mOutputs[4];
    SEvalNode* mNode;
  };
  struct SPatch {
    int mIndex;
    CDataAddress* mAddress;
  };

  CDataSystemCompiler();
  ~CDataSystemCompiler();
  void AddPatchAddress(CDataAddress* var, const CDataAddress& address);
  CDataAddress* AddStorage(EEvalValueType type);
  SVarNode* AddEvalData(CBaseEval* eval, const CDataAddress& address);
  SVarNode* AddEvalData_3(CBaseEval* eval, const CDataAddress& a, const CDataAddress& b,
                          const CDataAddress& c);
  CDataSystem* Compile();

  rstl::vector< SVarNode* > mNodes;
  rstl::vector< CDataAddress > mStorage;
  rstl::vector< SPatch > mPatches;
};
CHECK_SIZEOF(CDataSystemCompiler, 0x30);
CHECK_SIZEOF(CDataSystemCompiler::SVarNode, 0x38);
