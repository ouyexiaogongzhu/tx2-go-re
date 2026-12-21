
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a56100(undefined8 *param_1,int param_2,undefined8 *param_3,undefined4 param_4,int param_5,
                int param_6)

{
  sdword *psVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  bool bVar4;
  char cVar5;
  undefined1 (*pauVar6) [16];
  undefined8 *puVar7;
  int iVar8;
  char extraout_BL;
  char extraout_BL_00;
  char extraout_BL_01;
  char extraout_BL_02;
  char extraout_BL_03;
  int extraout_RBX;
  undefined8 extraout_RSI;
  int unaff_R14;
  undefined1 auVar9 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000028;
  undefined1 auStack_690 [144];
  dword dStack_600;
  undefined4 uStack_5fc;
  undefined8 uStack_5f8;
  undefined8 uStack_5f0;
  undefined8 uStack_5e8;
  undefined8 uStack_5e0;
  int iStack_5d8;
  undefined8 uStack_5d0;
  undefined8 uStack_5c8;
  undefined8 uStack_5c0;
  double dStack_5b8;
  int iStack_5b0;
  uint uStack_5a8;
  int iStack_5a0;
  int iStack_598;
  uint uStack_590;
  uint uStack_588;
  undefined *puStack_580;
  undefined8 uStack_578;
  undefined8 uStack_570;
  undefined8 uStack_568;
  undefined8 uStack_560;
  int iStack_558;
  undefined *puStack_550;
  undefined *puStack_548;
  undefined *puStack_540;
  undefined8 uStack_538;
  undefined *puStack_530;
  undefined8 uStack_528;
  undefined *puStack_520;
  undefined8 uStack_518;
  undefined *puStack_510;
  undefined8 uStack_508;
  undefined *puStack_500;
  undefined8 uStack_4f8;
  undefined *puStack_4f0;
  undefined8 uStack_4e8;
  undefined *puStack_4e0;
  undefined8 uStack_4d8;
  undefined *puStack_4d0;
  undefined8 uStack_4c8;
  undefined *puStack_4c0;
  undefined *puStack_4b8;
  undefined8 uStack_4b0;
  undefined8 uStack_4a8;
  undefined *puStack_4a0;
  undefined8 uStack_498;
  undefined8 uStack_490;
  undefined8 uStack_488;
  undefined8 uStack_480;
  dword dStack_478;
  undefined4 uStack_474;
  undefined4 uStack_470;
  undefined4 uStack_46c;
  undefined8 uStack_468;
  undefined8 uStack_460;
  undefined *puStack_458;
  undefined8 uStack_450;
  undefined8 uStack_448;
  undefined8 uStack_440;
  undefined8 uStack_438;
  undefined8 uStack_430;
  undefined8 uStack_428;
  undefined *puStack_420;
  undefined8 uStack_418;
  undefined *puStack_410;
  undefined8 uStack_408;
  undefined *puStack_400;
  undefined8 uStack_3f8;
  undefined *puStack_3f0;
  undefined8 uStack_3e8;
  undefined *puStack_3e0;
  undefined8 uStack_3d8;
  undefined *puStack_3d0;
  undefined8 uStack_3c8;
  undefined *puStack_3c0;
  undefined8 uStack_3b8;
  undefined *puStack_3b0;
  undefined8 uStack_3a8;
  undefined *puStack_3a0;
  undefined8 uStack_398;
  undefined *puStack_390;
  undefined8 uStack_388;
  undefined *puStack_380;
  undefined8 uStack_378;
  undefined *puStack_370;
  undefined *puStack_368;
  undefined1 auStack_360 [16];
  uint uStack_350;
  undefined8 uStack_348;
  undefined8 uStack_340;
  undefined8 uStack_338;
  undefined8 uStack_330;
  double dStack_328;
  undefined8 uStack_320;
  undefined8 uStack_318;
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
  while (auStack_690 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if ((param_2 == 0) || (param_3 == (undefined8 *)0x0)) {
    return;
  }
  if (param_6 < 6) {
    uStack_538 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_540 = &UNK_00c42c20;
    uStack_528 = func_0x0040ab00(param_6);
    puStack_530 = &UNK_00c42360;
    auVar9 = func_0x004cc9c0(&UNK_00d40901,0x6d,&puStack_540,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  uStack_590 = (uint)*(byte *)(iStack0000000000000028 + 4);
  uStack_588 = (uint)*(byte *)(iStack0000000000000028 + 5);
  uStack_5fc = param_4;
  if (uStack_590 != 3) {
    func_0x00465626();
    uStack_3c8 = func_0x0040ab80(*(undefined8 *)(extraout_RBX + 0xc0),
                                 *(undefined8 *)(extraout_RBX + 200));
    puStack_3d0 = &UNK_00c42c20;
    uStack_3b8 = func_0x0040ab80(param_3[8],param_3[9]);
    puStack_3c0 = &UNK_00c42c20;
    uStack_3a8 = func_0x0040ab00(*param_3);
    puStack_3b0 = &UNK_00c42360;
    uStack_398 = func_0x0040aa80(uStack_5fc);
    puStack_3a0 = &UNK_00c423e0;
    uStack_388 = func_0x0040ab00(uStack_590);
    puStack_390 = &UNK_00c42360;
    uStack_378 = func_0x0040ab00(uStack_588);
    puStack_380 = &UNK_00c42360;
    puStack_370 = &UNK_00c42360;
    puStack_368 = &UNK_0100fbe8;
    auVar9 = func_0x004cc9c0(&UNK_00d4e321,0x8c,&puStack_3d0,7,7);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  iStack_558 = func_0x009870a0();
  if (iStack_558 == 0) {
    return;
  }
  if (((((param_3[2] == 9) && (*(int *)param_3[1] == -0x441b7e7f165f431c)) &&
       ((char)((int *)param_3[1])[1] == -0x67)) &&
      ((param_3[9] == 6 && (*(sdword *)param_3[8] == -0x19555b1b)))) &&
     ((short)((sdword *)param_3[8])[1] == -0x686a)) {
    func_0x00a576a0(puStack0000000000000008,param_2,iStack_558,param_3,uStack_588,uStack_5fc);
    return;
  }
  if ((uStack_588 == 0) || (8 < (int)uStack_588)) {
    iVar8 = 0;
    uStack_560 = 0;
    bVar4 = false;
  }
  else {
    puVar7 = (undefined8 *)func_0x00411380(&UNK_00c58b20,_tx2_internal_config_SchoolNames);
    iVar8 = puVar7[1];
    uStack_560 = *puVar7;
    if ((extraout_BL == '\0') || (iVar8 == 0)) {
      iVar8 = 0;
      uStack_560 = 0;
      bVar4 = false;
    }
    else {
      bVar4 = true;
    }
  }
  if (!bVar4) {
    uStack_538 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_540 = &UNK_00c42c20;
    uStack_528 = func_0x0040ab00(uStack_588);
    puStack_530 = &UNK_00c42360;
    auVar9 = func_0x004cc9c0(&UNK_00d2c8db,0x52,&puStack_540,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  iStack_5d8 = iVar8;
  if (0x1d < *(int *)(iStack_558 + 0x2d0)) {
    uStack_4e8 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_4f0 = &UNK_00c42c20;
    uStack_4d8 = func_0x0040ab80(uStack_560,iStack_5d8);
    puStack_4e0 = &UNK_00c42c20;
    uStack_4c8 = func_0x0040ab00(*(undefined8 *)(iStack_558 + 0x2d0));
    puStack_4d0 = &UNK_00c42360;
    puStack_4c0 = &UNK_00c42360;
    puStack_4b8 = &UNK_0100fd18;
    auVar9 = func_0x004cc9c0(&UNK_00d1ec4b,0x43,&puStack_4f0,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    puStack_550 = &UNK_00c42360;
    puStack_548 = &UNK_0100fd18;
    auVar9 = func_0x004cc9c0(&UNK_00d096be,0x2b,&puStack_550,1,1);
    func_0x00ae7be0(puStack0000000000000008,param_2,iStack_558,auVar9._0_8_,auVar9._8_8_,
                    &UNK_00ce5842,0x13);
    return;
  }
  if (*(int *)(iStack_558 + 0x2d0) < 10) {
    uStack_4e8 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_4f0 = &UNK_00c42c20;
    uStack_4d8 = func_0x0040ab80(uStack_560,iStack_5d8);
    puStack_4e0 = &UNK_00c42c20;
    uStack_4c8 = func_0x0040ab00(*(undefined8 *)(iStack_558 + 0x2d0));
    puStack_4d0 = &UNK_00c42360;
    puStack_4c0 = &UNK_00c42360;
    puStack_4b8 = &UNK_0100fed8;
    auVar9 = func_0x004cc9c0(&UNK_00d20e31,0x46,&puStack_4f0,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    puStack_550 = &UNK_00c42360;
    puStack_548 = &UNK_0100fed8;
    auVar9 = func_0x004cc9c0(&UNK_00d02f0d,0x25,&puStack_550,1,1);
    func_0x00ae7be0(puStack0000000000000008,param_2,iStack_558,auVar9._0_8_,auVar9._8_8_,
                    &UNK_00ce5842,0x13);
    return;
  }
  uStack_5a8 = *(uint *)(iStack_558 + 0x2c8);
  if ((uStack_5a8 - 1 < 8) && (uStack_5a8 != uStack_588)) {
    pauVar6 = (undefined1 (*) [16])
              func_0x00411380(&UNK_00c58b20,_tx2_internal_config_SchoolNames,uStack_5a8);
    auVar9 = *pauVar6;
    if (extraout_BL_00 == '\0') {
      puStack_548 = (undefined *)func_0x0040ab00(uStack_5a8);
      puStack_550 = &UNK_00c42360;
      auVar9 = func_0x004cc9c0(&UNK_00cd6fa4,10,&puStack_550,1,1);
    }
    uStack_5e0 = auVar9._8_8_;
    uStack_568 = auVar9._0_8_;
    uStack_518 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_520 = &UNK_00c42c20;
    uStack_508 = func_0x0040ab80(uStack_568,uStack_5e0);
    puStack_510 = &UNK_00c42c20;
    uStack_4f8 = func_0x0040ab80(uStack_560,iStack_5d8);
    puStack_500 = &UNK_00c42c20;
    auVar9 = func_0x004cc9c0(&UNK_00d33aa0,0x5a,&puStack_520,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  if (((param_3[2] == 9) && (*(int *)param_3[1] == -0x441b7e7f165f431c)) &&
     ((char)((int *)param_3[1])[1] == -0x67)) {
    psVar1 = (sdword *)param_3[8];
    if (param_3[9] == 6) {
      if ((*psVar1 == -0x1968731b) && ((short)psVar1[1] == -0x686a)) {
        iStack_5b0 = 5;
        iStack_598 = 8;
        bVar4 = true;
      }
      else {
        if ((*psVar1 != -0x1968721b) || ((short)psVar1[1] != -0x686a)) goto LAB_00a56515;
        iStack_5b0 = 1;
        iStack_598 = 4;
        bVar4 = true;
      }
    }
    else {
LAB_00a56515:
      iStack_5b0 = 0;
      iStack_598 = 0;
      bVar4 = false;
    }
  }
  else {
    iStack_5b0 = 0;
    iStack_598 = 0;
    bVar4 = false;
  }
  if (!bVar4) {
    return;
  }
  if (((int)uStack_588 < iStack_5b0) || (iStack_598 < (int)uStack_588)) {
    pauVar6 = (undefined1 (*) [16])
              func_0x00411380(&UNK_00c58b20,_tx2_internal_config_SchoolNames,iStack_5b0);
    auVar9 = *pauVar6;
    if (extraout_BL_01 == '\0') {
      puStack_548 = (undefined *)func_0x0040ab00(iStack_5b0);
      puStack_550 = &UNK_00c42360;
      auVar9 = func_0x004cc9c0(&UNK_00cd6fa4,10,&puStack_550,1,1);
    }
    uStack_5e8 = auVar9._8_8_;
    uStack_570 = auVar9._0_8_;
    pauVar6 = (undefined1 (*) [16])
              func_0x00411380(&UNK_00c58b20,_tx2_internal_config_SchoolNames,iStack_598);
    auVar9 = *pauVar6;
    if (extraout_BL_02 == '\0') {
      puStack_548 = (undefined *)func_0x0040ab00(iStack_598);
      puStack_550 = &UNK_00c42360;
      auVar9 = func_0x004cc9c0(&UNK_00cd6fa4,10,&puStack_550,1,1);
    }
    uStack_5f0 = auVar9._8_8_;
    uStack_578 = auVar9._0_8_;
    func_0x00465630();
    uStack_418 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_420 = &UNK_00c42c20;
    uStack_408 = func_0x0040ab80(param_3[8],param_3[9]);
    puStack_410 = &UNK_00c42c20;
    uStack_3f8 = func_0x0040ab80(uStack_560,iStack_5d8);
    puStack_400 = &UNK_00c42c20;
    uStack_3e8 = func_0x0040ab80(uStack_570,uStack_5e8);
    puStack_3f0 = &UNK_00c42c20;
    uStack_3d8 = func_0x0040ab80(uStack_578,uStack_5f0);
    puStack_3e0 = &UNK_00c42c20;
    auVar9 = func_0x004cc9c0(&UNK_00d2bb70,0x51,&puStack_420,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  func_0x004655f4();
  func_0x007e3540(extraout_RSI,iVar8);
  func_0x00465900();
  cVar5 = func_0x00465900();
  if (cVar5 == '\0') {
    uStack_538 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_540 = &UNK_00c42c20;
    uStack_528 = func_0x0040ab80(uStack_560,iStack_5d8);
    puStack_530 = &UNK_00c42c20;
    auVar9 = func_0x004cc9c0(&UNK_00d4a5d3,0x80,&puStack_540,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    func_0x00ae7be0(puStack0000000000000008,param_2,iStack_558,&UNK_00d01967,0x24,&UNK_00cebf5e,0x16
                   );
    return;
  }
  dStack_5b8 = dStack_120 + 2.0;
  uStack_5c0 = uStack_118;
  uStack_5c8 = uStack_110;
  dStack_600 = *(dword *)(iStack_558 + 0x94);
  iStack_5a0 = 1;
  while( true ) {
    puVar7 = (undefined8 *)func_0x00411380(&UNK_00c590c0,_tx2_internal_looks_Birthplaces,iStack_5a0)
    ;
    uStack_4b0 = *puVar7;
    uStack_4a8 = puVar7[1];
    puStack_4a0 = (undefined *)puVar7[2];
    uStack_498 = puVar7[3];
    uStack_490 = puVar7[4];
    uStack_488 = puVar7[5];
    uStack_480 = puVar7[6];
    uVar2 = puVar7[7];
    uVar3 = puVar7[8];
    uStack_430._0_4_ = (dword)uVar2;
    uStack_430._4_4_ = (undefined4)((uint)uVar2 >> 0x20);
    uStack_428._0_4_ = (undefined4)uVar3;
    uStack_428._4_4_ = (undefined4)((uint)uVar3 >> 0x20);
    dStack_478 = (dword)uStack_430;
    uStack_474 = uStack_430._4_4_;
    uStack_470 = (undefined4)uStack_428;
    uStack_46c = uStack_428._4_4_;
    if (extraout_BL_03 == '\0') break;
    if ((dword)uStack_430 == dStack_600) {
      puStack_580 = puStack_4a0;
      uStack_5f8 = uStack_498;
      goto LAB_00a570f1;
    }
    iStack_5a0 = iStack_5a0 + 1;
  }
  uStack_5f8 = 9;
  puStack_580 = &UNK_00cd5fcc;
LAB_00a570f1:
  psVar1 = (sdword *)param_3[8];
  if (param_3[9] == 6) {
    if ((*psVar1 == -0x1968731b) && ((short)psVar1[1] == -0x686a)) {
      uStack_5d0 = 0x16;
      goto LAB_00a5714b;
    }
    if ((*psVar1 == -0x19555b1b) && ((short)psVar1[1] == -0x686a)) {
      uStack_5d0 = 0x14;
      goto LAB_00a5714b;
    }
  }
  uStack_5d0 = 0x15;
LAB_00a5714b:
  uStack_468 = uStack_4b0;
  uStack_460 = uStack_4a8;
  puStack_458 = puStack_4a0;
  uStack_450 = uStack_498;
  uStack_448 = uStack_490;
  uStack_440 = uStack_488;
  uStack_438 = uStack_480;
  uStack_430 = uVar2;
  uStack_428 = uVar3;
  func_0x004655fd();
  uStack_2e0 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
  puStack_2e8 = &UNK_00c42c20;
  uStack_2d0 = func_0x0040ab80(uStack_560,iStack_5d8);
  puStack_2d8 = &UNK_00c42c20;
  uStack_2c0 = func_0x0040ab80(puStack_580,uStack_5f8);
  puStack_2c8 = &UNK_00c42c20;
  uStack_2b0 = func_0x0040ab00(dStack_600);
  puStack_2b8 = &UNK_00c42360;
  uStack_2a0 = func_0x0040ab00(*(undefined8 *)(iStack_558 + 0x98));
  puStack_2a8 = &UNK_00c415a0;
  uStack_290 = func_0x0040ab00(*(undefined8 *)(iStack_558 + 0xa0));
  puStack_298 = &UNK_00c415a0;
  uStack_280 = func_0x0040ab00(*(undefined8 *)(iStack_558 + 0xa8));
  puStack_288 = &UNK_00c415a0;
  uStack_270 = func_0x0040ab80(uStack_1e0,uStack_1d8);
  puStack_278 = &UNK_00c42c20;
  uStack_260 = func_0x0040ab00(uStack_1d0);
  puStack_268 = &UNK_00c42360;
  uStack_250 = func_0x0040ab00(dStack_5b8);
  puStack_258 = &UNK_00c415a0;
  uStack_240 = func_0x0040ab00(uStack_5c0);
  puStack_248 = &UNK_00c415a0;
  uStack_230 = func_0x0040ab00(uStack_5c8);
  puStack_238 = &UNK_00c415a0;
  uStack_220 = func_0x0040ab00(uStack_5d0);
  puStack_228 = &UNK_00c42360;
  uStack_210 = func_0x0040aa80(uStack_5fc);
  puStack_218 = &UNK_00c423e0;
  auVar9 = func_0x004cc9c0(&UNK_00d41fc2,0x6f,&puStack_2e8,0xe,0xe);
  func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
  puStack_548 = (undefined *)func_0x0040ab80(uStack_560,iStack_5d8);
  puStack_550 = &UNK_00c42c20;
  func_0x004cc9c0(&UNK_00cdc1ac,0xe,&puStack_550,1,1);
  auStack_360 = func_0x00465626();
  uStack_350 = (uint)dStack_600;
  uStack_348 = *(undefined8 *)(iStack_558 + 0x98);
  uStack_340 = *(undefined8 *)(iStack_558 + 0xa0);
  uStack_338 = *(undefined8 *)(iStack_558 + 0xa8);
  uStack_330 = uStack_1d0;
  dStack_328 = dStack_5b8;
  uStack_320 = uStack_5c0;
  uStack_318 = uStack_5c8;
  func_0x0044eaa0(0,&UNK_00cd8078,0xb,uStack_560,iStack_5d8);
  auVar9 = func_0x0046597e();
  func_0x00a662e0(puStack0000000000000008,iStack_558,auVar9._0_8_,auVar9._8_8_);
  puStack_548 = (undefined *)func_0x0040ab80(uStack_560,iStack_5d8);
  puStack_550 = &UNK_00c42c20;
  auVar9 = func_0x004cc9c0(&UNK_00cf2e3c,0x1a,&puStack_550,1,1);
  func_0x00ae7be0(puStack0000000000000008,param_2,iStack_558,auVar9._0_8_,auVar9._8_8_,&UNK_00ce582f
                  ,0x13);
  return;
}

