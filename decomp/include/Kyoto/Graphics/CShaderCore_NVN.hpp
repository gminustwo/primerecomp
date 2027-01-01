#pragma once

#include "Kyoto/Graphics/CShaderCore.hpp"
#include "Kyoto/Graphics/CShaderInputMap_NVN.hpp"
#include "Kyoto/Graphics/CShaderVariableBinding_NVN.hpp"
#include "Kyoto/Graphics/IShaderSharedBufferCache.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "nvn/nvn.hpp"
#include "rstl/array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext_NVN;
class CGraphicsDevice_NVN;
class CShaderPart;
struct SShaderVertexLayoutEntry;

// A shader's programs for NVN. They are made when the shader is first bound, or at once when it was
// known that it will be needed. The names of the fields and flags are guesses.
class CShaderCore_NVN : public CShaderCore {
public:
  // Which stages there are, as NVN has them.
  enum EStageFlags {
    kSF_Vertex = 1 << 0,
    kSF_Fragment = 1 << 1,
    kSF_Geometry = 1 << 2,
    kSF_AllGraphics = 0x1f,
    kSF_Compute = 1 << 5
  };

  struct SLoadData {
    const SShaderVertexLayoutEntry* mInputs;
    uint mInputCount;
  };

  struct SDelayedBuildData {
    rstl::reserved_vector< uint, 4 > mCodeOffsets; // by stage
    rstl::reserved_vector< uint, 4 > mControlOffsets;
    rstl::vector< uchar > mPacked; // the code and what NVN has to know of it
    uint mCodeSize;
    uint mControlSize;
  };
  CHECK_SIZEOF(SDelayedBuildData, 0x40);

  CShaderCore_NVN();
  ~CShaderCore_NVN() override;
  bool BuildShader_AnyThread(CShader& shader, SBuildShaderParams& params) override;
  bool BuildShader_GraphicsThread(CGraphicsDevice& device, CShader& shader,
                                  SBuildShaderParams& params) override;
  bool SetupForCache(CGraphicsDeviceContext& context, const CShader& shader,
                     const CShaderMaterial& material, CGraphicsConstantBufferToken& buffer,
                     uint slot) const override;
  bool SetupForInstance(CGraphicsDeviceContext& context, const CShader& shader,
                        const CShaderMaterial& material) const override;

  void Destroy();
  void DestroyShader(CShader& shader);
  void BindShader(CGraphicsDeviceContext_NVN& context, CGraphicsDevice_NVN& device,
                  NVNcommandBuffer& commands);
  void UnbindShaderInstance(CGraphicsDeviceContext_NVN& context);
  void PreDrawCallback(CGraphicsDeviceContext_NVN& context) const;
  void PostDrawCallback(CGraphicsDeviceContext_NVN& context) const;

  inline TShaderInputMappingID GetInputMapId() const { return mInputMapId; }

private:
  // One that was found by any thread and is told to the cache by the graphics thread.
  struct SSharedBuffer {
    inline SSharedBuffer(const NShaderCore::SConstantBuffer& buffer, uint slot)
    : mBuffer(buffer), mSlot(slot) {}

    NShaderCore::SConstantBuffer mBuffer;
    uint mSlot;
  };
  CHECK_SIZEOF(SSharedBuffer, 0x24);

  bool LoadBinaryPools(const CGraphicsDevice_NVN& device, const CShaderPart& part, uint& stages);
  bool LoadAdditionalData(CShader& shader, SLoadData& data, const rstl::vector< uchar >& in);
  bool LoadAdditionalData_AnyThread(CShader& shader, const rstl::vector< uchar >& in);
  bool LoadAdditionalData_GraphicsThread(CShader& shader, SLoadData& data,
                                         const rstl::vector< uchar >& in);
  // The context may be null.
  bool EnsureShaderBuilt(CGraphicsDeviceContext_NVN* context, CGraphicsDevice_NVN& device);
  bool BuildFromDelayedData(CGraphicsDevice_NVN& device, const SDelayedBuildData& data);

  rstl::array< rstl::single_ptr< NVNManaged::CProgram >, 3 > mPrograms; // by ESampleShading
  uint mStages;
  uint mBoundStages;
  TShaderInputMappingID mInputMapId;
  rstl::ncrc_ptr< IShaderSharedBufferCache > mSharedBufferCache;
  CShaderVariableBindingInfo_NVN mInfo;
  rstl::single_ptr< NVNManaged::CBuffer > mCode;
  rstl::single_ptr< uchar > mControl;
  rstl::single_ptr< uchar > mArrays; // those of mInfo
  SDelayedBuildData mDelayed;
  rstl::vector< SSharedBuffer > mNewSharedBuffers;
  uint mScratchMemory; // how much of the graphics card's the programs need, 0: none
  bool mBuilt;
  CMutex mMutex;
};
CHECK_SIZEOF(CShaderCore_NVN, 0x188);
