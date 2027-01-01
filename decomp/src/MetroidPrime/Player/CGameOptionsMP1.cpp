#include "MetroidPrime/Player/CGameOptionsMP1.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/Player/CGameOptions.hpp"
#include "Reprimed.hpp"

struct SGameOptionsMP1Check {
  CHECK_OFFSETOF(CGameOptionsMP1, mSfxVolume, 0xf8);
  CHECK_OFFSETOF(CGameOptionsMP1, mIsSwitchVisorBeamControls, 0x120);
  CHECK_OFFSETOF(CGameOptionsMP1, mCursorLocks, 0x140);
  CHECK_OFFSETOF(CGameOptionsMP1, mIsInvertY, 0x198);
  CHECK_OFFSETOF(CGameOptionsMP1, mCameraStickSensitivities, 0x1b8);
  CHECK_OFFSETOF(CGameOptionsMP1, mSpringBallSensitivities, 0x248);
};

enum {
  skDualStickId = 0xe503a8ea,
  skPointerId = 0x50635b71,
  skHybridId = 0x502155c4,
  skClassicId = 0x8e182542,
};

// The options' ids, and those of the values of the ones with a choice.
static const CDataEnumValue skSfxVolume(NCOMPILE_TIME_CRC32::crc32guid("b50df461-0b9a-4bf7-84b2-0a85f82adbaf"));
static const CDataEnumValue skMusicVolume(NCOMPILE_TIME_CRC32::crc32guid("601fb6bd-d310-4b36-a2ae-f01e255baf5f"));
static const CDataEnumValue skNarration(NCOMPILE_TIME_CRC32::crc32guid("10d6e7a1-0a80-499c-b557-37976d55717b"));
static const CDataEnumValue skSubtitles(NCOMPILE_TIME_CRC32::crc32guid("2d04f02b-cad0-400b-9575-476ac368071d"));
static const CDataEnumValue skHudAlpha(NCOMPILE_TIME_CRC32::crc32guid("637e3485-c6d0-4ef7-b58c-6bad42a5e075"));
static const CDataEnumValue skHelmet(NCOMPILE_TIME_CRC32::crc32guid("b8b5ade6-1c80-434e-b2d6-71a2aa2e5a0d"));
static const CDataEnumValue skHudLag(NCOMPILE_TIME_CRC32::crc32guid("568594a7-08e6-4a1f-886a-c8ee505d0634"));
static const CDataEnumValue skHintSystem(NCOMPILE_TIME_CRC32::crc32guid("e6cc07e1-46e6-4105-bde9-2dde72666beb"));
static const CDataEnumValue skEnglishHud(NCOMPILE_TIME_CRC32::crc32guid("7047fe89-4e30-4702-9949-0c49b9a7eca5"));
static const CDataEnumValue skExtrasAlerts(NCOMPILE_TIME_CRC32::crc32guid("2899ac50-e4c8-4876-9924-c20ae76146b2"));
static const CDataEnumValue skControlScheme(NCOMPILE_TIME_CRC32::crc32guid("c0b8a715-470b-4a23-89f2-77ea2c68473a"));
static const CDataEnumValue skDualStick(skDualStickId);
static const CDataEnumValue skPointer(skPointerId);
static const CDataEnumValue skHybrid(skHybridId);
static const CDataEnumValue skClassic(skClassicId);
static const CDataEnumValue
    skDualStickSwitchVisorBeam(NCOMPILE_TIME_CRC32::crc32guid("d2a788c7-a9c6-466d-8a9b-2c68fe372808"));
static const CDataEnumValue
    skDualStickSwapBeamMissile(NCOMPILE_TIME_CRC32::crc32guid("95f227ef-105e-431b-8188-cb658abe087b"));
static const CDataEnumValue
    skDualStickCameraControl(NCOMPILE_TIME_CRC32::crc32guid("bd770078-0ef9-486e-8697-87259dbbbfa2"));
static const CDataEnumValue
    skDualStickCameraStickX(NCOMPILE_TIME_CRC32::crc32guid("c11d861c-c436-45b1-9751-130f943090f9"));
static const CDataEnumValue
    skDualStickCameraStickY(NCOMPILE_TIME_CRC32::crc32guid("3587ee6e-e8cb-4654-9aab-c6cd77c4db52"));
static const CDataEnumValue
    skDualStickCameraGyroX(NCOMPILE_TIME_CRC32::crc32guid("0a3f2e73-4bbc-456d-9e21-0e5ba533808e"));
static const CDataEnumValue
    skDualStickCameraGyroY(NCOMPILE_TIME_CRC32::crc32guid("984969ab-82d2-45b8-ad42-7e0578c166fd"));
static const CDataEnumValue
    skDualStickCursorLock(NCOMPILE_TIME_CRC32::crc32guid("4ccc7e48-6caf-4c44-9b83-470dc3cc87a2"));
static const CDataEnumValue
    skDualStickCursorStickX(NCOMPILE_TIME_CRC32::crc32guid("4cbcda65-cdc4-475b-92b6-ba3731532d9a"));
static const CDataEnumValue
    skDualStickCursorStickY(NCOMPILE_TIME_CRC32::crc32guid("1f33e55e-e7db-4a8f-be47-39ba59f09e05"));
static const CDataEnumValue
    skDualStickCursorGyroX(NCOMPILE_TIME_CRC32::crc32guid("108f9e87-777b-4fad-92c5-841f9b0a9d85"));
static const CDataEnumValue
    skDualStickCursorGyroY(NCOMPILE_TIME_CRC32::crc32guid("b02bd0d6-3928-405d-a224-7e709f63ea43"));
static const CDataEnumValue
    skDualStickCameraPitchRecenter(NCOMPILE_TIME_CRC32::crc32guid("bfc93b5a-dca3-447f-9db6-8ce32c549c92"));
static const CDataEnumValue
    skDualStickJumpPitch(NCOMPILE_TIME_CRC32::crc32guid("95cb3ba9-cc92-4876-b63c-673d6e0058e9"));
static const CDataEnumValue skDualStickInvertX(NCOMPILE_TIME_CRC32::crc32guid("de04a73e-02bc-4d48-8cfe-b884916adb73"));
static const CDataEnumValue skDualStickInvertY(NCOMPILE_TIME_CRC32::crc32guid("25b70680-4fe8-4553-bc61-19a8be946812"));
static const CDataEnumValue
    skDualStickSpringBall(NCOMPILE_TIME_CRC32::crc32guid("9e496e35-6d57-4d88-8389-204b099de003"));
static const CDataEnumValue
    skPointerSwitchVisorBeam(NCOMPILE_TIME_CRC32::crc32guid("8891f2ec-5baa-40fe-b9c8-a817ce18b342"));
static const CDataEnumValue
    skPointerCameraStickX(NCOMPILE_TIME_CRC32::crc32guid("483dff84-0837-4a55-a3d5-9a460b6fe505"));
static const CDataEnumValue
    skPointerCameraStickY(NCOMPILE_TIME_CRC32::crc32guid("d0d9a6db-77ea-499d-9392-bfeb105d970e"));
static const CDataEnumValue
    skPointerCursorStickX(NCOMPILE_TIME_CRC32::crc32guid("b2d94d2e-18ea-405a-89b5-0560ce3ca179"));
static const CDataEnumValue
    skPointerCursorStickY(NCOMPILE_TIME_CRC32::crc32guid("8880f40c-a54a-46d7-b552-25fa325e9292"));
static const CDataEnumValue skPointerCursorLock(NCOMPILE_TIME_CRC32::crc32guid("05087b7a-d019-47a9-8898-861399e5bddf"));
static const CDataEnumValue
    skPointerCursorLockReset(NCOMPILE_TIME_CRC32::crc32guid("ec79cb28-c515-4afc-8c2e-c31dc49ce14f"));
static const CDataEnumValue
    skPointerCameraPitchRecenter(NCOMPILE_TIME_CRC32::crc32guid("f8c5dc2d-388a-4ab9-827b-c41c152b22e0"));
static const CDataEnumValue skPointerSpringBall(NCOMPILE_TIME_CRC32::crc32guid("75d05062-3617-4eaa-9915-9b18a99b2d1e"));
static const CDataEnumValue
    skHybridSwitchVisorBeam(NCOMPILE_TIME_CRC32::crc32guid("1d6ac9f9-5ecf-44e6-8592-1b13836e1586"));
static const CDataEnumValue
    skHybridCameraStickX(NCOMPILE_TIME_CRC32::crc32guid("2aba874e-a91f-4f1e-9a91-fc8db6aae864"));
static const CDataEnumValue
    skHybridCameraStickY(NCOMPILE_TIME_CRC32::crc32guid("df35da19-ea83-46ae-aafe-5df58d67fa2f"));
static const CDataEnumValue skHybridCameraGyroX(NCOMPILE_TIME_CRC32::crc32guid("0238cc03-0f22-4163-a389-25550b3e383e"));
static const CDataEnumValue skHybridCameraGyroY(NCOMPILE_TIME_CRC32::crc32guid("e672ebda-d8c2-4c27-aa49-e976b0fd2731"));
static const CDataEnumValue skHybridCursorLock(NCOMPILE_TIME_CRC32::crc32guid("d95be2d3-0f85-48dc-b5ed-57f7ae3cef55"));
static const CDataEnumValue skHybridCursorGyroX(NCOMPILE_TIME_CRC32::crc32guid("1b5e1470-5913-4e87-811c-2ac9923b9187"));
static const CDataEnumValue skHybridCursorGyroY(NCOMPILE_TIME_CRC32::crc32guid("6ceb2187-5043-4d84-92b5-14aee6243993"));
static const CDataEnumValue
    skHybridCameraPitchRecenter(NCOMPILE_TIME_CRC32::crc32guid("66d30a93-ad12-4f55-ad12-1794dee741ae"));
static const CDataEnumValue skHybridJumpPitch(NCOMPILE_TIME_CRC32::crc32guid("5a55744e-1fd6-4f58-a0ea-e1d9d893ecad"));
static const CDataEnumValue skHybridInvertX(NCOMPILE_TIME_CRC32::crc32guid("e989d083-3b0d-4124-8d4d-189ce2da3cd5"));
static const CDataEnumValue skHybridInvertY(NCOMPILE_TIME_CRC32::crc32guid("751f110f-9200-4e6b-96f8-546c066b1cca"));
static const CDataEnumValue skHybridSpringBall(NCOMPILE_TIME_CRC32::crc32guid("f2b15eb6-4878-46a6-bdf4-edd5c9971f44"));
static const CDataEnumValue
    skClassicSwitchVisorBeam(NCOMPILE_TIME_CRC32::crc32guid("8a6f1c92-2359-422b-871f-082cf2dbc242"));
static const CDataEnumValue skClassicSwapXY(NCOMPILE_TIME_CRC32::crc32guid("d68521b6-c696-4123-baf1-b265a8d84eef"));
static const CDataEnumValue
    skClassicLegacyMapButton(NCOMPILE_TIME_CRC32::crc32guid("9e08ab63-100e-4251-82e5-30419ffe0a4a"));
static const CDataEnumValue skClassicInvertX(NCOMPILE_TIME_CRC32::crc32guid("cb5b977d-51d8-426d-8ede-d0284c5c7155"));
static const CDataEnumValue skClassicInvertY(NCOMPILE_TIME_CRC32::crc32guid("260c195e-3df9-4301-85f3-dc75a11d3b3d"));
static const CDataEnumValue
    skClassicCameraStickX(NCOMPILE_TIME_CRC32::crc32guid("c5ab2d81-72ee-41b4-89c1-8f7a7c9c811f"));
static const CDataEnumValue skClassicSpringBall(NCOMPILE_TIME_CRC32::crc32guid("fb4cb376-7e74-4352-a332-e70e29f5a4bc"));
static const CDataEnumValue skCameraControls[] = { // by ECameraControl
    NCOMPILE_TIME_CRC32::crc32guid("83c9e1d9-7f1a-40bd-9be4-7e285c75fa4d"),
    NCOMPILE_TIME_CRC32::crc32guid("e187f5d4-94ba-44d9-a48d-e9673c5ed2b6"),
};
static const CDataEnumValue skSubtitleModes[] = { // by ESubtitleMode
    NCOMPILE_TIME_CRC32::crc32guid("b1fb2699-8004-4c06-85ab-4dc415780636"),
    NCOMPILE_TIME_CRC32::crc32guid("48434599-6c10-47d9-871c-cf83e93af2d9"),
    NCOMPILE_TIME_CRC32::crc32guid("f4e4b642-3603-4a19-870d-7df3ad94f49a"),
};
static const CDataEnumValue skLegacyMapButtons[] = { // by ELegacyMapButton
    NCOMPILE_TIME_CRC32::crc32guid("542057f5-08fd-4489-b1f7-4c0dbbe40140"),
    NCOMPILE_TIME_CRC32::crc32guid("a070f4fd-2099-4022-a27c-e89066afd186"),
    NCOMPILE_TIME_CRC32::crc32guid("8f44d47e-1848-4279-9769-bdbd411c1eaa"),
};
static const CDataEnumValue skGalleryItemStates[] = { // by EGalleryItemState, from 0
    NCOMPILE_TIME_CRC32::crc32guid("e0b8ed73-4780-4a5a-bedb-0c753602f88f"),
    NCOMPILE_TIME_CRC32::crc32guid("fda1bf88-a44b-43a1-a34a-17e6428f41ba"),
    NCOMPILE_TIME_CRC32::crc32guid("65a2391f-a7be-45b8-98f3-d983acd10069"),
};
PORT_TABLE(gallery_states, skGalleryItemStates)
static const CDataEnumValue skNarrationModes[] = { // by ENarrationMode
    NCOMPILE_TIME_CRC32::crc32guid("cbcd6149-a7e2-4329-a983-7bdefab714b5"),
    NCOMPILE_TIME_CRC32::crc32guid("10e5c30d-8353-4f3e-9726-a81a31d8e3b5"),
    NCOMPILE_TIME_CRC32::crc32guid("dc2dd44b-f40c-45c6-b564-90033be95788"),
    NCOMPILE_TIME_CRC32::crc32guid("26d78e8d-2cc0-41df-a1f9-0e31e67e69d5"),
};
static const CDataEnumValue skDualStickCursorLocks[] = { // by ECursorLock
    NCOMPILE_TIME_CRC32::crc32guid("f21c4fc0-06b8-4f92-a9d4-7deef1de785e"),
    NCOMPILE_TIME_CRC32::crc32guid("a534c447-7717-479d-bca2-e7539f74d761"),
    NCOMPILE_TIME_CRC32::crc32guid("983fb28a-9f55-43ca-b4ca-b931638f5c1e"),
    NCOMPILE_TIME_CRC32::crc32guid("dfc7cae3-32d7-4feb-af7f-b0eee3b8916a"),
};
static const CDataEnumValue skDualStickPitchRecenters[] = { // by ECameraPitchRecenter
    NCOMPILE_TIME_CRC32::crc32guid("a5f6e7c5-3a09-4157-b040-576cf2b20bb1"),
    NCOMPILE_TIME_CRC32::crc32guid("ae581bfc-6582-48d7-82df-c5d0baae9c77"),
    NCOMPILE_TIME_CRC32::crc32guid("b6c469a3-45b4-4b46-bec5-2c9fa288a42a"),
};
static const CDataEnumValue skPointerPitchRecenters[] = { // by ECameraPitchRecenter
    CDataEnumValue::Invalid(),
    NCOMPILE_TIME_CRC32::crc32guid("226f88fc-eecc-4f55-9bfa-6f4632f2066b"),
    NCOMPILE_TIME_CRC32::crc32guid("adf68b1e-1888-4960-9d0b-03110dfe5952"),
};
static const CDataEnumValue skHybridPitchRecenters[] = { // by ECameraPitchRecenter
    CDataEnumValue::Invalid(),
    NCOMPILE_TIME_CRC32::crc32guid("e29fea40-1b13-47f6-86e8-8f9c619d8eb1"),
    NCOMPILE_TIME_CRC32::crc32guid("de846d39-02f8-4626-9f92-846e8a94bba8"),
};
static const CDataEnumValue skClassicPitchRecenters[] = { // by ECameraPitchRecenter; nothing reads it
    CDataEnumValue::Invalid(),
    NCOMPILE_TIME_CRC32::crc32guid("d25e0a8e-04de-4f9f-908c-da1d5774f6d3"),
    NCOMPILE_TIME_CRC32::crc32guid("89aa1b3c-fe71-4f67-aaea-4ac45b67889d"),
};
static const CDataEnumValue skGalleryItems[] = { // by EGalleryItemsMP1
    NCOMPILE_TIME_CRC32::crc32guid("a53c9895-ca09-4ac8-ba9b-70573badda65"),
    NCOMPILE_TIME_CRC32::crc32guid("d497a1d3-b468-4ff2-bcf2-2b29d4e9534d"),
    NCOMPILE_TIME_CRC32::crc32guid("b0035ecc-4559-4ae2-bed4-682c9acc2616"),
    NCOMPILE_TIME_CRC32::crc32guid("1026457d-af19-4445-8f69-b0419fa3b4ba"),
    NCOMPILE_TIME_CRC32::crc32guid("ca41e830-bf15-4965-b5e6-c8eae8ad9da3"),
    NCOMPILE_TIME_CRC32::crc32guid("fea89ef3-21da-4c1b-bfa7-e9b78fcd762d"),
    NCOMPILE_TIME_CRC32::crc32guid("757e673f-8321-471f-9379-5cf498192870"),
    NCOMPILE_TIME_CRC32::crc32guid("227fb1c0-5c1d-476c-91c1-90ef9dd5e8cc"),
    NCOMPILE_TIME_CRC32::crc32guid("84f874de-26f4-4b5a-badd-e72d4abc70b3"),
    NCOMPILE_TIME_CRC32::crc32guid("e20a43f9-e27a-4532-ba5e-3e12716f236f"),
    NCOMPILE_TIME_CRC32::crc32guid("f4bb76c8-f95f-4ad3-bc63-ae372a222bb8"),
    NCOMPILE_TIME_CRC32::crc32guid("19003020-104e-44da-ab28-bb766566ef78"),
    NCOMPILE_TIME_CRC32::crc32guid("aa6863a7-0201-4b77-ad7e-4e683eae3f26"),
    NCOMPILE_TIME_CRC32::crc32guid("ca7142ea-2d64-4038-b8b2-21d5ecbdf508"),
    NCOMPILE_TIME_CRC32::crc32guid("cb7683a7-4799-4e0d-b5a6-79cc65b7d04d"),
    NCOMPILE_TIME_CRC32::crc32guid("b8465acd-6f49-4f57-b976-3f279f1a849d"),
    NCOMPILE_TIME_CRC32::crc32guid("467ecd69-dd6f-45fa-9402-65d82a67a387"),
    NCOMPILE_TIME_CRC32::crc32guid("bfff8f6e-a6e5-4d22-a17f-fd4bf4a29f27"),
    NCOMPILE_TIME_CRC32::crc32guid("4b3f0887-ccc6-4c79-94c3-e6a6f5a46532"),
    NCOMPILE_TIME_CRC32::crc32guid("a80675af-5e30-4644-9a6c-b60c628bd9ec"),
    NCOMPILE_TIME_CRC32::crc32guid("bcdf7494-ce65-43f8-b2ac-d9743c4f3dfe"),
    NCOMPILE_TIME_CRC32::crc32guid("3692d3dc-9689-4764-9346-938b1b03f1f3"),
    NCOMPILE_TIME_CRC32::crc32guid("cdd73464-b30b-444e-a104-cad1ea4d563f"),
    NCOMPILE_TIME_CRC32::crc32guid("7bc002f8-f613-4877-ac58-b98dc3cca925"),
    NCOMPILE_TIME_CRC32::crc32guid("eb4f4ddb-dd5d-4496-8766-a146fdad9d1d"),
    NCOMPILE_TIME_CRC32::crc32guid("7bf49344-2497-4ca4-aa90-d9ede4ef2aa3"),
    NCOMPILE_TIME_CRC32::crc32guid("ab80da90-7fca-420a-b5c7-ecc33e17d617"),
    NCOMPILE_TIME_CRC32::crc32guid("abdbb235-af4e-496f-9cae-8f695dcb44ad"),
    NCOMPILE_TIME_CRC32::crc32guid("f488898d-89c0-40ac-94e8-20e7aa370d89"),
    NCOMPILE_TIME_CRC32::crc32guid("0943b5c3-1c55-4a4e-a4f9-04012d6a228e"),
    NCOMPILE_TIME_CRC32::crc32guid("8f68244a-30f3-4d57-a84d-f0f2a16a8f1d"),
    NCOMPILE_TIME_CRC32::crc32guid("8b69c00e-7330-46d6-ad96-70301e564a52"),
    NCOMPILE_TIME_CRC32::crc32guid("5827ca80-a616-45d1-8f57-66f0579317be"),
    NCOMPILE_TIME_CRC32::crc32guid("d1f5dc2e-b4cc-488f-9f03-89516cbc0d8d"),
    NCOMPILE_TIME_CRC32::crc32guid("fa43223a-01d5-47eb-81b2-95be2f81a948"),
    NCOMPILE_TIME_CRC32::crc32guid("09d3a4e6-6abd-457a-a072-5f6c14efddea"),
    NCOMPILE_TIME_CRC32::crc32guid("e262a74c-7eaa-4411-84b1-555169be52d7"),
    NCOMPILE_TIME_CRC32::crc32guid("4eda8420-f9c8-4236-98f4-25d369df0219"),
    NCOMPILE_TIME_CRC32::crc32guid("21d3e9f2-9808-423a-8402-e750767f6dd2"),
    NCOMPILE_TIME_CRC32::crc32guid("0aca02b8-f3e6-457a-ba42-d5321f16bcec"),
    NCOMPILE_TIME_CRC32::crc32guid("9b286891-53fd-4543-87ce-a800a93a3150"),
    NCOMPILE_TIME_CRC32::crc32guid("198917e3-8bce-464f-a0fe-0ffc219d6552"),
    NCOMPILE_TIME_CRC32::crc32guid("d25d4960-c6bf-42d3-bdf9-a601548aa08d"),
    NCOMPILE_TIME_CRC32::crc32guid("0aee39f9-78f0-4e86-9a43-fd5a262d57a7"),
    NCOMPILE_TIME_CRC32::crc32guid("732f96d4-b8ad-42f2-b29c-9e0c8e694ce5"),
    NCOMPILE_TIME_CRC32::crc32guid("0744cebf-16a8-45a2-88f5-d5ca4ce794d0"),
    NCOMPILE_TIME_CRC32::crc32guid("705ef789-cb80-438f-b718-8346d9c28a9c"),
    NCOMPILE_TIME_CRC32::crc32guid("5128a3aa-14af-4aba-970d-2ebd43031067"),
    NCOMPILE_TIME_CRC32::crc32guid("90d0f49c-8e19-4ee8-adbe-c1dad0a066df"),
    NCOMPILE_TIME_CRC32::crc32guid("d0023ca8-bc18-41d4-a81a-55e0483c8870"),
    NCOMPILE_TIME_CRC32::crc32guid("8f7b46e9-c973-4d1f-9a84-55a25ae86cae"),
    NCOMPILE_TIME_CRC32::crc32guid("09122f10-1f18-4d30-8799-2cbbcfaadc00"),
    NCOMPILE_TIME_CRC32::crc32guid("65bbbb36-9239-45bb-b48f-90baa456f485"),
    NCOMPILE_TIME_CRC32::crc32guid("949751af-632a-432b-a17a-e1003c2e87c7"),
    NCOMPILE_TIME_CRC32::crc32guid("ab817f93-6521-4ffe-8af7-138150ea9241"),
    NCOMPILE_TIME_CRC32::crc32guid("08b9e1f9-0def-4978-8404-b10add345702"),
    NCOMPILE_TIME_CRC32::crc32guid("ea96449a-91d4-4347-931a-b131f464b6bf"),
    NCOMPILE_TIME_CRC32::crc32guid("ab69641f-ecc9-49f2-a220-e8eb8f0814dc"),
    NCOMPILE_TIME_CRC32::crc32guid("71daab70-045d-494a-a8f9-42d66ad968ca"),
    NCOMPILE_TIME_CRC32::crc32guid("0ca95e39-337c-4e66-8e0b-f90257b99203"),
    NCOMPILE_TIME_CRC32::crc32guid("a8fe3083-5f51-4773-969b-043671449311"),
};
PORT_TABLE(gallery_items, skGalleryItems)

CGameOptionsMP1::CGameOptionsMP1()
: mGalleryItems(NGalleryItemsMP1::kGI_Max, NGalleryItemsMP1::kGIS_Invalid)
, mSfxVolume(100)
, mMusicVolume(100)
, mNarrationMode(kNM_Invalid)
, mSubtitleMode(kSM_Invalid)
, mHudAlpha(255)
, mIsHelmetOn(false)
, mIsHudLag(false)
, mIsRedundantHintSystem(false)
, mIsExtrasAlertsOn(false)
, mIsEnglishHud(false)
, mColorAssistMode(CTrilogyUtilMPT::kCAM_Off)
, mColorAssistStrength(CTrilogyUtilMPT::kCAS_Default)
, mControlScheme(kCS_DualStick)
, mIsSwitchVisorBeamControls(kCS_Max, false)
, mIsSwapBeamMissile(false)
, mCameraControl(kCC_Invalid)
, mCursorLocks(kCS_Max, kCL_Invalid)
, mCameraPitchRecenters(kCS_Max, kCPR_Invalid)
, mIsJumpPitch(kCS_Max, false)
, mIsInvertX(kCS_Max, false)
, mIsInvertY(kCS_Max, false)
, mIsCursorLockReset(false)
, mIsSwapXY(false)
, mLegacyMapButton(kLMB_Invalid)
, mCameraStickSensitivities(kCS_Max, CVector2f::skZeroVector)
, mCameraGyroSensitivities(kCS_Max, CVector2f::skZeroVector)
, mCursorStickSensitivities(kCS_Max, CVector2f::skZeroVector)
, mCursorGyroSensitivities(kCS_Max, CVector2f::skZeroVector)
, mSpringBallSensitivities(kCS_Max, 0.0f)
, mRestoreDisplayDefaults(false)
, mRestoreSoundDefaults(false)
, mRestoreControlDefaults(false)
, mChanged(false) {}

CGameOptionsMP1::CGameOptionsMP1(CInputStream& in, uint version)
: mGalleryItems(NGalleryItemsMP1::kGI_Max, NGalleryItemsMP1::kGIS_Invalid)
, mSfxVolume(100)
, mMusicVolume(100)
, mNarrationMode(kNM_Invalid)
, mSubtitleMode(kSM_Invalid)
, mHudAlpha(255)
, mIsHelmetOn(false)
, mIsHudLag(false)
, mIsRedundantHintSystem(false)
, mIsExtrasAlertsOn(false)
, mIsEnglishHud(false)
, mColorAssistMode(CTrilogyUtilMPT::kCAM_Off)
, mColorAssistStrength(CTrilogyUtilMPT::kCAS_Default)
, mControlScheme(kCS_DualStick)
, mIsSwitchVisorBeamControls(kCS_Max, false)
, mIsSwapBeamMissile(false)
, mCameraControl(kCC_Invalid)
, mCursorLocks(kCS_Max, kCL_Invalid)
, mCameraPitchRecenters(kCS_Max, kCPR_Invalid)
, mIsJumpPitch(kCS_Max, false)
, mIsInvertX(kCS_Max, false)
, mIsInvertY(kCS_Max, false)
, mIsCursorLockReset(false)
, mIsSwapXY(false)
, mLegacyMapButton(kLMB_Invalid)
, mCameraStickSensitivities(kCS_Max, CVector2f::skZeroVector)
, mCameraGyroSensitivities(kCS_Max, CVector2f::skZeroVector)
, mCursorStickSensitivities(kCS_Max, CVector2f::skZeroVector)
, mCursorGyroSensitivities(kCS_Max, CVector2f::skZeroVector)
, mSpringBallSensitivities(kCS_Max, 0.0f)
, mRestoreDisplayDefaults(false)
, mRestoreSoundDefaults(false)
, mRestoreControlDefaults(false)
, mChanged(false) {}

void CGameOptionsMP1::PutTo(COutputStream& out) const {}

void CGameOptionsMP1::RestoreDefaults() {
  RestoreDisplayDefaults();
  RestoreSoundDefaults();
  RestoreControlDefaults();
  ApplyOptions();
}

void CGameOptionsMP1::RestoreControlDefaults() { mRestoreControlDefaults = true; }

void CGameOptionsMP1::RestoreDisplayDefaults() { mRestoreDisplayDefaults = true; }

void CGameOptionsMP1::RestoreSoundDefaults() { mRestoreSoundDefaults = true; }

void CGameOptionsMP1::ApplyOptions() {
  const bool changed = mChanged;
  SetSfxVolume(mSfxVolume);
  SetMusicVolume(mMusicVolume);
  mChanged = changed;
}

void CGameOptionsMP1::SetSfxVolume(int volume) {
  mSfxVolume = volume;
  CAudioManager::SetSoundEffectsVolume(NAxal::ConvertMIDICCToScale(uchar(volume * 127 / 100)));
  mChanged = true;
}

void CGameOptionsMP1::SetMusicVolume(int volume) {
  mMusicVolume = volume;
  CAudioManager::SetMusicVolume(NAxal::ConvertMIDICCToScale(uchar(volume * 127 / 100)));
  mChanged = true;
}

float CGameOptionsMP1::GetSfxVolumeF() const { return float(mSfxVolume) * 0.01f; }

void CGameOptionsMP1::SetSfxVolumeF(float volume) {
  SetSfxVolume(int(__builtin_floorf(volume * 100.0f + 0.5f)));
}

float CGameOptionsMP1::GetMusicVolumeF() const { return float(mMusicVolume) * 0.01f; }

void CGameOptionsMP1::SetMusicVolumeF(float volume) {
  SetMusicVolume(int(__builtin_floorf(volume * 100.0f + 0.5f)));
}

void CGameOptionsMP1::SetNarrationMode(ENarrationMode mode) {
  if (mode == kNM_ForRegion) {
    switch (COsContext::GetRegion()) {
    case COsContext::kRE_America:
      mode = kNM_Off;
      break;
    case COsContext::kRE_Japan:
    case COsContext::kRE_China:
    case COsContext::kRE_Korea:
      mode = kNM_Japanese;
      break;
    default:
      mode = kNM_On;
      break;
    }
  }
  mNarrationMode = mode;
  mChanged = true;
}

void CGameOptionsMP1::SetSubtitleMode(ESubtitleMode mode) {
  if (mode == kSM_ForLanguage) {
    switch (COsContext::GetLanguage()) {
    case COsContext::kLA_Japanese:
    case COsContext::kLA_English:
    case COsContext::kLA_SimplifiedChinese:
    case COsContext::kLA_TraditionalChinese:
    case COsContext::kLA_Korean:
      mode = kSM_Off;
      break;
    default:
      mode = kSM_On;
      break;
    }
  }
  mSubtitleMode = mode;
  mChanged = true;
}

float CGameOptionsMP1::GetHudAlphaF() const { return float(mHudAlpha) * (1.0f / 255.0f); }

void CGameOptionsMP1::SetHudAlpha(int alpha) {
  mHudAlpha = alpha;
  mChanged = true;
}

void CGameOptionsMP1::SetHudAlphaF(float alpha) {
  SetHudAlpha(int(__builtin_floorf(alpha * 255.0f + 0.5f)));
}

void CGameOptionsMP1::SetIsHelmetOn(bool on) {
  mIsHelmetOn = on;
  mChanged = true;
}

void CGameOptionsMP1::SetIsHudLag(bool on) {
  mIsHudLag = on;
  mChanged = true;
}

void CGameOptionsMP1::SetIsRedundantHintSystem(bool on) {
  mIsRedundantHintSystem = on;
  mChanged = true;
}

void CGameOptionsMP1::SetIsExtrasAlertsOn(bool on) {
  mIsExtrasAlertsOn = on;
  mChanged = true;
}

void CGameOptionsMP1::SetIsEnglishHud(bool on) {
  mIsEnglishHud = on;
  mChanged = true;
}

bool CGameOptionsMP1::IsGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1 item) const {
  return mGalleryItems[item] > 0;
}

void CGameOptionsMP1::SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1 item,
                                               NGalleryItemsMP1::EGalleryItemState state) {
  mGalleryItems[item] = state;
  mChanged = true;
}

void CGameOptionsMP1::SetColorAssistMode(CTrilogyUtilMPT::EColorAssistMode mode) {
  mColorAssistMode = mode;
  mChanged = true;
}

void CGameOptionsMP1::SetColorAssistStrength(CTrilogyUtilMPT::EColorAssistStrength strength) {
  mColorAssistStrength = strength;
  mChanged = true;
}

void CGameOptionsMP1::SetCurrentControllerScheme(EControlScheme scheme) {
  mControlScheme = scheme;
  mChanged = true;
}

bool CGameOptionsMP1::GetIsSwitchVisorBeamControls(EControlScheme scheme) const {
  return scheme != kCS_Invalid && mIsSwitchVisorBeamControls[scheme];
}

void CGameOptionsMP1::SetIsSwitchVisorBeamControls(EControlScheme scheme, bool on) {
  if (scheme != kCS_Invalid) {
    mIsSwitchVisorBeamControls.set(scheme, on);
    mChanged = true;
  }
}

bool CGameOptionsMP1::GetIsSwapBeamMissile(EControlScheme scheme) const {
  return scheme == kCS_DualStick && mIsSwapBeamMissile;
}

void CGameOptionsMP1::SetIsSwapBeamMissile(EControlScheme scheme, bool on) {
  if (scheme == kCS_DualStick) {
    mIsSwapBeamMissile = on;
    mChanged = true;
  }
}

CGameOptionsMP1::ECameraControl CGameOptionsMP1::GetCameraControl(EControlScheme scheme) const {
  return scheme == kCS_DualStick ? mCameraControl : kCC_Invalid;
}

void CGameOptionsMP1::SetCameraControl(EControlScheme scheme, ECameraControl control) {
  if (scheme == kCS_DualStick) {
    mCameraControl = control;
    mChanged = true;
  }
}

CGameOptionsMP1::ECursorLock CGameOptionsMP1::GetCursorLock(EControlScheme scheme) const {
  return scheme != kCS_Invalid && scheme != kCS_Classic ? mCursorLocks[scheme] : kCL_Invalid;
}

void CGameOptionsMP1::SetCursorLock(EControlScheme scheme, ECursorLock lock) {
  if (scheme != kCS_Invalid && scheme != kCS_Classic) {
    mCursorLocks[scheme] = lock;
    mChanged = true;
  }
}

CGameOptionsMP1::ECameraPitchRecenter
CGameOptionsMP1::GetCameraPitchRecenter(EControlScheme scheme) const {
  return scheme != kCS_Invalid ? mCameraPitchRecenters[scheme] : kCPR_Invalid;
}

void CGameOptionsMP1::SetCameraPitchRecenter(EControlScheme scheme, ECameraPitchRecenter recenter) {
  if (scheme != kCS_Invalid) {
    mCameraPitchRecenters[scheme] = recenter;
    mChanged = true;
  }
}

bool CGameOptionsMP1::GetIsJumpPitch(EControlScheme scheme) const {
  return (scheme == kCS_DualStick || scheme == kCS_Hybrid) && mIsJumpPitch[scheme];
}

void CGameOptionsMP1::SetIsJumpPitch(EControlScheme scheme, bool on) {
  if (scheme == kCS_DualStick || scheme == kCS_Hybrid) {
    mIsJumpPitch.set(scheme, on);
    mChanged = true;
  }
}

bool CGameOptionsMP1::GetIsInvertX(EControlScheme scheme) const {
  return scheme != kCS_Invalid && scheme != kCS_Pointer && mIsInvertX[scheme];
}

void CGameOptionsMP1::SetIsInvertX(EControlScheme scheme, bool on) {
  if (scheme != kCS_Invalid && scheme != kCS_Pointer) {
    mIsInvertX.set(scheme, on);
    mChanged = true;
  }
}

bool CGameOptionsMP1::GetIsInvertY(EControlScheme scheme) const {
  return scheme != kCS_Invalid && scheme != kCS_Pointer && mIsInvertY[scheme];
}

void CGameOptionsMP1::SetIsInvertY(EControlScheme scheme, bool on) {
  if (scheme != kCS_Invalid && scheme != kCS_Pointer) {
    mIsInvertY.set(scheme, on);
    mChanged = true;
  }
}

bool CGameOptionsMP1::GetIsCursorLockReset(EControlScheme scheme) const {
  return scheme == kCS_Pointer && mIsCursorLockReset;
}

void CGameOptionsMP1::SetIsCursorLockReset(EControlScheme scheme, bool on) {
  if (scheme == kCS_Pointer) {
    mIsCursorLockReset = on;
    mChanged = true;
  }
}

bool CGameOptionsMP1::GetIsSwapXY(EControlScheme scheme) const {
  return scheme == kCS_Classic && mIsSwapXY;
}

void CGameOptionsMP1::SetIsSwapXY(EControlScheme scheme, bool on) {
  if (scheme == kCS_Classic) {
    mIsSwapXY = on;
    mChanged = true;
  }
}

CGameOptionsMP1::ELegacyMapButton
CGameOptionsMP1::GetLegacyMapButton(EControlScheme scheme) const {
  return scheme == kCS_Classic ? mLegacyMapButton : kLMB_Invalid;
}

void CGameOptionsMP1::SetLegacyMapButton(EControlScheme scheme, ELegacyMapButton button) {
  if (scheme == kCS_Classic) {
    mLegacyMapButton = button;
    mChanged = true;
  }
}

const CVector2f& CGameOptionsMP1::GetControlSensitivity(EControlScheme scheme,
                                                        ESensitivityType type) const {
  switch (type) {
  case kST_CameraStick:
    return GetCameraStickSensitivity(scheme);
  case kST_CameraGyro:
    return GetCameraGyroSensitivity(scheme);
  case kST_CursorStick:
    return GetCursorStickSensitivity(scheme);
  case kST_CursorGyro:
    return GetCursorGyroSensitivity(scheme);
  }
  return CVector2f::skZeroVector;
}

const CVector2f& CGameOptionsMP1::GetCameraStickSensitivity(EControlScheme scheme) const {
  return scheme != kCS_Invalid ? mCameraStickSensitivities[scheme] : CVector2f::skZeroVector;
}

const CVector2f& CGameOptionsMP1::GetCameraGyroSensitivity(EControlScheme scheme) const {
  return scheme == kCS_DualStick || scheme == kCS_Hybrid ? mCameraGyroSensitivities[scheme]
                                                         : CVector2f::skZeroVector;
}

const CVector2f& CGameOptionsMP1::GetCursorStickSensitivity(EControlScheme scheme) const {
  return scheme == kCS_DualStick || scheme == kCS_Pointer ? mCursorStickSensitivities[scheme]
                                                          : CVector2f::skZeroVector;
}

const CVector2f& CGameOptionsMP1::GetCursorGyroSensitivity(EControlScheme scheme) const {
  return scheme == kCS_DualStick || scheme == kCS_Hybrid ? mCursorGyroSensitivities[scheme]
                                                         : CVector2f::skZeroVector;
}

void CGameOptionsMP1::SetControlSensitivity(EControlScheme scheme, ESensitivityType type, int axis,
                                            float value) {
  switch (type) {
  case kST_CameraStick:
    SetCameraStickSensitivity(scheme, axis, value);
    break;
  case kST_CameraGyro:
    SetCameraGyroSensitivity(scheme, axis, value);
    break;
  case kST_CursorStick:
    SetCursorStickSensitivity(scheme, axis, value);
    break;
  case kST_CursorGyro:
    SetCursorGyroSensitivity(scheme, axis, value);
    break;
  }
}

void CGameOptionsMP1::SetCameraStickSensitivity(EControlScheme scheme, int axis, float value) {
  if (scheme != kCS_Invalid) {
    mCameraStickSensitivities[scheme][axis] = value;
    mChanged = true;
  }
}

void CGameOptionsMP1::SetCameraGyroSensitivity(EControlScheme scheme, int axis, float value) {
  if (scheme == kCS_DualStick || scheme == kCS_Hybrid) {
    mCameraGyroSensitivities[scheme][axis] = value;
    mChanged = true;
  }
}

void CGameOptionsMP1::SetCursorStickSensitivity(EControlScheme scheme, int axis, float value) {
  if (scheme == kCS_DualStick || scheme == kCS_Pointer) {
    mCursorStickSensitivities[scheme][axis] = value;
    mChanged = true;
  }
}

void CGameOptionsMP1::SetCursorGyroSensitivity(EControlScheme scheme, int axis, float value) {
  if (scheme == kCS_DualStick || scheme == kCS_Hybrid) {
    mCursorGyroSensitivities[scheme][axis] = value;
    mChanged = true;
  }
}

float CGameOptionsMP1::GetSpringBallSensitivity(EControlScheme scheme) const {
  return scheme != kCS_Invalid ? mSpringBallSensitivities[scheme] : 0.0f;
}

void CGameOptionsMP1::SetSpringBallSensitivity(EControlScheme scheme, float value) {
  if (scheme != kCS_Invalid) {
    mSpringBallSensitivities[scheme] = value;
    mChanged = true;
  }
}

float CGameOptionsMP1::GetCameraSpeed() const {
  switch (mControlScheme) {
  case kCS_DualStick:
  case kCS_Pointer:
  case kCS_Hybrid: {
    const CVector2f& sensitivity = mCameraStickSensitivities[mControlScheme];
    return sensitivity.GetX() >= sensitivity.GetY() ? sensitivity.GetX() : sensitivity.GetY();
  }
  case kCS_Classic:
    return 1.0f;
  default:
    return 0.0f;
  }
}

template < typename T, int N >
static inline T FindValue(const CDataEnumValue (&values)[N], const CDataEnumValue& value) {
  for (int i = 0; i < N; ++i) {
    if (values[i].GetId() == value.GetId()) {
      return T(i);
    }
  }
  return T(-1);
}

static inline CGameOptionsMP1::EControlScheme FindScheme(CDataEnumValue scheme) {
  switch (scheme.GetId()) {
  case skDualStickId:
    return CGameOptionsMP1::kCS_DualStick;
  case skPointerId:
    return CGameOptionsMP1::kCS_Pointer;
  case skHybridId:
    return CGameOptionsMP1::kCS_Hybrid;
  case skClassicId:
    return CGameOptionsMP1::kCS_Classic;
  default:
    return CGameOptionsMP1::kCS_Invalid;
  }
}

static inline CGameOptionsMP1::ECursorLock GyroCursorLock(bool on) {
  return on ? CGameOptionsMP1::kCL_Gyro : CGameOptionsMP1::kCL_Off;
}

void CGameOptionsMP1::SyncWithBaseGameOptions(const CGameOptions& options) {
  SetSfxVolumeF(options.GetRealValue(skSfxVolume));
  SetMusicVolumeF(options.GetRealValue(skMusicVolume));
  SetNarrationMode(FindValue< ENarrationMode >(skNarrationModes, options.GetEnumValue(skNarration)));
  SetSubtitleMode(FindValue< ESubtitleMode >(skSubtitleModes, options.GetEnumValue(skSubtitles)));
  SetColorAssistMode(CTrilogyUtilMPT::ConvertColorAssistModeToEnum(
      options.GetEnumValue(CTrilogyUtilMPT::GetColorAssistModeDataEnum())));
  SetColorAssistStrength(CTrilogyUtilMPT::ConvertColorAssistStrengthToEnum(
      options.GetEnumValue(CTrilogyUtilMPT::GetColorAssistStrengthDataEnum())));
  SetHudAlphaF(options.GetRealValue(skHudAlpha));
  SetIsHelmetOn(options.GetBoolValue(skHelmet));
  SetIsHudLag(options.GetBoolValue(skHudLag));
  SetIsRedundantHintSystem(options.GetBoolValue(skHintSystem));
  SetIsExtrasAlertsOn(options.GetBoolValue(skExtrasAlerts));
  SetIsEnglishHud(options.GetBoolValue(skEnglishHud));
  SetCurrentControllerScheme(FindScheme(options.GetEnumValue(skControlScheme)));
  SetIsSwitchVisorBeamControls(kCS_DualStick, options.GetBoolValue(skDualStickSwitchVisorBeam));
  SetIsSwapBeamMissile(kCS_DualStick, options.GetBoolValue(skDualStickSwapBeamMissile));
  SetCameraControl(kCS_DualStick, FindValue< ECameraControl >(skCameraControls, options.GetEnumValue(skDualStickCameraControl)));
  SetCameraStickSensitivity(kCS_DualStick, 0, options.GetRealValue(skDualStickCameraStickX));
  SetCameraStickSensitivity(kCS_DualStick, 1, options.GetRealValue(skDualStickCameraStickY));
  SetCameraGyroSensitivity(kCS_DualStick, 0, options.GetRealValue(skDualStickCameraGyroX));
  SetCameraGyroSensitivity(kCS_DualStick, 1, options.GetRealValue(skDualStickCameraGyroY));
  SetCursorLock(kCS_DualStick, FindValue< ECursorLock >(skDualStickCursorLocks, options.GetEnumValue(skDualStickCursorLock)));
  SetCursorStickSensitivity(kCS_DualStick, 0, options.GetRealValue(skDualStickCursorStickX));
  SetCursorStickSensitivity(kCS_DualStick, 1, options.GetRealValue(skDualStickCursorStickY));
  SetCursorGyroSensitivity(kCS_DualStick, 0, options.GetRealValue(skDualStickCursorGyroX));
  SetCursorGyroSensitivity(kCS_DualStick, 1, options.GetRealValue(skDualStickCursorGyroY));
  SetCameraPitchRecenter(kCS_DualStick, FindValue< ECameraPitchRecenter >(skDualStickPitchRecenters,
                                                                       options.GetEnumValue(skDualStickCameraPitchRecenter)));
  SetIsJumpPitch(kCS_DualStick, options.GetBoolValue(skDualStickJumpPitch));
  SetIsInvertX(kCS_DualStick, options.GetBoolValue(skDualStickInvertX));
  SetIsInvertY(kCS_DualStick, options.GetBoolValue(skDualStickInvertY));
  SetSpringBallSensitivity(kCS_DualStick, options.GetRealValue(skDualStickSpringBall));
  SetIsSwitchVisorBeamControls(kCS_Pointer, options.GetBoolValue(skPointerSwitchVisorBeam));
  SetCameraStickSensitivity(kCS_Pointer, 0, options.GetRealValue(skPointerCameraStickX));
  SetCameraStickSensitivity(kCS_Pointer, 1, options.GetRealValue(skPointerCameraStickY));
  SetCursorStickSensitivity(kCS_Pointer, 0, options.GetRealValue(skPointerCursorStickX));
  SetCursorStickSensitivity(kCS_Pointer, 1, options.GetRealValue(skPointerCursorStickY));
  SetCursorLock(kCS_Pointer, GyroCursorLock(options.GetBoolValue(skPointerCursorLock)));
  SetIsCursorLockReset(kCS_Pointer, options.GetBoolValue(skPointerCursorLockReset));
  SetCameraPitchRecenter(kCS_Pointer, FindValue< ECameraPitchRecenter >(skPointerPitchRecenters,
                                                                       options.GetEnumValue(skPointerCameraPitchRecenter)));
  SetSpringBallSensitivity(kCS_Pointer, options.GetRealValue(skPointerSpringBall));
  SetIsSwitchVisorBeamControls(kCS_Hybrid, options.GetBoolValue(skHybridSwitchVisorBeam));
  SetCameraStickSensitivity(kCS_Hybrid, 0, options.GetRealValue(skHybridCameraStickX));
  SetCameraStickSensitivity(kCS_Hybrid, 1, options.GetRealValue(skHybridCameraStickY));
  SetCameraGyroSensitivity(kCS_Hybrid, 0, options.GetRealValue(skHybridCameraGyroX));
  SetCameraGyroSensitivity(kCS_Hybrid, 1, options.GetRealValue(skHybridCameraGyroY));
  SetCursorLock(kCS_Hybrid, GyroCursorLock(options.GetBoolValue(skHybridCursorLock)));
  SetCursorGyroSensitivity(kCS_Hybrid, 0, options.GetRealValue(skHybridCursorGyroX));
  SetCursorGyroSensitivity(kCS_Hybrid, 1, options.GetRealValue(skHybridCursorGyroY));
  SetCameraPitchRecenter(kCS_Hybrid, FindValue< ECameraPitchRecenter >(skHybridPitchRecenters,
                                                                       options.GetEnumValue(skHybridCameraPitchRecenter)));
  SetIsJumpPitch(kCS_Hybrid, options.GetBoolValue(skHybridJumpPitch));
  SetIsInvertX(kCS_Hybrid, options.GetBoolValue(skHybridInvertX));
  SetIsInvertY(kCS_Hybrid, options.GetBoolValue(skHybridInvertY));
  SetSpringBallSensitivity(kCS_Hybrid, options.GetRealValue(skHybridSpringBall));
  SetIsSwitchVisorBeamControls(kCS_Classic, options.GetBoolValue(skClassicSwitchVisorBeam));
  SetIsSwapXY(kCS_Classic, options.GetBoolValue(skClassicSwapXY));
  SetLegacyMapButton(kCS_Classic, FindValue< ELegacyMapButton >(skLegacyMapButtons, options.GetEnumValue(skClassicLegacyMapButton)));
  SetIsInvertX(kCS_Classic, options.GetBoolValue(skClassicInvertX));
  SetIsInvertY(kCS_Classic, options.GetBoolValue(skClassicInvertY));
  SetCameraStickSensitivity(kCS_Classic, 0, options.GetRealValue(skClassicCameraStickX));
  SetSpringBallSensitivity(kCS_Classic, options.GetRealValue(skClassicSpringBall));
  for (int i = 0; i < NGalleryItemsMP1::kGI_Max; ++i) {
    SetGalleryItemSelectable(NGalleryItemsMP1::EGalleryItemsMP1(i), FindValue< NGalleryItemsMP1::EGalleryItemState >(
                                                                        skGalleryItemStates,
                                                                        options.GetEnumValue(skGalleryItems[i])));
  }
  mChanged = false;
}

void CGameOptionsMP1::PushToBaseGameOptions(CGameOptions& options) {
  bool restored = false;
  if (mRestoreDisplayDefaults) {
    options.RestoreRealDefault(skHudAlpha);
    options.RestoreBoolDefault(skHelmet);
    options.RestoreBoolDefault(skHudLag);
    options.RestoreBoolDefault(skEnglishHud);
    options.RestoreBoolDefault(skHintSystem);
    options.RestoreBoolDefault(skExtrasAlerts);
    options.RestoreEnumDefault(CTrilogyUtilMPT::GetColorAssistModeDataEnum());
    options.RestoreEnumDefault(CTrilogyUtilMPT::GetColorAssistStrengthDataEnum());
    mRestoreDisplayDefaults = false;
    restored = true;
  }
  if (mRestoreSoundDefaults) {
    options.RestoreRealDefault(skSfxVolume);
    options.RestoreRealDefault(skMusicVolume);
    options.RestoreEnumDefault(skNarration);
    options.RestoreEnumDefault(skSubtitles);
    mRestoreSoundDefaults = false;
    restored = true;
  }
  if (mRestoreControlDefaults) {
    switch (mControlScheme) {
    case kCS_DualStick:
      options.RestoreBoolDefault(skDualStickSwitchVisorBeam);
      options.RestoreBoolDefault(skDualStickSwapBeamMissile);
      options.RestoreEnumDefault(skDualStickCameraControl);
      options.RestoreRealDefault(skDualStickCameraStickX);
      options.RestoreRealDefault(skDualStickCameraStickY);
      options.RestoreRealDefault(skDualStickCameraGyroX);
      options.RestoreRealDefault(skDualStickCameraGyroY);
      options.RestoreEnumDefault(skDualStickCursorLock);
      options.RestoreRealDefault(skDualStickCursorStickX);
      options.RestoreRealDefault(skDualStickCursorStickY);
      options.RestoreRealDefault(skDualStickCursorGyroX);
      options.RestoreRealDefault(skDualStickCursorGyroY);
      options.RestoreEnumDefault(skDualStickCameraPitchRecenter);
      options.RestoreBoolDefault(skDualStickJumpPitch);
      options.RestoreBoolDefault(skDualStickInvertX);
      options.RestoreBoolDefault(skDualStickInvertY);
      options.RestoreRealDefault(skDualStickSpringBall);
      break;
    case kCS_Pointer:
      options.RestoreBoolDefault(skPointerSwitchVisorBeam);
      options.RestoreRealDefault(skPointerCameraStickX);
      options.RestoreRealDefault(skPointerCameraStickY);
      options.RestoreRealDefault(skPointerCursorStickX);
      options.RestoreRealDefault(skPointerCursorStickY);
      options.RestoreBoolDefault(skPointerCursorLock);
      options.RestoreBoolDefault(skPointerCursorLockReset);
      options.RestoreEnumDefault(skPointerCameraPitchRecenter);
      options.RestoreRealDefault(skPointerSpringBall);
      break;
    case kCS_Hybrid:
      options.RestoreBoolDefault(skHybridSwitchVisorBeam);
      options.RestoreRealDefault(skHybridCameraStickX);
      options.RestoreRealDefault(skHybridCameraStickY);
      options.RestoreRealDefault(skHybridCameraGyroX);
      options.RestoreRealDefault(skHybridCameraGyroY);
      options.RestoreBoolDefault(skHybridCursorLock);
      options.RestoreRealDefault(skHybridCursorGyroX);
      options.RestoreRealDefault(skHybridCursorGyroY);
      options.RestoreEnumDefault(skHybridCameraPitchRecenter);
      options.RestoreBoolDefault(skHybridJumpPitch);
      options.RestoreBoolDefault(skHybridInvertX);
      options.RestoreBoolDefault(skHybridInvertY);
      options.RestoreRealDefault(skHybridSpringBall);
      break;
    case kCS_Classic:
      options.RestoreBoolDefault(skClassicSwitchVisorBeam);
      options.RestoreBoolDefault(skClassicSwapXY);
      options.RestoreEnumDefault(skClassicLegacyMapButton);
      options.RestoreBoolDefault(skClassicInvertX);
      options.RestoreBoolDefault(skClassicInvertY);
      options.RestoreRealDefault(skClassicCameraStickX);
      options.RestoreRealDefault(skClassicSpringBall);
      break;
    default:
      break;
    }
    mRestoreControlDefaults = false;
    restored = true;
  }
  if (restored) {
    SyncWithBaseGameOptions(options);
  }
  if (mChanged) {
    options.SetRealValue(skSfxVolume, GetSfxVolumeF());
    options.SetRealValue(skMusicVolume, GetMusicVolumeF());
    options.SetEnumValue(skNarration, skNarrationModes[mNarrationMode]);
    options.SetEnumValue(skSubtitles, skSubtitleModes[mSubtitleMode]);
    options.SetEnumValue(CTrilogyUtilMPT::GetColorAssistModeDataEnum(),
                         CTrilogyUtilMPT::ConvertColorAssistModeToDataEnum(mColorAssistMode));
    options.SetEnumValue(CTrilogyUtilMPT::GetColorAssistStrengthDataEnum(),
                         CTrilogyUtilMPT::ConvertColorAssistStrengthToDataEnum(mColorAssistStrength));
    options.SetRealValue(skHudAlpha, GetHudAlphaF());
    options.SetBoolValue(skHelmet, mIsHelmetOn);
    options.SetBoolValue(skHudLag, mIsHudLag);
    options.SetBoolValue(skHintSystem, mIsRedundantHintSystem);
    options.SetBoolValue(skExtrasAlerts, mIsExtrasAlertsOn);
    options.SetBoolValue(skEnglishHud, mIsEnglishHud);
    if (uint(mControlScheme) < kCS_Max) {
      static const CDataEnumValue* const skSchemes[kCS_Max] = {&skDualStick, &skPointer, &skHybrid, &skClassic};
      const CDataEnumValue& scheme = *skSchemes[mControlScheme];
      options.SetEnumValue(skControlScheme, scheme);
      CPlayerControls::SetCurrentControlScheme(0, scheme);
    }
    options.SetBoolValue(skDualStickSwitchVisorBeam, mIsSwitchVisorBeamControls[kCS_DualStick]);
    options.SetBoolValue(skDualStickSwapBeamMissile, mIsSwapBeamMissile);
    options.SetEnumValue(skDualStickCameraControl, skCameraControls[mCameraControl]);
    options.SetRealValue(skDualStickCameraStickX, mCameraStickSensitivities[kCS_DualStick].GetX());
    options.SetRealValue(skDualStickCameraStickY, mCameraStickSensitivities[kCS_DualStick].GetY());
    options.SetRealValue(skDualStickCameraGyroX, mCameraGyroSensitivities[kCS_DualStick].GetX());
    options.SetRealValue(skDualStickCameraGyroY, mCameraGyroSensitivities[kCS_DualStick].GetY());
    options.SetEnumValue(skDualStickCursorLock, skDualStickCursorLocks[mCursorLocks[kCS_DualStick]]);
    options.SetRealValue(skDualStickCursorStickX, mCursorStickSensitivities[kCS_DualStick].GetX());
    options.SetRealValue(skDualStickCursorStickY, mCursorStickSensitivities[kCS_DualStick].GetY());
    options.SetRealValue(skDualStickCursorGyroX, mCursorGyroSensitivities[kCS_DualStick].GetX());
    options.SetRealValue(skDualStickCursorGyroY, mCursorGyroSensitivities[kCS_DualStick].GetY());
    options.SetEnumValue(skDualStickCameraPitchRecenter, skDualStickPitchRecenters[mCameraPitchRecenters[kCS_DualStick]]);
    options.SetBoolValue(skDualStickJumpPitch, mIsJumpPitch[kCS_DualStick]);
    options.SetBoolValue(skDualStickInvertX, mIsInvertX[kCS_DualStick]);
    options.SetBoolValue(skDualStickInvertY, mIsInvertY[kCS_DualStick]);
    options.SetRealValue(skDualStickSpringBall, mSpringBallSensitivities[kCS_DualStick]);
    options.SetBoolValue(skPointerSwitchVisorBeam, mIsSwitchVisorBeamControls[kCS_Pointer]);
    options.SetRealValue(skPointerCameraStickX, mCameraStickSensitivities[kCS_Pointer].GetX());
    options.SetRealValue(skPointerCameraStickY, mCameraStickSensitivities[kCS_Pointer].GetY());
    options.SetRealValue(skPointerCursorStickX, mCursorStickSensitivities[kCS_Pointer].GetX());
    options.SetRealValue(skPointerCursorStickY, mCursorStickSensitivities[kCS_Pointer].GetY());
    options.SetBoolValue(skPointerCursorLock, mCursorLocks[kCS_Pointer] == kCL_Gyro);
    options.SetBoolValue(skPointerCursorLockReset, mIsCursorLockReset);
    options.SetEnumValue(skPointerCameraPitchRecenter, skPointerPitchRecenters[mCameraPitchRecenters[kCS_Pointer]]);
    options.SetRealValue(skPointerSpringBall, mSpringBallSensitivities[kCS_Pointer]);
    options.SetBoolValue(skHybridSwitchVisorBeam, mIsSwitchVisorBeamControls[kCS_Hybrid]);
    options.SetRealValue(skHybridCameraStickX, mCameraStickSensitivities[kCS_Hybrid].GetX());
    options.SetRealValue(skHybridCameraStickY, mCameraStickSensitivities[kCS_Hybrid].GetY());
    options.SetRealValue(skHybridCameraGyroX, mCameraGyroSensitivities[kCS_Hybrid].GetX());
    options.SetRealValue(skHybridCameraGyroY, mCameraGyroSensitivities[kCS_Hybrid].GetY());
    options.SetBoolValue(skHybridCursorLock, mCursorLocks[kCS_Hybrid] == kCL_Gyro);
    options.SetRealValue(skHybridCursorGyroX, mCursorGyroSensitivities[kCS_Hybrid].GetX());
    options.SetRealValue(skHybridCursorGyroY, mCursorGyroSensitivities[kCS_Hybrid].GetY());
    options.SetEnumValue(skHybridCameraPitchRecenter, skHybridPitchRecenters[mCameraPitchRecenters[kCS_Hybrid]]);
    options.SetBoolValue(skHybridJumpPitch, mIsJumpPitch[kCS_Hybrid]);
    options.SetBoolValue(skHybridInvertX, mIsInvertX[kCS_Hybrid]);
    options.SetBoolValue(skHybridInvertY, mIsInvertY[kCS_Hybrid]);
    options.SetRealValue(skHybridSpringBall, mSpringBallSensitivities[kCS_Hybrid]);
    options.SetBoolValue(skClassicSwitchVisorBeam, mIsSwitchVisorBeamControls[kCS_Classic]);
    options.SetBoolValue(skClassicSwapXY, mIsSwapXY);
    options.SetEnumValue(skClassicLegacyMapButton, skLegacyMapButtons[mLegacyMapButton]);
    options.SetBoolValue(skClassicInvertX, mIsInvertX[kCS_Classic]);
    options.SetBoolValue(skClassicInvertY, mIsInvertY[kCS_Classic]);
    options.SetRealValue(skClassicCameraStickX, mCameraStickSensitivities[kCS_Classic].GetX());
    options.SetRealValue(skClassicSpringBall, mSpringBallSensitivities[kCS_Classic]);
    for (int i = 0; i < NGalleryItemsMP1::kGI_Max; ++i) {
      options.SetEnumValue(skGalleryItems[i], skGalleryItemStates[mGalleryItems[i]]);
    }
    mChanged = false;
  }
}
