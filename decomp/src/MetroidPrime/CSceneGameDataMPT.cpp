#include "MetroidPrime/CSceneGameDataMPT.hpp"

const CFourCC CSceneGameDataMPT::skGameId('M', 'P', 'T', '_');

CSceneGameDataMPT::CSceneGameDataMPT() {}

CSceneGameDataMPT::~CSceneGameDataMPT() {}

bool CSceneGameDataMPT::GetGameTypesMatch(CFourCC id) const { return id == skGameId; }
