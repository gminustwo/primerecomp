// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CScopedDepthRangeResetter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageOverTime.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/CRuleSet.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Enemies/CChozoGhostMP1.hpp"
#include "MetroidPrime/Weapons/CIceAttackProjectileMP1.hpp"
#include "MetroidPrime/Enemies/CParasiteMP1.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerMP1.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"
#include "MetroidPrime/ScriptObjects/CFishCloudMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/Weapons/CBombMP1.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"

// Only their names matter here.

template bool rstl::optional_object<CBufferedCompression::SDecompressionState, false>::valid() const;
template rstl::optional_object<CBufferedCompression::SDecompressionState, false>::optional_object();
template rstl::optional_object<CMutex, false>::~optional_object();
template rstl::optional_object<CParticleResourceRef, false>::~optional_object();
template rstl::optional_object<CPlayerControls, false>::~optional_object();
template rstl::optional_object<TCachedToken<CGraphicsTextureToken>, false>::~optional_object();
template rstl::optional_object<TLockedToken<CRuleSet>, false>::~optional_object();
template void rstl::optional_object<CAnimationParametersMP1, false>::assign(CAnimationParametersMP1 const&);
template void rstl::optional_object<CBombMP1, false>::emplace<CStateManager&, CEntityInfoMP1, TToken<CGenDescription> const&, TToken<CGenDescription> const&, TToken<CGenDescription> const&, CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> const&, float const&, CTransform4f const&, CDamageInfoMP1 const&, unsigned int const&, rstl::ncrc_ptr<CGameArea> const&>(CStateManager&, CEntityInfoMP1&&, TToken<CGenDescription> const&, TToken<CGenDescription> const&, TToken<CGenDescription> const&, CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> const&, float const&, CTransform4f const&, CDamageInfoMP1 const&, unsigned int const&, rstl::ncrc_ptr<CGameArea> const&);
template void rstl::optional_object<CBufferedCompression::SDecompressionState, false>::clear();
template void rstl::optional_object<CBufferedCompression::SDecompressionState, false>::emplace<unsigned char const*, unsigned int, unsigned char*, unsigned int>(unsigned char const*&&, unsigned int&&, unsigned char*&&, unsigned int&&);
template void rstl::optional_object<CChozoGhostMP1, false>::emplace<CEntityInfoMP1, CTransform4f const&, CModelDataMP1 const&, CActorParametersMP1 const&, CPatternedInfoMP1, float const&, float const&, float const&, float const&, CObjectId const&, CDamageInfoMP1, CObjectId const&, CDamageInfoMP1, CChozoGhostMP1::CBehaveChance, CChozoGhostMP1::CBehaveChance, CChozoGhostMP1::CBehaveChance, CObjectId const&, float const&, CObjectId const&, CObjectId const&, int const&, float const&, CChozoGhostMP1::EStartStyle, float const&, CObjectId const&, CObjectId const&, float const&, float const&, int const&, int const&, bool const&>(CEntityInfoMP1&&, CTransform4f const&, CModelDataMP1 const&, CActorParametersMP1 const&, CPatternedInfoMP1&&, float const&, float const&, float const&, float const&, CObjectId const&, CDamageInfoMP1&&, CObjectId const&, CDamageInfoMP1&&, CChozoGhostMP1::CBehaveChance&&, CChozoGhostMP1::CBehaveChance&&, CChozoGhostMP1::CBehaveChance&&, CObjectId const&, float const&, CObjectId const&, CObjectId const&, int const&, float const&, CChozoGhostMP1::EStartStyle&&, float const&, CObjectId const&, CObjectId const&, float const&, float const&, int const&, int const&, bool const&);
template void rstl::optional_object<CFishCloudMP1, false>::emplace<CStateManager&, CEntityInfoMP1, CVector3f const&, CTransform4f const&, CActorParametersMP1 const&, CModelDataMP1 const&, CAnimResMPT const&, int, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, int const&, CColor4f, bool const&, float const&, CObjectId const&, CObjectId const&, bool const&, bool const&, SLdrMinMaxDouble const&, bool const&, float const&, SLdrMinMaxDouble const&, bool const&, float const&, SLdrMinMaxDouble const&, float const&, bool const&, float const&, float const&, float const&>(CStateManager&, CEntityInfoMP1&&, CVector3f const&, CTransform4f const&, CActorParametersMP1 const&, CModelDataMP1 const&, CAnimResMPT const&, int&&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, int const&, CColor4f&&, bool const&, float const&, CObjectId const&, CObjectId const&, bool const&, bool const&, SLdrMinMaxDouble const&, bool const&, float const&, SLdrMinMaxDouble const&, bool const&, float const&, SLdrMinMaxDouble const&, float const&, bool const&, float const&, float const&, float const&);
template void rstl::optional_object<CIceAttackProjectileMP1, false>::emplace<CStateManager&, CEntityInfoMP1, CGameArea&, TToken<CGenDescription> const&, TToken<CGenDescription> const&, TToken<CGenDescription> const&, CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> const&, CTransform4f const&, CDamageInfoMP1 const&, CAABox const&, float const&, float const&, SPlayerFrozenStateDataShip1 const&, CObjectId const&, CObjectId const&>(CStateManager&, CEntityInfoMP1&&, CGameArea&, TToken<CGenDescription> const&, TToken<CGenDescription> const&, TToken<CGenDescription> const&, CValueVersionId<unsigned int, unsigned int, unsigned short, 16u, 16u> const&, CTransform4f const&, CDamageInfoMP1 const&, CAABox const&, float const&, float const&, SPlayerFrozenStateDataShip1 const&, CObjectId const&, CObjectId const&);
template void rstl::optional_object<CMayaSpline, false>::assign(CMayaSpline&&);
template void rstl::optional_object<CParasiteMP1, false>::emplace<CPatternedMP1::EFlavorType, CEntityInfoMP1, CTransform4f const&, CModelDataMP1 const&, CPatternedInfoMP1, CBodyStateInfoMP1::EBodyType, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, bool const&, CWallCrawlerMP1::EType, CDamageVulnerabilityMP1 const&, CDamageInfoMP1, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, float, float, CActorParametersMP1 const&, float const&, bool const&, bool const&>(CPatternedMP1::EFlavorType&&, CEntityInfoMP1&&, CTransform4f const&, CModelDataMP1 const&, CPatternedInfoMP1&&, CBodyStateInfoMP1::EBodyType&&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, float const&, bool const&, CWallCrawlerMP1::EType&&, CDamageVulnerabilityMP1 const&, CDamageInfoMP1&&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, float&&, float&&, CActorParametersMP1 const&, float const&, bool const&, bool const&);
template void rstl::optional_object<CScopedDepthRangeResetter, false>::emplace<CGraphicsDeviceContext&, float const&, float const&>(CGraphicsDeviceContext&, float const&, float const&);
template void rstl::optional_object<CScriptWaterMP1, false>::emplace<CStateManager&, CEntityInfoMP1, CVector3f const&, CAABox const&, CDamageInfoMP1, CVector3f, unsigned int const&, bool const&, bool const&, NScriptMsg::EScriptLink const&, float const&, float const&, float const&, CFluidPlaneMP1::EFluidType, bool const&, float const&, float const&, CColor4f, CColor4f, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, float const&, float const&, float const&, float const&, float const&, CColor4f, float const&, float const&>(CStateManager&, CEntityInfoMP1&&, CVector3f const&, CAABox const&, CDamageInfoMP1&&, CVector3f&&, unsigned int const&, bool const&, bool const&, NScriptMsg::EScriptLink const&, float const&, float const&, float const&, CFluidPlaneMP1::EFluidType&&, bool const&, float const&, float const&, CColor4f&&, CColor4f&&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, CObjectId const&, float const&, float const&, float const&, float const&, float const&, CColor4f&&, float const&, float const&);
template void rstl::optional_object<CStringTableMPT, false>::assign(CStringTableMPT&&);
template void rstl::optional_object<NAxal::SBoundsFadeSpline, false>::assign(NAxal::SBoundsFadeSpline&&);
template void rstl::optional_object<NDamageUtil::CDamageOverTime, false>::assign(NDamageUtil::CDamageOverTime&&);
