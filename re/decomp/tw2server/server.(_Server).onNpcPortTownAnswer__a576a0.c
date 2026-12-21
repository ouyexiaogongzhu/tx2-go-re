
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a576a0(undefined8 *param_1,int param_2,int param_3,undefined8 *param_4,int param_5,
                undefined4 param_6)

{
  int iVar1;
  sdword *psVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  char cVar5;
  undefined8 *puVar6;
  char extraout_BL;
  int extraout_RBX;
  int unaff_R14;
  undefined1 auVar7 [16];
  undefined8 *puStack0000000000000008;
  undefined8 *puStack0000000000000020;
  int iStack0000000000000028;
  undefined1 auStack_568 [144];
  dword dStack_4d8;
  undefined4 uStack_4d4;
  undefined8 uStack_4d0;
  undefined8 uStack_4c8;
  undefined8 uStack_4c0;
  undefined8 uStack_4b8;
  double dStack_4b0;
  undefined8 uStack_4a8;
  int iStack_4a0;
  int iStack_498;
  undefined *puStack_490;
  undefined8 uStack_488;
  undefined *puStack_480;
  undefined8 uStack_478;
  undefined *puStack_470;
  undefined8 uStack_468;
  undefined *puStack_460;
  undefined8 uStack_458;
  undefined8 uStack_450;
  undefined8 uStack_448;
  undefined *puStack_440;
  undefined8 uStack_438;
  undefined8 uStack_430;
  undefined8 uStack_428;
  undefined8 uStack_420;
  dword dStack_418;
  undefined4 uStack_414;
  undefined4 uStack_410;
  undefined4 uStack_40c;
  undefined8 uStack_408;
  undefined8 uStack_400;
  undefined *puStack_3f8;
  undefined8 uStack_3f0;
  undefined8 uStack_3e8;
  undefined8 uStack_3e0;
  undefined8 uStack_3d8;
  undefined8 uStack_3d0;
  undefined8 uStack_3c8;
  undefined *puStack_3c0;
  undefined8 uStack_3b8;
  undefined *puStack_3b0;
  undefined8 uStack_3a8;
  undefined *puStack_3a0;
  undefined8 uStack_398;
  undefined *puStack_390;
  undefined *puStack_388;
  undefined *puStack_380;
  undefined8 uStack_378;
  undefined1 auStack_370 [16];
  uint uStack_360;
  undefined8 uStack_358;
  undefined8 uStack_350;
  undefined8 uStack_348;
  undefined8 uStack_340;
  double dStack_338;
  undefined8 uStack_330;
  undefined8 uStack_328;
  undefined *puStack_2f8;
  undefined8 uStack_2f0;
  undefined *puStack_2e8;
  undefined8 uStack_2e0;
  undefined *puStack_2d8;
  undefined8 uStack_2d0;
  undefined *puStack_2c8;
  undefined8 uStack_2c0;
  undefined *puStack_2b8;
  undefined8 uStack_2b0;
  undefined *puStack_2a8;
  undefined8 uStack_2a0;
  undefined *puStack_298;
  undefined8 uStack_290;
  undefined *puStack_288;
  undefined8 uStack_280;
  undefined *puStack_278;
  undefined8 uStack_270;
  undefined *puStack_268;
  undefined8 uStack_260;
  undefined *puStack_258;
  undefined8 uStack_250;
  undefined *puStack_248;
  undefined8 uStack_240;
  undefined *puStack_238;
  undefined8 uStack_230;
  undefined *puStack_228;
  undefined8 uStack_220;
  undefined *puStack_218;
  undefined8 uStack_210;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  double dStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000028 = param_5;
  puStack0000000000000020 = param_4;
  while (auStack_568 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  iVar1 = iStack0000000000000028 + -1;
  if ((iVar1 < 0) || (_DAT_01966578 <= iVar1)) {
    iStack_498 = _DAT_01966578;
    func_0x00465630();
    uStack_3b8 = func_0x0040ab80(*(undefined8 *)(extraout_RBX + 0xc0),
                                 *(undefined8 *)(extraout_RBX + 200));
    puStack_3c0 = &UNK_00c42c20;
    uStack_3a8 = func_0x0040ab00(*puStack0000000000000020);
    puStack_3b0 = &UNK_00c42360;
    uStack_398 = func_0x0040ab00(iStack0000000000000028);
    puStack_3a0 = &UNK_00c42360;
    puStack_390 = &UNK_00c42360;
    puStack_388 = &UNK_0100fc98;
    uStack_378 = func_0x0040ab00(iStack_498);
    puStack_380 = &UNK_00c42360;
    auVar7 = func_0x004cc9c0(&UNK_00d40c69,0x6d,&puStack_3c0,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  uStack_488 = *(undefined8 *)(_tx2_internal_config_TeleportTowns + iVar1 * 0x10);
  uStack_4a8 = *(undefined8 *)(_tx2_internal_config_TeleportTowns + 8 + iVar1 * 0x10);
  uStack_4d4 = param_6;
  func_0x004655f4();
  func_0x007e3540();
  func_0x00465900();
  cVar5 = func_0x00465900();
  if (cVar5 == '\0') {
    uStack_468 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_470 = &UNK_00c42c20;
    uStack_458 = func_0x0040ab80(uStack_488,uStack_4a8);
    puStack_460 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d4929f,0x7d,&puStack_470,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    func_0x00ae7be0(puStack0000000000000008,param_2,param_3,&UNK_00d01967,0x24,&UNK_00ce587b,0x13);
    return;
  }
  dStack_4b0 = dStack_120 + 2.0;
  uStack_4b8 = uStack_118;
  uStack_4c0 = uStack_110;
  dStack_4d8 = *(dword *)(param_3 + 0x94);
  iStack_4a0 = 1;
  while( true ) {
    puVar6 = (undefined8 *)func_0x00411380(&UNK_00c590c0,_tx2_internal_looks_Birthplaces,iStack_4a0)
    ;
    uStack_450 = *puVar6;
    uStack_448 = puVar6[1];
    puStack_440 = (undefined *)puVar6[2];
    uStack_438 = puVar6[3];
    uStack_430 = puVar6[4];
    uStack_428 = puVar6[5];
    uStack_420 = puVar6[6];
    uVar3 = puVar6[7];
    uVar4 = puVar6[8];
    uStack_3d0._0_4_ = (dword)uVar3;
    uStack_3d0._4_4_ = (undefined4)((uint)uVar3 >> 0x20);
    uStack_3c8._0_4_ = (undefined4)uVar4;
    uStack_3c8._4_4_ = (undefined4)((uint)uVar4 >> 0x20);
    dStack_418 = (dword)uStack_3d0;
    uStack_414 = uStack_3d0._4_4_;
    uStack_410 = (undefined4)uStack_3c8;
    uStack_40c = uStack_3c8._4_4_;
    if (extraout_BL == '\0') break;
    if ((dword)uStack_3d0 == dStack_4d8) {
      puStack_490 = puStack_440;
      uStack_4d0 = uStack_438;
      goto LAB_00a57b60;
    }
    iStack_4a0 = iStack_4a0 + 1;
  }
  uStack_4d0 = 9;
  puStack_490 = &UNK_00cd5fcc;
LAB_00a57b60:
  if (puStack0000000000000020 == (undefined8 *)0x0) {
    uStack_4c8 = 0x15;
    goto LAB_00a57bc7;
  }
  psVar2 = (sdword *)puStack0000000000000020[8];
  if (puStack0000000000000020[9] == 6) {
    if ((*psVar2 == -0x1968731b) && ((short)psVar2[1] == -0x686a)) {
      uStack_4c8 = 0x16;
      goto LAB_00a57bc7;
    }
    if ((*psVar2 == -0x19555b1b) && ((short)psVar2[1] == -0x686a)) {
      uStack_4c8 = 0x14;
      goto LAB_00a57bc7;
    }
  }
  uStack_4c8 = 0x15;
LAB_00a57bc7:
  uStack_408 = uStack_450;
  uStack_400 = uStack_448;
  puStack_3f8 = puStack_440;
  uStack_3f0 = uStack_438;
  uStack_3e8 = uStack_430;
  uStack_3e0 = uStack_428;
  uStack_3d8 = uStack_420;
  uStack_3d0 = uVar3;
  uStack_3c8 = uVar4;
  func_0x004655f8();
  uStack_2f0 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
  puStack_2f8 = &UNK_00c42c20;
  uStack_2e0 = func_0x0040ab80(uStack_488,uStack_4a8);
  puStack_2e8 = &UNK_00c42c20;
  uStack_2d0 = func_0x0040ab80(puStack_490,uStack_4d0);
  puStack_2d8 = &UNK_00c42c20;
  uStack_2c0 = func_0x0040ab00(dStack_4d8);
  puStack_2c8 = &UNK_00c42360;
  uStack_2b0 = func_0x0040ab00(*(undefined8 *)(param_3 + 0x98));
  puStack_2b8 = &UNK_00c415a0;
  uStack_2a0 = func_0x0040ab00(*(undefined8 *)(param_3 + 0xa0));
  puStack_2a8 = &UNK_00c415a0;
  uStack_290 = func_0x0040ab00(*(undefined8 *)(param_3 + 0xa8));
  puStack_298 = &UNK_00c415a0;
  uStack_280 = func_0x0040ab80(uStack_1e0,uStack_1d8);
  puStack_288 = &UNK_00c42c20;
  uStack_270 = func_0x0040ab00(uStack_1d0);
  puStack_278 = &UNK_00c42360;
  uStack_260 = func_0x0040ab00(dStack_4b0);
  puStack_268 = &UNK_00c415a0;
  uStack_250 = func_0x0040ab00(uStack_4b8);
  puStack_258 = &UNK_00c415a0;
  uStack_240 = func_0x0040ab00(uStack_4c0);
  puStack_248 = &UNK_00c415a0;
  uStack_230 = func_0x0040ab00(uStack_4c8);
  puStack_238 = &UNK_00c42360;
  uStack_220 = func_0x0040aa80(uStack_4d4);
  puStack_228 = &UNK_00c423e0;
  uStack_210 = func_0x0040ab00(*puStack0000000000000020);
  puStack_218 = &UNK_00c42360;
  auVar7 = func_0x004cc9c0(&UNK_00d4bc21,0x84,&puStack_2f8,0xf,0xf);
  func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
  uStack_478 = func_0x0040ab80(uStack_488,uStack_4a8);
  puStack_480 = &UNK_00c42c20;
  func_0x004cc9c0(&UNK_00cd808e,0xb,&puStack_480,1,1);
  auStack_370 = func_0x00465626();
  uStack_360 = (uint)dStack_4d8;
  uStack_358 = *(undefined8 *)(param_3 + 0x98);
  uStack_350 = *(undefined8 *)(param_3 + 0xa0);
  uStack_348 = *(undefined8 *)(param_3 + 0xa8);
  uStack_340 = uStack_1d0;
  dStack_338 = dStack_4b0;
  uStack_330 = uStack_4b8;
  uStack_328 = uStack_4c0;
  func_0x0044eaa0(0,&UNK_00cd4f5e,8,uStack_488,uStack_4a8);
  auVar7 = func_0x0046597e();
  func_0x00a662e0(puStack0000000000000008,param_3,auVar7._0_8_,auVar7._8_8_);
  uStack_478 = func_0x0040ab80(uStack_488,uStack_4a8);
  puStack_480 = &UNK_00c42c20;
  auVar7 = func_0x004cc9c0(&UNK_00cf79b1,0x1d,&puStack_480,1,1);
  func_0x00ae7be0(puStack0000000000000008,param_2,param_3,auVar7._0_8_,auVar7._8_8_,&UNK_00cdfc93,
                  0x10);
  return;
}

