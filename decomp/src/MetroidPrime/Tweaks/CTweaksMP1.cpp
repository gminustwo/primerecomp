#include "MetroidPrime/Tweaks/CTweaksMP1.hpp"

#include "Kyoto/CLooseDataObject.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/Player/CPlayerCameraBobMP1.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_AutoMapper_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Ball_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_CameraBob_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Game_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Gui_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_GuiColors_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_GunRes_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Particle_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Player_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_PlayerGun_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_PlayerRes_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_SlideShow_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Targeting_MP1Typedef.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakBallMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGameMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGunResMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakParticleMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerGunMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerResMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakSlideShowMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"

CTweakPlayerMP1* gpTweakPlayer = nullptr;
CTweakBallMP1* gpTweakBall = nullptr;
CTweakGameMP1* gpTweakGame = nullptr;
CTweakParticleMP1* gpTweakParticle = nullptr;
CTweakPlayerGunMP1* gpTweakPlayerGun = nullptr;
CTweakGuiMP1* gpTweakGui = nullptr;
CTweakGuiColorsMP1* gpTweakGuiColors = nullptr;
CTweakTargetingMP1* gpTweakTargeting = nullptr;
CTweakAutoMapperMP1* gpTweakAutoMapper = nullptr;
CTweakGunResMP1* gpTweakGunRes = nullptr;
CTweakPlayerResMP1* gpTweakPlayerRes = nullptr;
CTweakSlideShowMP1* gpTweakSlideShow = nullptr;

static inline rstl::optional_object< TToken< CLooseDataObject > > GetFile(const rstl::string& name) {
  const CObjectTag* tag = gpResourceFactory->GetResourceIdByName(name.c_str());
  if (tag == nullptr || tag->GetId() == gkInvalidAssetId) {
    return rstl::optional_object< TToken< CLooseDataObject > >();
  }
  return TToken< CLooseDataObject >(gpResourceStore->GetObj(*tag));
}

template < typename S >
static inline void LoadStructure(const rstl::string& name, S& to) {
  rstl::optional_object< TToken< CLooseDataObject > > file = GetFile(name);
  if (file.valid()) {
    file->Lock();
    const rstl::auto_ptr< CInputStream > in = file->GetT()->GetInputStream();
    CScriptLoadContext context(nullptr, nullptr);
    S::Load(to, *in, context);
  }
}

template < typename T, typename S >
static inline T* LoadTweak(const rstl::string& name) {
  S from;
  LoadStructure(name, from);
  return new T(from);
}

CTweaksMP1::CTweaksMP1() { mTweakObjects.resize(12, rstl::auto_ptr< ITweakObjectMP1 >()); }

CTweaksMP1::~CTweaksMP1() {
  gpTweakPlayer = nullptr;
  gpTweakBall = nullptr;
  gpTweakGame = nullptr;
  gpTweakParticle = nullptr;
  gpTweakPlayerGun = nullptr;
  gpTweakGui = nullptr;
  gpTweakGuiColors = nullptr;
  gpTweakTargeting = nullptr;
  gpTweakAutoMapper = nullptr;
  gpTweakGunRes = nullptr;
  gpTweakPlayerRes = nullptr;
  gpTweakSlideShow = nullptr;
}

void CTweaksMP1::RegisterTweaks() {
  gpTweakParticle = LoadTweak< CTweakParticleMP1, SLdrTwk_Particle_MP1Typedef >(
      rstl::string_l("TweakParticleMP1"));
  mTweakObjects[2] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakParticle);
  gpTweakPlayer = LoadTweak< CTweakPlayerMP1, SLdrTwk_Player_MP1Typedef >(
      rstl::string_l("TweakPlayerMP1"));
  mTweakObjects[0] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakPlayer);

  SLdrTwk_CameraBob_MP1Typedef cameraBob;
  LoadStructure(rstl::string_l("TweakCameraBobMP1"), cameraBob);
  CPlayerCameraBobMP1::ReadTweaks(cameraBob);

  gpTweakBall = LoadTweak< CTweakBallMP1, SLdrTwk_Ball_MP1Typedef >(rstl::string_l("TweakBallMP1"));
  mTweakObjects[6] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakBall);
  gpTweakPlayerGun = LoadTweak< CTweakPlayerGunMP1, SLdrTwk_PlayerGun_MP1Typedef >(
      rstl::string_l("TweakPlayerGunMP1"));
  mTweakObjects[3] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakPlayerGun);
  gpTweakTargeting = LoadTweak< CTweakTargetingMP1, SLdrTwk_Targeting_MP1Typedef >(
      rstl::string_l("TweakTargetingMP1"));
  mTweakObjects[7] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakTargeting);
  gpTweakGame = LoadTweak< CTweakGameMP1, SLdrTwk_Game_MP1Typedef >(rstl::string_l("TweakGameMP1"));
  mTweakObjects[1] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakGame);
  gpTweakGuiColors = LoadTweak< CTweakGuiColorsMP1, SLdrTwk_GuiColors_MP1Typedef >(
      rstl::string_l("TweakGuiColorsMP1"));
  mTweakObjects[5] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakGuiColors);
  gpTweakAutoMapper = LoadTweak< CTweakAutoMapperMP1, SLdrTwk_AutoMapper_MP1Typedef >(
      rstl::string_l("TweakAutoMapperMP1"));
  mTweakObjects[8] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakAutoMapper);
  gpTweakGui = LoadTweak< CTweakGuiMP1, SLdrTwk_Gui_MP1Typedef >(rstl::string_l("TweakGuiMP1"));
  mTweakObjects[4] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakGui);
  gpTweakSlideShow = LoadTweak< CTweakSlideShowMP1, SLdrTwk_SlideShow_MP1Typedef >(
      rstl::string_l("TweakSlideShowMP1"));
  mTweakObjects[11] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakSlideShow);
}

void CTweaksMP1::RegisterResourceTweaks() {
  if (gpTweakGunRes == nullptr) {
    gpTweakGunRes = LoadTweak< CTweakGunResMP1, SLdrTwk_GunRes_MP1Typedef >(
        rstl::string_l("TweakGunResMP1"));
    mTweakObjects[9] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakGunRes);
  }
  if (gpTweakPlayerRes == nullptr) {
    gpTweakPlayerRes = LoadTweak< CTweakPlayerResMP1, SLdrTwk_PlayerRes_MP1Typedef >(
        rstl::string_l("TweakPlayerResMP1"));
    mTweakObjects[10] = rstl::auto_ptr< ITweakObjectMP1 >(gpTweakPlayerRes);
  }
}
