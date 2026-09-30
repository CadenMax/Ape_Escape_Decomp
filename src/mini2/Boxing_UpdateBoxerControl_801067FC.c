#include "ctx.h"

extern int abs(int);


typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s32 unk4C;
    s32 unk50;
    s16 unk54;
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
    s16 unkBA;
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
    s16 unkC8;
    s16 unkCA;
    s16 unkCC;
    s16 unkCE;
    s16 unkD0;
    s16 unkD2;
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    s16 unkDE;
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
    s16 unkFE;
    s16 unk100;
    s16 unk102;
    s16 unk104;
    s16 unk106;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    s16 unk122;
    s16 unk124;
    s16 unk126;
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
    s16 unk138;
    s16 unk13A;
    s16 unk13C;
    s16 unk13E;
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    s16 unk148;
    s16 unk14A;
    s16 unk14C;
    s16 unk14E;
    s16 unk150;
    s16 unk152;
    s16 unk154;
    s16 unk156;
    s16 unk158;
    s16 unk15A;
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    s16 unk162;
    s16 unk164;
    s16 unk166;
    s16 unk168;
    s16 unk16A;
    s16 unk16C;
    s16 unk16E;
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 unk176;
    s16 unk178;
    s16 unk17A;
    s16 unk17C;
    s16 unk17E;
    s16 unk180;
    s16 unk182;
    s16 unk184;
    s16 unk186;
    s16 unk188;
    s16 unk18A;
    s16 unk18C;
    s16 unk18E;
    s16 unk190;
    s16 unk192;
    s16 unk194;
    s16 unk196;
    s16 unk198;
    s16 unk19A;
    s16 unk19C;
    s16 unk19E;
    s16 unk1A0;
    s16 unk1A2;
    s16 unk1A4;
    s16 unk1A6;
    s16 unk1A8;
    s16 unk1AA;
    s16 unk1AC;
    s16 unk1AE;
    s16 unk1B0;
    s16 unk1B2;
    s16 unk1B4;
    s16 unk1B6;
    s16 unk1B8;
    s16 unk1BA;
    s16 unk1BC;
    s16 unk1BE;
    s16 unk1C0;
    s16 unk1C2;
    s16 unk1C4;
    s16 unk1C6;
    s16 unk1C8;
    s16 unk1CA;
    s16 unk1CC;
    s16 unk1CE;
    s16 unk1D0;
    s16 unk1D2;
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
    s16 unk1DA;
    s16 unk1DC;
    s16 unk1DE;
    s16 unk1E0;
    s16 unk1E2;
    s16 unk1E4;
    s16 unk1E6;
    s16 unk1E8;
    s16 unk1EA;
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    s16 unk1F2;
    s16 unk1F4;
    s16 unk1F6;
    s16 unk1F8;
    s16 unk1FA;
    s16 unk1FC;
    s16 unk1FE;
    s16 unk200;
    s16 unk202;
    s16 unk204;
    s16 unk206;
    s16 unk208;
    s16 unk20A;
    s16 unk20C;
    s16 unk20E;
    s16 unk210;
    s16 unk212;
    s16 unk214;
    s16 unk216;
    s16 unk218;
    s16 unk21A;
    s16 unk21C;
    s16 unk21E;
    s16 unk220;
    s16 unk222;
    s16 unk224;
    s16 unk226;
    s16 unk228;
    s16 unk22A;
    s16 unk22C;
    s16 unk22E;
    s16 unk230;
    s16 unk232;
    s16 unk234;
    s16 unk236;
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
    s16 unk242;
    s16 unk244;
    s16 unk246;
    s16 unk248;
    s16 unk24A;
    s16 unk24C;
    s16 unk24E;
    s16 unk250;
    s16 unk252;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    s16 unk25A;
    s16 unk25C;
    s16 unk25E;
    s16 unk260;
    s16 unk262;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    s16 unk26A;
    s16 unk26C;
    s16 unk26E;
    s16 unk270;
    s16 unk272;
    s16 unk274;
    s16 unk276;
    s16 unk278;
    s16 unk27A;
    s16 unk27C;
    s16 unk27E;
    s16 unk280;
    s16 unk282;
    s16 unk284;
    s16 unk286;
    s16 unk288;
    s16 unk28A;
    s16 unk28C;
    s16 unk28E;
    s16 unk290;
    s16 unk292;
    s16 unk294;
    s16 unk296;
    s16 unk298;
    s16 unk29A;
    s16 unk29C;
    s16 unk29E;
    s16 unk2A0;
    s16 unk2A2;
    s16 unk2A4;
    s16 unk2A6;
    s16 unk2A8;
    s16 unk2AA;
    s16 unk2AC;
    s16 unk2AE;
    s16 unk2B0;
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;
    s16 unk2BC;
    s16 unk2BE;
    s16 unk2C0;
    s16 unk2C2;
    s16 unk2C4;
    s16 unk2C6;
    s16 unk2C8;
    s16 unk2CA;
    s16 unk2CC;
    s16 unk2CE;
    s16 unk2D0;
    s16 unk2D2;
    s16 unk2D4;
    s16 unk2D6;
    s16 unk2D8;
    s16 unk2DA;
    s16 unk2DC;
    s16 unk2DE;
    s16 unk2E0;
    s16 unk2E2;
    s16 unk2E4;
    s16 unk2E6;
    s16 unk2E8;
    s16 unk2EA;
    s16 unk2EC;
    s16 unk2EE;
    s16 unk2F0;
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    s16 unk302;
    s16 unk304;
    s16 unk306;
    s16 unk308;
    s16 unk30A;
    s16 unk30C;
    s16 unk30E;
    s16 unk310;
    s16 unk312;
    s16 unk314;
    s16 unk316;
    s16 unk318;
    s16 unk31A;
    s16 unk31C;
    s16 unk31E;
    s16 unk320;
    s16 unk322;
    s16 unk324;
    s16 unk326;
    s16 unk328;
    s16 unk32A;
    s16 unk32C;
    s16 unk32E;
    s16 unk330;
    s16 unk332;
    s32 unk334;
    s16 unk338;
    s16 unk33A;
    s16 unk33C;
    s16 unk33E;
    s16 unk340;
    s16 unk342;
    s16 unk344;
    s16 unk346;
    s16 unk348;
    s16 unk34A;
    s16 unk34C;
    s16 unk34E;
    s16 unk350;
    s16 unk352;
    s16 unk354;
    s16 unk356;
    s16 unk358;
    s16 unk35A;
    s16 unk35C;
    s16 unk35E;
    s16 unk360;
    s16 unk362;
    s16 unk364;
    s16 unk366;
    s16 unk368;
    s16 unk36A;
    s16 unk36C;
    s16 unk36E;
    s16 unk370;
    s16 unk372[2];
    s16 unk376[2];
    s16 unk37A[2];
    s16 unk37E[8];
    s16 unk38E[8];
    s16 unk39E;
    s16 unk3A0;
    s16 unk3A2;
    s16 unk3A4;
    s16 unk3A6;
    s16 unk3A8;
    s16 unk3AA;
    s16 unk3AC;
    s16 unk3AE;
    u8 *unk3B0;
    s16 unk3B4;
    s16 unk3B6;
    s16 unk3B8;
    s16 unk3BA;
    s16 unk3BC;
    s16 unk3BE;
    s16 unk3C0;
    s16 unk3C2;
    s16 unk3C4;
    s16 unk3C6;
    s16 unk3C8;
    s16 unk3CA;
    s16 unk3CC;
    s16 unk3CE;
    s16 unk3D0;
    s16 unk3D2;
    s16 unk3D4;
    s16 unk3D6;
    s16 unk3D8;
    s16 unk3DA;
    s16 unk3DC;
    s16 unk3DE;
    s16 unk3E0;
    s16 unk3E2;
    s16 unk3E4;
    s16 unk3E6;
    s16 unk3E8;
    s16 unk3EA;
    s16 unk3EC;
    s16 unk3EE;
    s16 unk3F0;
    s16 unk3F2;
    s16 unk3F4;
    s16 unk3F6;
    s16 unk3F8;
    s16 unk3FA;
    s16 unk3FC;
    s16 unk3FE;
    s16 unk400;
    s16 unk402;
    s16 unk404;
    s16 unk406;
    s16 unk408;
    s16 unk40A;
    s16 unk40C;
    s16 unk40E;
    s16 unk410;
    s16 unk412;
    s16 unk414;
    s16 unk416;
    s16 unk418;
    s16 unk41A;
    s16 unk41C;
    s16 unk41E;
    s16 unk420;
    s16 unk422;
    s16 unk424;
    s16 unk426;
    s16 unk428;
    s16 unk42A;
    s16 unk42C;
    s16 unk42E;
    s16 unk430;
    s16 unk432;
    s16 unk434;
    s16 unk436;
    s16 unk438;
    s16 unk43A;
    s16 unk43C;
    s16 unk43E;
    s16 unk440;
    s16 unk442;
    s16 unk444;
    s16 unk446;
    s16 unk448;
    s16 unk44A;
    s16 unk44C;
    s16 unk44E;
    s16 unk450;
    s16 unk452;
    s16 unk454;
    s16 unk456;
    s16 unk458;
    s16 unk45A;
    s16 unk45C;
    s16 unk45E;
    s16 unk460;
    s16 unk462;
    s16 unk464;
    s16 unk466;
    s16 unk468;
    s16 unk46A;
    s16 unk46C;
    s16 unk46E;
    s16 unk470;
    s16 unk472;
    s16 unk474;
    s16 unk476;
    s16 unk478;
    s16 unk47A;
    s16 unk47C;
    s16 unk47E;
    s16 unk480;
    s16 unk482;
    s16 unk484;
    s16 unk486;
    s16 unk488;
    s16 unk48A;
    s16 unk48C;
    s16 unk48E;
    s16 unk490;
    s16 unk492;
    s16 unk494;
    s16 unk496;
    s16 unk498;
    s16 unk49A;
    s16 unk49C;
    s16 unk49E;
    s16 unk4A0;
    s16 unk4A2;
    s16 unk4A4;
    s16 unk4A6;
    s16 unk4A8;
    s16 unk4AA;
    s16 unk4AC;
    s16 unk4AE;
    s16 unk4B0;
    s16 unk4B2;
    s16 unk4B4;
    s16 unk4B6;
    s16 unk4B8;
    s16 unk4BA;
    s16 unk4BC;
    s16 unk4BE;
    s16 unk4C0;
    s16 unk4C2;
    s16 unk4C4;
    s16 unk4C6;
    s16 unk4C8;
    s16 unk4CA;
    s16 unk4CC;
    s16 unk4CE;
    s16 unk4D0;
    s16 unk4D2;
    s16 unk4D4;
    s16 unk4D6;
    s16 unk4D8;
    s16 unk4DA;
    s16 unk4DC;
    s16 unk4DE;
    s16 unk4E0;
    s16 unk4E2;
    s16 unk4E4;
    s16 unk4E6;
    s16 unk4E8;
    s16 unk4EA;
    s16 unk4EC;
    s16 unk4EE;
    s16 unk4F0;
    s16 unk4F2;
    s16 unk4F4;
    s16 unk4F6;
    s16 unk4F8;
    s16 unk4FA;
    s16 unk4FC;
    s16 unk4FE;
    s16 unk500;
    s16 unk502;
    s16 unk504;
    s16 unk506;
    s16 unk508;
    s16 unk50A;
    s16 unk50C;
    s16 unk50E;
    s16 unk510;
    s16 unk512;
    s16 unk514;
    s16 unk516;
    s16 unk518;
    s16 unk51A;
    s16 unk51C;
    s16 unk51E;
    s16 unk520;
    s16 unk522;
    s16 unk524;
    s16 unk526;
    s16 unk528;
    s16 unk52A;
    s16 unk52C;
    s16 unk52E;
    s16 unk530;
    s16 unk532;
    s16 unk534;
    s16 unk536;
    s16 unk538;
    s16 unk53A;
    s16 unk53C;
    s16 unk53E;
    s16 unk540;
    s16 unk542;
    s16 unk544;
    s16 unk546;
    s16 unk548;
    s16 unk54A;
    s16 unk54C;
    s16 unk54E;
    s16 unk550;
    s16 unk552;
    s16 unk554;
    s16 unk556;
    s16 unk558;
    s16 unk55A;
    s16 unk55C;
    s16 unk55E;
    s16 unk560;
    s16 unk562;
    s16 unk564;
    s16 unk566;
    s16 unk568;
    s16 unk56A;
    s16 unk56C;
    s16 unk56E;
    s16 unk570;
    s16 unk572;
    s16 unk574;
    s16 unk576;
    s16 unk578;
    s16 unk57A;
    s16 unk57C;
    s16 unk57E;
    s16 unk580;
    s16 unk582;
    s16 unk584;
    s16 unk586;
    s16 unk588;
    s16 unk58A;
    s16 unk58C;
    s16 unk58E;
    s16 unk590;
    s16 unk592;
    s16 unk594;
    s16 unk596;
    s16 unk598;
    s16 unk59A;
    s16 unk59C;
    s16 unk59E;
    s16 unk5A0;
    s16 unk5A2;
    s16 unk5A4;
    s16 unk5A6;
    s16 unk5A8;
    s16 unk5AA;
    s16 unk5AC;
    s16 unk5AE;
    s16 unk5B0;
    s16 unk5B2;
    s16 unk5B4;
    s16 unk5B6;
    s16 unk5B8;
    s16 unk5BA;
    s16 unk5BC;
    s16 unk5BE;
    s16 unk5C0;
    s16 unk5C2;
    s16 unk5C4;
    s16 unk5C6;
    s16 unk5C8;
    s16 unk5CA;
    s16 unk5CC;
    s16 unk5CE;
    s16 unk5D0;
    s16 unk5D2;
    s16 unk5D4;
    s16 unk5D6;
    s16 unk5D8;
    s16 unk5DA;
    s16 unk5DC;
    s16 unk5DE;
    s16 unk5E0;
    s16 unk5E2;
    s16 unk5E4;
    s16 unk5E6;
    s16 unk5E8;
    s16 unk5EA;
    s16 unk5EC;
    s16 unk5EE;
    s16 unk5F0;
    s16 unk5F2;
    s16 unk5F4;
    s16 unk5F6;
    s16 unk5F8;
    s16 unk5FA;
    s16 unk5FC;
    s16 unk5FE;
    s16 unk600;
    s16 unk602;
    s16 unk604;
    s16 unk606;
    s16 unk608;
    s16 unk60A;
    s16 unk60C;
    s16 unk60E;
    s16 unk610;
    s16 unk612;
    s16 unk614;
    s16 unk616;
    s16 unk618;
    s16 unk61A;
    s16 unk61C;
    s16 unk61E;
    s16 unk620;
    s16 unk622;
    s16 unk624;
    s16 unk626;
    s16 unk628;
    s16 unk62A;
    s16 unk62C;
    s16 unk62E;
    s16 unk630;
    s16 unk632;
    s16 unk634;
    s16 unk636;
    s16 unk638;
    s16 unk63A;
    s16 unk63C;
    s16 unk63E;
    s16 unk640;
    s16 unk642;
    s16 unk644;
    s16 unk646;
    s16 unk648;
    s16 unk64A;
    s16 unk64C;
    s16 unk64E;
    s16 unk650;
    s16 unk652;
    s16 unk654;
    s16 unk656;
    s16 unk658;
    s16 unk65A;
    s16 unk65C;
    s16 unk65E;
    s16 unk660;
    s16 unk662;
    s16 unk664;
    s16 unk666;
    s16 unk668;
    s16 unk66A;
    s16 unk66C;
    s16 unk66E;
    s16 unk670;
    s16 unk672;
    s16 unk674;
    s16 unk676;
    s16 unk678;
    s16 unk67A;
    s16 unk67C;
    s16 unk67E;
    s16 unk680;
    s16 unk682;
    s16 unk684;
    s16 unk686;
    s16 unk688;
    s16 unk68A;
    s16 unk68C;
    s16 unk68E;
    s16 unk690;
    s16 unk692;
    s16 unk694;
    s16 unk696;
    s16 unk698;
    s16 unk69A;
    s16 unk69C;
    s16 unk69E;
    s16 unk6A0;
    s16 unk6A2;
    s16 unk6A4;
    s16 unk6A6;
    s16 unk6A8;
    s16 unk6AA;
    s16 unk6AC;
    s16 unk6AE;
    s16 unk6B0;
    s16 unk6B2;
    s16 unk6B4;
    s16 unk6B6;
    s16 unk6B8;
    s16 unk6BA;
    s16 unk6BC;
    s16 unk6BE;
    s16 unk6C0;
    s16 unk6C2;
    s16 unk6C4;
    s16 unk6C6;
    s16 unk6C8;
    s16 unk6CA;
    s16 unk6CC;
    s16 unk6CE;
    s16 unk6D0;
    s16 unk6D2;
    s16 unk6D4;
    s16 unk6D6;
    s16 unk6D8;
    s16 unk6DA;
    s16 unk6DC;
    s16 unk6DE;
    s16 unk6E0;
    s16 unk6E2;
    s16 unk6E4;
    s16 unk6E6;
    s16 unk6E8;
    s16 unk6EA;
    s16 unk6EC;
    s16 unk6EE;
    s16 unk6F0;
    s16 unk6F2;
    s16 unk6F4;
    s16 unk6F6;
    s16 unk6F8;
    s16 unk6FA;
    s16 unk6FC;
    s16 unk6FE;
    s16 unk700;
    s16 unk702;
    s16 unk704;
    s16 unk706;
    s16 unk708;
    s16 unk70A;
    s16 unk70C;
    s16 unk70E;
    s16 unk710;
    s16 unk712;
    s16 unk714;
    s16 unk716;
    s16 unk718;
    s16 unk71A;
    s16 unk71C;
    s16 unk71E;
    s16 unk720;
    s16 unk722;
    s16 unk724;
    s16 unk726;
    s16 unk728;
    s16 unk72A;
    s16 unk72C;
    s16 unk72E;
    s16 unk730;
    s16 unk732;
    s16 unk734;
    s16 unk736;
    s16 unk738;
    s16 unk73A;
    s16 unk73C;
    s16 unk73E;
    s16 unk740;
    s16 unk742;
    s16 unk744;
    s16 unk746;
    s16 unk748;
    s16 unk74A;
    s16 unk74C;
    s16 unk74E;
    s16 unk750;
    s16 unk752;
    s16 unk754;
    s16 unk756;
    s16 unk758;
    s16 unk75A;
    s16 unk75C;
    s16 unk75E;
    s16 unk760;
    s16 unk762;
    s16 unk764;
    s16 unk766;
    s16 unk768;
    s16 unk76A;
    s16 unk76C;
    s16 unk76E;
    s16 unk770;
    s16 unk772;
    s16 unk774;
    s16 unk776;
    s16 unk778;
    s16 unk77A;
    s16 unk77C;
    s16 unk77E;
    s16 unk780;
    s16 unk782;
    s16 unk784;
    s16 unk786;
} Obj;


typedef struct {
    s32 w[0x22];
} Blk88;

extern s16 D_800BCEB4_getUpInputLock;
extern u16 D_800BCE04_gameFlags;
extern u16 D_800BCDFC_frameCount;
extern s16 D_80100020_stickHistoryWeights[];
extern Blk88 D_8012CCF0;
extern s16 Boxing_Atan2_80110B90(s16, s16);
extern s32 Boxing_Hypot_80111B30(s32, s32);
extern void Boxing_SetVibLevel_80117FE8(s16, s16);
extern void Boxing_UpdateDowned_8010559C(Obj *);

void Boxing_UpdateBoxerControl_801067FC(Obj *o) {
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 l1;
    s16 l2;
    s16 m1;
    s16 m2;
    s16 i;
    s16 n;
    s16 tgt;
    s16 mul;
    s16 d;
    s32 w;
    u16 j;
    s16 f;
    s16 t;
    s32 X;
    s32 Z;
    s32 dx;
    s32 dz;
    s32 dist;
    s16 e;
    s16 k;
    s16 a;
    s16 b;
    s16 c;
    s16 ee;
    s16 g;
    s16 h;
    s32 r;
    s16 p;
    s16 q;
    s16 u;
    s16 v;
    int nv;

    if (D_800BCEB4_getUpInputLock != 0) {
        y2 = 0;
        x2 = 0;
        y1 = 0;
        x1 = 0;
    } else {
        x1 = o->unk770;
        y1 = o->unk772;
        x2 = o->unk774;
        y2 = o->unk776;
    }
    l1 = Boxing_Atan2_80110B90(x1, y1);
    m1 = Boxing_Hypot_80111B30(x1, y1);
    l2 = Boxing_Atan2_80110B90(x2, y2);
    m2 = Boxing_Hypot_80111B30(x2, y2);
    i = 0;
    do {
        if (i == 0) {
            tgt = l1;
            mul = m1;
        } else {
            tgt = l2;
            mul = m2;
        }
        d = tgt - o->unk376[i];
        if (d & 0x800) {
            d |= 0xF000;
        }
        f = d * mul / 128;
        w = o->unk37A[i] * 7 + f;
        o->unk376[i] = tgt;
        o->unk37A[i] = w / 8;
        o->unk372[i] += abs(o->unk37A[i]);
        o->unk372[i] -= o->unk372[i] >> 3;
        i++;
    } while (i < 2);
    o->unk37E[o->unk39E] = y1;
    o->unk38E[o->unk39E] = y2;
    j = o->unk39E;
    i = 1;
    do {
        t = o->unk37E[(u16)(j - i) & 7] * D_80100020_stickHistoryWeights[i] >> 4;
        if (abs(y1) < abs(t)) {
            y1 = t;
        }
        t = o->unk38E[(u16)(j - i) & 7] * D_80100020_stickHistoryWeights[i] >> 4;
        if (abs(y2) < abs(t)) {
            y2 = t;
        }
        do { do { do { do { i += 2; } while (0); } while (0); } while (0); } while (0);
    } while (i < 8);
    o->unk39E = (o->unk39E + 1) & 7;
    if (D_800BCE04_gameFlags & 0xDC0) {
        y1 = 0;
        x1 = 0;
        y2 = 0;
        x2 = 0;
    } else {
        if (m1 > 0x40) {
            x1 = (x1 << 6) / m1;
            y1 = (y1 << 6) / m1;
        }
        if (m2 > 0x40) {
            x2 = (x2 << 6) / m2;
            y2 = (y2 << 6) / m2;
        }
        if (o->unk326 != 0) {
            if (y1 >= 0) {
                k = o->unk326 * y1 / 64 + 0x20;
                x1 = (x1 << 5) / k;
                y1 = (y1 << 5) / k;
            }
            if (y2 >= 0) {
                k = o->unk326 * y2 / 64 + 0x20;
                x2 = (x2 << 5) / k;
                y2 = (y2 << 5) / k;
            }
            Boxing_SetVibLevel_80117FE8(o->unk786, (o->unk326 >> 3) + 0x40);
        }
    }
    o->unkA = x1;
    o->unkC = y1;
    o->unkE = x2;
    o->unk10 = y2;
    X = o->unkA * 0xBC;
    Z = o->unkC * 0xBC;
    dx = X - o->unk14;
    dz = Z - o->unk18;
    dist = Boxing_Hypot_80111B30(dx, dz);
    e = (Boxing_Hypot_80111B30(o->unk14, o->unk18 + 0x4E20) - Boxing_Hypot_80111B30(X, Z + 0x4E20)) >> 8;
    if (e > 0) {
        k = 0x80 - e;
        if (k < 0x20) {
            k = 0x20;
        }
        dist = dist * k / 128;
    }
    o->unk36A += dist >> 12;
    if (dist < 0x1800) {
        {
            s32 u = o->unk24 * 0x77;
            o->unk24 = ((dx * 7 + u) << 1) / 256;
        }
        {
            s32 u = o->unk28 * 0x77;
            o->unk28 = ((dz * 7 + u) << 1) / 256;
        }
    } else {
        {
            s32 u = o->unk24 * 0x77;
            o->unk24 = ((dx * 0x15 + u) << 1) / 256;
        }
        {
            s32 w2 = o->unk28 * 0x77;
            o->unk28 = ((dz * 0x15 + w2) << 1) / 256;
        }
    }
    o->unk14 += o->unk24 * 3 / 10;
    o->unk18 += o->unk28 * 3 / 10;
    dist = Boxing_Hypot_80111B30(o->unk14, o->unk18);
    if (dist > 0x6500) {
        o->unk14 -= o->unk14 * (dist - 0x6500) / dist;
        o->unk18 -= o->unk18 * (dist - 0x6500) / dist;
    }
    X = o->unkE * 0x94;
    Z = o->unk10 * 0x94;
    dx = X - o->unk1C;
    dz = Z - o->unk20;
    dist = Boxing_Hypot_80111B30(dx, dz);
    e = (Boxing_Hypot_80111B30(o->unk1C, o->unk20 + 0x4E20) - Boxing_Hypot_80111B30(X, Z + 0x4E20)) >> 8;
    if (e > 0) {
        k = 0x80 - e;
        if (k < 0x20) {
            k = 0x20;
        }
        dist = dist * k / 128;
    }
    o->unk36A += dist >> 12;
    if (dist < 0x1000) {
        o->unk2C = (o->unk2C * 0xF8 + dx * 10) / 256;
        {
            s32 w2 = o->unk30 * 0xF8;
            o->unk30 = (dz * 10 + w2) / 256;
        }
    } else {
        o->unk2C = (o->unk2C * 0xF8 + dx * 32) / 256;
        o->unk30 = (o->unk30 * 0xF8 + dz * 32) / 256;
    }
    o->unk1C += o->unk2C * 3 / 10;
    o->unk20 += o->unk30 * 3 / 10;
    dist = Boxing_Hypot_80111B30(o->unk1C, o->unk20);
    if (dist > 0x6500) {
        o->unk1C -= o->unk1C * (dist - 0x6500) / dist;
        o->unk20 -= o->unk20 * (dist - 0x6500) / dist;
    }
    o->unk36A -= 2;
    if (o->unk36A < 0) {
        o->unk36A = 0;
    }
    if (o->unk36A > 0x6000) {
        o->unk36A = 0x6000;
    }
    t = o->unk36A - 0x1000;
    if (t >= 0) {
        t >>= 8;
        if (t > 0x10) {
            o->unk36C = t * 2 - 0x10;
        } else {
            o->unk36C = t;
        }
    } else {
        o->unk36C = 0;
    }
    o->unk3A -= o->unk34 / 32;
    o->unk3C -= o->unk36 / 32;
    o->unk3E -= o->unk38 / 32;
    o->unk34 += o->unk3A - o->unk34 / 32;
    o->unk36 += o->unk3C - o->unk36 / 32;
    o->unk38 += o->unk3E - o->unk38 / 32;
    if (o->unk324 != 0) {
        o->unk324--;
        o->unk326 += 6;
        if (o->unk326 >= 0x78) {
            o->unk326 = 0x78;
        }
    } else if (o->unk326 != 0) {
        o->unk326 -= 4;
        if (o->unk326 < 0) {
            o->unk326 = 0;
        }
    }
    if (o->unk328 > 0) {
        k = ((s16)(0x38 - ((0x4000 - o->unk4C) >> 9)) << 6) / (o->unk36C + 0x40);
        k = (o->unk372[0] + o->unk372[1]) * k / 2048 + 0x12;
        if (k < 0x10) {
            k = 0x10;
        }
        o->unk32A -= k;
        if (o->unk32A < 0) {
            o->unk328 = 0;
            o->unk32A = 0;
            D_800BCEB4_getUpInputLock = 0x19;
        }
    } else if (o->unk32A != 0) {
        o->unk32A -= (o->unk32A + 0x2B) >> 5;
        if (o->unk32A < 0) {
            o->unk32A = 0;
        }
    }
    if (o->unk328 != 0) {
        Boxing_UpdateDowned_8010559C(o);
        return;
    }
    *(Blk88 *)&o->unk214 = D_8012CCF0;
    if (o->unk50 < 0x1800) {
        o->unk370 += (0x100 - o->unk370) >> 4;
    } else {
        o->unk370 += (0x40 - o->unk370) >> 4;
    }
    o->unk298 = o->unk36E += o->unk370;
    a = o->unk14 / 256;
    b = o->unk18 / 256;
    c = o->unk1C / 256;
    ee = o->unk20 / 256;
    if (b >= 0) {
        k = b * 2;
        o->unk254 += a;
        o->unk256 += b;
        if (ee >= 0) {
            k = (s16)(b * 2) * (0x80 - ee) / 128;
        }
        o->unk226 += k;
        o->unk258 += (Boxing_Hypot_80111B30(a, b) * 2) >> 2;
        o->unk238 += b * 4;
        o->unk234 -= b * 4;
        if (ee < 0) {
            k = (b * ee) >> 7;
            if (k < -0x20) {
                k = -0x20;
            }
            o->unk25E -= k >> 1;
            o->unk25C -= k;
            o->unk24C -= k;
        }
    } else {
        k = b + 0x20;
        if (k < 0) {
            k = 0;
        }
        o->unk254 += a * (k + 0x60) / 128;
        g = abs(a - 0x10);
        if (g > 0x40) {
            g = 0x40;
        }
        k = b;
        if (b < -0x20) {
            k = -0x20;
        }
        o->unk256 += k * (g + 0x10) / 64;
        o->unk226 += b >> 1;
        o->unk220 += b >> 5;
        k = (Boxing_Hypot_80111B30(a, b) * 3) >> 3;
        if (k > 0x10) {
            k = k * 2 - 0x10;
        }
        o->unk258 += k * 6 / 4;
        o->unk234 -= b;
    }
    if (ee >= 0) {
        k = ee * 2;
        o->unk25C += c;
        o->unk25E += ee;
        if (b >= 0) {
            k = (s16)(ee * 2) * (0x80 - b) / 128;
        }
        o->unk22E += k;
        o->unk260 += (Boxing_Hypot_80111B30(c, ee) * 4) >> 3;
        o->unk238 -= ee * 4;
        o->unk234 -= ee * 4;
        if (b < 0) {
            k = (b * ee) >> 7;
            if (k < -0x20) {
                k = -0x20;
            }
            o->unk256 -= k >> 1;
            o->unk254 += k;
            o->unk244 += k;
        }
    } else {
        k = ee + 0x20;
        if (k < 0) {
            k = 0;
        }
        o->unk25C += c * (k + 0x60) / 128;
        g = abs(c + 0x10);
        if (g > 0x40) {
            g = 0x40;
        }
        k = ee;
        if (ee < -0x20) {
            k = -0x20;
        }
        o->unk25E += k * (g + 0x10) / 64;
        o->unk22E += ee >> 1;
        o->unk220 += ee >> 5;
        k = (Boxing_Hypot_80111B30(c, ee) * 5) >> 3;
        if (k > 0x18) {
            k = (k + 0x18) / 2;
        }
        o->unk260 += k * 5 / 4;
        o->unk234 -= ee;
    }
    if (a <= 0) {
        o->unk224 -= a * 2;
    } else {
        o->unk224 -= a;
    }
    if (c >= 0) {
        o->unk22C -= c * 2;
    } else {
        o->unk22C -= c;
    }
    o->unk244 += a / 2;
    o->unk24C += c / 2;
    if (y1 >= 0) {
        o->unk246 += y1;
    } else {
        o->unk246 += y1 / 4;
    }
    if (y2 >= 0) {
        o->unk24E += y2;
    } else {
        o->unk24E += y2 / 4;
    }
    if ((s16)(b ^ ee) >= 0) {
        p = b;
        if (b >= 0) {
            p = b * 2;
        }
        q = ee;
        if (ee >= 0) {
            q = ee * 3;
        }
        if (abs(p) > abs(q)) {
            q = p;
        }
    } else if (b >= 0) {
        q = ee + b * 2;
    } else {
        q = b + ee * 3;
    }
    if (q < 0) {
        o->unk27E += q / 8;
    } else {
        o->unk28C -= q * 2;
    }
    nv = q / 2;
    t = b - ee;
    o->unk214 -= nv;
    o->unk224 += t / 4;
    o->unk22C += t / 4;
    u = (a + c) / 4;
    o->unk218 += t;
    o->unk21C -= t / 32 - u;
    o->unk274 -= u;
    o->unk27C -= u;
    o->unk276 -= t / 16;
    o->unk27E += t / 16;
    o->unk288 -= u * 8;
    o->unk290 -= u * 4;
    o->unk264 -= u / 2;
    o->unk26C -= u / 2;
    o->unk21E += q / 32;
    v = q / 8;
    o->unk220 += v;
    o->unk266 -= v;
    o->unk26E -= v;
    o->unk276 -= v;
    o->unk27E -= v;
    o->unk284 += v * 8;
    o->unk28C += v * 8;
    v = o->unk326 - 0x32;
    if (v >= 0) {
        if (D_800BCDFC_frameCount & 1) {
            o->unk236 += v * 2;
        } else {
            o->unk236 -= v * 2;
        }
    }
    o->unk23C += o->unk34;
    o->unk23E += o->unk36;
    o->unk240 += (o->unk38 >> 3) - (Boxing_Hypot_80111B30(o->unk34, o->unk36) >> 4);
    o->unk234 -= o->unk36 >> 5;
    o->unk236 += o->unk34 >> 5;
    t = o->unk34 / 32;
    o->unk224 += t;
    o->unk22C += t;
    t = o->unk36 / 32;
    o->unk226 -= t;
    o->unk22E -= t;
    t = o->unk38 / 32;
    o->unk228 -= t;
    o->unk230 -= t;
    if (o->unk224 - o->unk22C < 0x20) {
        t = o->unk224 + o->unk22C / 2;
        o->unk224 = t + 0x10;
        o->unk22C = t - 0x10;
    }
}
