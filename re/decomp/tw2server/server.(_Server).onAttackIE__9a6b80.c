
void func_9a6b80(undefined8 *param_1,int param_2,int param_3)

{
  char cVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  undefined8 extraout_RCX;
  int extraout_RCX_00;
  undefined *puVar4;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RBX;
  sdword *extraout_RBX_00;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  int unaff_R14;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Db;
  undefined1 auVar5 [16];
  undefined8 *puStack0000000000000008;
  undefined8 uStack_5f0;
  undefined1 auStack_570 [275];
  char cStack_45d;
  sdword sStack_45c;
  sdword sStack_458;
  sdword sStack_454;
  undefined8 uStack_450;
  double dStack_448;
  double dStack_440;
  undefined8 uStack_438;
  undefined8 uStack_430;
  undefined4 *puStack_428;
  int iStack_420;
  undefined8 uStack_418;
  undefined8 uStack_410;
  undefined *puStack_408;
  undefined8 uStack_400;
  undefined *puStack_3f8;
  undefined8 uStack_3f0;
  undefined *puStack_3e8;
  undefined8 uStack_3e0;
  undefined8 uStack_3d8;
  sdword *psStack_3d0;
  int iStack_3c8;
  undefined8 uStack_3c0;
  undefined8 uStack_3b8;
  undefined4 uStack_3b0;
  undefined4 uStack_3ac;
  undefined4 uStack_3a8;
  undefined4 uStack_3a4;
  undefined1 uStack_3a0;
  undefined7 uStack_39f;
  sdword *psStack_398;
  int iStack_390;
  undefined8 uStack_388;
  undefined8 uStack_380;
  undefined8 uStack_378;
  undefined8 uStack_370;
  undefined *puStack_368;
  undefined8 uStack_360;
  undefined *puStack_358;
  undefined8 uStack_350;
  undefined *puStack_348;
  undefined8 uStack_340;
  undefined *puStack_338;
  undefined8 uStack_330;
  undefined *puStack_328;
  undefined8 uStack_320;
  undefined8 auStack_318 [46];
  char cStack_1a8;
  undefined8 uStack_190;
  
  puStack0000000000000008 = param_1;
  while (auStack_570 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (*(int *)(param_3 + 0x18) < 8) {
    uStack_400 = func_0x0040ab00(*(int *)(param_3 + 0x18));
    puStack_408 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00d17e40,0x3a,&puStack_408,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  sStack_454 = (*(undefined4 **)(param_3 + 0x10))[1];
  if (sStack_454 == 0) {
    uStack_400 = func_0x0040aa80(**(undefined4 **)(param_3 + 0x10));
    puStack_408 = &UNK_00c42e20;
    auVar5 = func_0x004cc9c0(&UNK_00d1d5d1,0x41,&puStack_408,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    sStack_458 = func_0x009a41e0(puStack0000000000000008,param_2);
    if (sStack_458 != 0) {
      func_0x009a4fa0(puStack0000000000000008,sStack_458);
      func_0x009a6760(puStack0000000000000008,param_2,sStack_458);
    }
    return;
  }
  uVar2 = func_0x009870a0();
  cVar1 = func_0x00a1d040(puStack0000000000000008,param_2,uVar2,&UNK_00cd98ef,0xc);
  if (cVar1 != '\0') {
    return;
  }
  uVar2 = func_0x009870a0(puStack0000000000000008,param_2);
  func_0x00a75080(puStack0000000000000008,param_2,uVar2,&UNK_00cf9919,0x1e);
  puVar3 = (undefined4 *)func_0x009a2280(sStack_454);
  if (puVar3 == (undefined4 *)0x0) {
    puStack_428 = puVar3;
    func_0x004655c6();
    func_0x00b25e60(sStack_454);
    uStack_190 = uStack_5f0;
    func_0x00465890();
    auStack_318[0] = uStack_190;
    cVar1 = func_0x00465890();
    if ((cVar1 == '\0') || (cStack_1a8 != '\0')) {
      puVar3 = puStack_428;
    }
    else {
      puVar3 = (undefined4 *)func_0x00b2dc60(puStack0000000000000008,auStack_318);
    }
  }
  if (puVar3 == (undefined4 *)0x0) {
    uStack_400 = func_0x0040aa80(sStack_454);
    puStack_408 = &UNK_00c423e0;
    auVar5 = func_0x004cc9c0(&UNK_00d1b0ee,0x3e,&puStack_408,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  puStack_428 = puVar3;
  if (*(char *)(puVar3 + 0x29) != '\0') {
    uStack_3f0 = func_0x0040aa80(sStack_454);
    puStack_3f8 = &UNK_00c423e0;
    uStack_3e0 = func_0x0040ab80(*(undefined8 *)(puStack_428 + 2),*(undefined8 *)(puStack_428 + 4));
    puStack_3e8 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d144c6,0x36,&puStack_3f8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  cVar1 = func_0x00a759a0(param_2,puVar3);
  if (cVar1 == '\0') {
    uStack_450 = extraout_RCX;
    uStack_430 = extraout_RBX;
    auVar5 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(param_2 + 0xc0),
                             *(undefined8 *)(param_2 + 200));
    iStack_420 = auVar5._0_8_;
    if (iStack_420 == 0) {
      uVar2 = 1;
      puVar4 = &UNK_00cd071f;
    }
    else {
      puVar4 = *(undefined **)(iStack_420 + 0x50);
      uVar2 = *(undefined8 *)(iStack_420 + 0x58);
    }
    func_0x00465630(iStack_420,auVar5._8_8_,puVar4,&psStack_398);
    uStack_360 = func_0x0040ab80(extraout_RCX_01,uVar2);
    puStack_368 = &UNK_00c42c20;
    uStack_350 = func_0x0040aa80(*puStack_428);
    puStack_358 = &UNK_00c423e0;
    uStack_340 = func_0x0040ab80(*(undefined8 *)(puStack_428 + 2),*(undefined8 *)(puStack_428 + 4));
    puStack_348 = &UNK_00c42c20;
    uStack_330 = func_0x0040ab80(uStack_430,uStack_450);
    puStack_338 = &UNK_00c42c20;
    uStack_320 = func_0x0040ab80(*(undefined8 *)(puStack_428 + 0x24),
                                 *(undefined8 *)(puStack_428 + 0x26));
    puStack_328 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d262f1,0x4c,&puStack_368,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    if (iStack_420 != 0) {
      func_0x00ae7be0(puStack0000000000000008,param_2,iStack_420,&UNK_00d01dc3,0x24,&UNK_00cf63f6,
                      0x1c);
    }
    return;
  }
  sStack_45c = func_0x009a41e0(puStack0000000000000008,param_2);
  if (sStack_45c == 0) {
    func_0x00530e00(*puStack0000000000000008,&UNK_00d3b2f2,100);
    return;
  }
  cVar1 = func_0x00a62c40(puStack0000000000000008,sStack_45c,sStack_454);
  if (cVar1 != '\0') {
    uStack_3f0 = func_0x0040aa80(sStack_45c);
    puStack_3f8 = &UNK_00c423e0;
    uStack_3e0 = func_0x0040aa80(sStack_454);
    puStack_3e8 = &UNK_00c423e0;
    auVar5 = func_0x004cc9c0(&UNK_00d434c6,0x71,&puStack_3f8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    func_0x009a4fa0(puStack0000000000000008,sStack_45c);
    func_0x009a6760(puStack0000000000000008,param_2,sStack_45c);
    return;
  }
  cStack_45d = func_0x009a78e0(puStack0000000000000008,param_2,puStack_428);
  dStack_440 = (double)CONCAT44(extraout_XMM0_Db,extraout_XMM0_Da);
  dStack_448 = (double)func_0x009a7700(puStack0000000000000008,param_2);
  uStack_410 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(param_2 + 0xc0),
                               *(undefined8 *)(param_2 + 200));
  uStack_438 = func_0x0094a000(puStack0000000000000008,&uStack_410,1,1);
  uVar2 = func_0x00949aa0(sStack_45c);
  uStack_3a0 = func_0x0094a120(SUB84(dStack_448,0),puStack0000000000000008,param_2,sStack_45c,
                               puStack_428,&UNK_00cd979f,0xc,uStack_438,uVar2,1);
  uStack_3d8 = CONCAT71(uStack_39f,uStack_3a0);
  uStack_378._0_4_ = (undefined4)extraout_R8;
  uStack_378._4_4_ = (undefined4)((uint)extraout_R8 >> 0x20);
  uStack_370._0_4_ = (undefined4)extraout_R9;
  uStack_370._4_4_ = (undefined4)((uint)extraout_R9 >> 0x20);
  uStack_3b0 = (undefined4)uStack_378;
  uStack_3ac = uStack_378._4_4_;
  uStack_3a8 = (undefined4)uStack_370;
  uStack_3a4 = uStack_370._4_4_;
  psStack_3d0 = extraout_RBX_00;
  iStack_3c8 = extraout_RCX_00;
  uStack_3c0 = extraout_RDI;
  uStack_3b8 = extraout_RSI;
  psStack_398 = extraout_RBX_00;
  iStack_390 = extraout_RCX_00;
  uStack_388 = extraout_RDI;
  uStack_380 = extraout_RSI;
  uStack_378 = extraout_R8;
  uStack_370 = extraout_R9;
  cVar1 = func_0x009a4400(puStack0000000000000008,param_2,sStack_45c,sStack_454);
  if (cVar1 != '\0') {
    if ((char)uStack_3d8 == '\0') {
      uStack_418 = *puStack0000000000000008;
      auVar5 = func_0x0044eaa0(0,CONCAT44(uStack_3ac,uStack_3b0),CONCAT44(uStack_3a4,uStack_3a8),
                               &UNK_00d306d9,0x57);
      func_0x00530e00(uStack_418,auVar5._0_8_,auVar5._8_8_);
      if ((iStack_3c8 != 4) || (*psStack_3d0 != 0x74736964)) {
        return;
      }
    }
    if (cStack_45d != '\0') {
      if (dStack_448 < dStack_440) {
        func_0x00465630();
        uStack_360 = func_0x0040aa80(sStack_45c);
        puStack_368 = &UNK_00c423e0;
        uStack_350 = func_0x0040aa80(sStack_454);
        puStack_358 = &UNK_00c423e0;
        uStack_340 = func_0x0040ab80(*(undefined8 *)(puStack_428 + 2),
                                     *(undefined8 *)(puStack_428 + 4));
        puStack_348 = &UNK_00c42c20;
        uStack_330 = func_0x0040ab00(dStack_440);
        puStack_338 = &UNK_00c415a0;
        uStack_320 = func_0x0040ab00(dStack_448);
        puStack_328 = &UNK_00c415a0;
        auVar5 = func_0x004cc9c0(&UNK_00d4698d,0x78,&puStack_368,5,5);
        func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
        return;
      }
    }
    func_0x009a8280(puStack0000000000000008,param_2,sStack_45c,puStack_428);
  }
  return;
}

