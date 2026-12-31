#include "Kyoto/Graphics/CRenderSkinnedModel.hpp"

CRenderSkinnedModel::CRenderSkinnedModel(rstl::bit_vector< rstl::vector< uint > >&& switchedMeshes,
                                         rstl::vector< uchar >&& meshStates, uint boneCount)
: mSwitchedMeshes(rstl::move(switchedMeshes)), mMeshStates(rstl::move(meshStates)), mBoneCount(boneCount) {}

CRenderSkinnedModel::~CRenderSkinnedModel() {}
