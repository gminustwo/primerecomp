#include "Kyoto/Graphics/CShaderCore.hpp"

static int sNextId = 0;

CShaderCore::CShaderCore() : mId(__atomic_fetch_add(&sNextId, 1, __ATOMIC_ACQ_REL)) {}

CShaderCore::~CShaderCore() {}
