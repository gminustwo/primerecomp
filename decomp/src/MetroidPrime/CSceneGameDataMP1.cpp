#include "MetroidPrime/CSceneGameDataMP1.hpp"

const CFourCC CSceneGameDataMP1::skGameId('M', 'P', '1', '_');

CSceneGameDataMP1::CSceneGameDataMP1() : mThermalData(nullptr), mShellData(nullptr) {}

CSceneGameDataMP1::~CSceneGameDataMP1() {}

bool CSceneGameDataMP1::GetGameTypesMatch(CFourCC id) const { return id == skGameId || CSceneGameDataMPT::GetGameTypesMatch(id); }
