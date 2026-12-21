
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9bfea0(undefined8 *param_1,int param_2,undefined8 param_3,int param_4,int param_5,
                undefined8 param_6,undefined4 param_7)

{
  undefined4 uVar1;
  undefined8 *puVar2;
  char extraout_BL;
  int unaff_R14;
  bool bVar3;
  undefined8 in_XMM15_Qb;
  undefined1 auVar4 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000020;
  int iStack0000000000000028;
  undefined8 uStack_490;
  undefined1 auStack_410 [34];
  undefined1 uStack_3ee;
  char cStack_3ed;
  undefined4 uStack_3ec;
  int iStack_3e8;
  undefined8 uStack_3e0;
  uint uStack_3d8;
  uint uStack_3d0;
  undefined8 uStack_3c8;
  undefined *puStack_3c0;
  undefined8 uStack_3b8;
  undefined *puStack_3b0;
  undefined8 uStack_3a8;
  undefined *puStack_3a0;
  undefined8 uStack_398;
  undefined *puStack_390;
  undefined8 uStack_388;
  undefined1 auStack_380 [8];
  undefined4 uStack_378;
  undefined4 uStack_374;
  undefined1 *puStack_370;
  undefined1 auStack_350 [8];
  undefined4 uStack_348;
  undefined4 uStack_344;
  undefined1 *puStack_340;
  undefined *puStack_320;
  undefined8 uStack_318;
  undefined *puStack_310;
  undefined8 uStack_308;
  undefined *puStack_300;
  undefined8 uStack_2f8;
  undefined *puStack_2f0;
  undefined8 uStack_2e8;
  undefined *puStack_2e0;
  undefined8 uStack_2d8;
  undefined *puStack_2d0;
  undefined8 uStack_2c8;
  undefined *puStack_2c0;
  undefined8 uStack_2b8;
  undefined *puStack_2b0;
  undefined *puStack_2a8;
  undefined8 uStack_2a0;
  undefined8 uStack_298;
  undefined8 uStack_290;
  undefined1 auStack_208 [152];
  undefined8 uStack_170;
  undefined1 auStack_d8 [208];
  
  puStack0000000000000008 = param_1;
  iStack0000000000000028 = param_5;
  iStack0000000000000020 = param_4;
  while (uStack_348 = (undefined4)in_XMM15_Qb, auStack_410 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 == 0) {
    return;
  }
  if (iStack0000000000000028 < 6) {
    uStack_398 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_3a0 = &UNK_00c42c20;
    uStack_388 = func_0x0040ab00(iStack0000000000000028);
    puStack_390 = &UNK_00c42360;
    auVar4 = func_0x004cc9c0(&UNK_00d3eba2,0x6a,&puStack_3a0,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  uStack_3d0 = (uint)*(byte *)(iStack0000000000000020 + 4);
  uStack_3d8 = (uint)*(byte *)(iStack0000000000000020 + 5);
  uStack_3ec = param_7;
  uStack_3c8 = param_3;
  uStack_3a8 = func_0x0040ab00(param_3);
  puStack_3b0 = &UNK_00c42360;
  auVar4 = func_0x004cc9c0(&UNK_00cd0a6f,3,&puStack_3b0,1,1);
  uStack_3e0 = auVar4._8_8_;
  uStack_3b8 = auVar4._0_8_;
  func_0x00465619();
  func_0x007ddc00(uStack_3c8);
  uStack_170 = uStack_490;
  func_0x00465962();
  uStack_2a0 = uStack_170;
  cStack_3ed = extraout_BL;
  func_0x00465962();
  if (cStack_3ed == '\0') {
    uStack_298 = uStack_3b8;
    uStack_290 = uStack_3e0;
  }
  uStack_3e0 = uStack_290;
  uStack_3b8 = uStack_298;
  if (uStack_3d0 != 1) {
    func_0x00465622();
    uStack_318 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_320 = &UNK_00c42c20;
    uStack_308 = func_0x0040ab80(uStack_3b8,uStack_3e0);
    puStack_310 = &UNK_00c42c20;
    uStack_2f8 = func_0x0040ab00(uStack_3c8);
    puStack_300 = &UNK_00c42360;
    uStack_2e8 = func_0x0040aa80(uStack_3ec);
    puStack_2f0 = &UNK_00c423e0;
    uStack_2d8 = func_0x0040ab00(uStack_3d0);
    puStack_2e0 = &UNK_00c42360;
    uStack_2c8 = func_0x0040ab00(uStack_3d8);
    puStack_2d0 = &UNK_00c42360;
    uStack_2b8 = func_0x0040ab00(iStack0000000000000028);
    puStack_2c0 = &UNK_00c42360;
    puStack_2b0 = &UNK_00c42360;
    puStack_2a8 = &UNK_0100fc98;
    auVar4 = func_0x004cc9c0(&UNK_00d55994,0xa4,&puStack_320,8,8);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  uStack_378 = uStack_348;
  func_0x00465602();
  puStack_340 = auStack_d8;
  uVar1 = func_0x0044fd20();
  _uStack_348 = CONCAT44(uVar1,uStack_348);
  puVar2 = (undefined8 *)func_0x00411520(&UNK_00c58b20,auStack_350,1);
  puVar2[1] = 6;
  if (_runtime_writeBarrier == 0) {
    *puVar2 = &UNK_00cd2e4f;
  }
  else {
    func_0x00464fc0();
  }
  puVar2 = (undefined8 *)func_0x00411520(&UNK_00c58b20,auStack_350,2);
  puVar2[1] = 6;
  if (_runtime_writeBarrier == 0) {
    *puVar2 = &UNK_00cd33f5;
  }
  else {
    func_0x00464fc0();
  }
  puVar2 = (undefined8 *)func_0x00411520(&UNK_00c58b20,auStack_350,3);
  puVar2[1] = 0xc;
  if (_runtime_writeBarrier == 0) {
    *puVar2 = &UNK_00cd98bf;
  }
  else {
    func_0x00464fc0();
  }
  puVar2 = (undefined8 *)func_0x00411520(&UNK_00c58b20,auStack_350,4);
  puVar2[1] = 0xc;
  if (_runtime_writeBarrier == 0) {
    *puVar2 = &UNK_00cd9a93;
  }
  else {
    func_0x00464fc0();
  }
  puVar2 = (undefined8 *)func_0x00411520(&UNK_00c58b20,auStack_350,5);
  puVar2[1] = 0xc;
  if (_runtime_writeBarrier == 0) {
    *puVar2 = &UNK_00cd952f;
  }
  else {
    func_0x00464fc0();
  }
  puVar2 = (undefined8 *)func_0x004111e0(&UNK_00c58b20,auStack_350,uStack_3d8);
  iStack_3e8 = puVar2[1];
  bVar3 = iStack_3e8 == 0;
  if (bVar3) {
    iStack_3e8 = 6;
  }
  puStack_3c0 = (undefined *)*puVar2;
  if (bVar3) {
    puStack_3c0 = &UNK_00cd3239;
  }
  if ((int)uStack_3d8 < 3) {
    if (uStack_3d8 == 1) {
      func_0x009bf280(puStack0000000000000008,param_2,uStack_3c8);
      cStack_3ed = '\x01';
      goto LAB_009c036b;
    }
    if (uStack_3d8 == 2) {
      cStack_3ed = func_0x009ca2e0(puStack0000000000000008,param_2,uStack_3c8);
      goto LAB_009c036b;
    }
  }
  else {
    if (uStack_3d8 == 3) {
      cStack_3ed = func_0x009cabe0(puStack0000000000000008,param_2,uStack_3c8);
      goto LAB_009c036b;
    }
    if (uStack_3d8 == 4) {
      cStack_3ed = func_0x009cb080(puStack0000000000000008,param_2,uStack_3c8);
      goto LAB_009c036b;
    }
    if (uStack_3d8 == 5) {
      cStack_3ed = func_0x009cb740(puStack0000000000000008,param_2,uStack_3c8);
      goto LAB_009c036b;
    }
  }
  cStack_3ed = '\0';
LAB_009c036b:
  func_0x00465622();
  uStack_318 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
  puStack_320 = &UNK_00c42c20;
  uStack_308 = func_0x0040ab80(uStack_3b8,uStack_3e0);
  puStack_310 = &UNK_00c42c20;
  uStack_2f8 = func_0x0040ab00(uStack_3c8);
  puStack_300 = &UNK_00c42360;
  uStack_2e8 = func_0x0040aa80(uStack_3ec);
  puStack_2f0 = &UNK_00c423e0;
  uStack_2d8 = func_0x0040ab80(puStack_3c0,iStack_3e8);
  puStack_2e0 = &UNK_00c42c20;
  uStack_2c8 = func_0x0040ab00(uStack_3d0);
  puStack_2d0 = &UNK_00c42360;
  uStack_2b8 = func_0x0040ab00(uStack_3d8);
  puStack_2c0 = &UNK_00c42360;
  func_0x00465619();
  puStack_370 = auStack_208;
  uVar1 = func_0x0044fd20();
  _uStack_378 = CONCAT44(uVar1,uStack_378);
  uStack_3ee = 1;
  puVar2 = (undefined8 *)func_0x0040ea80(&UNK_00c576e0,auStack_380,&uStack_3ee);
  puVar2[1] = 9;
  if (_runtime_writeBarrier == 0) {
    *puVar2 = &UNK_00cd5e64;
  }
  else {
    func_0x00464fc0();
  }
  uStack_3ee = 0;
  puVar2 = (undefined8 *)func_0x0040ea80(&UNK_00c576e0,auStack_380,&uStack_3ee);
  puVar2[1] = 0x5f;
  if (_runtime_writeBarrier == 0) {
    *puVar2 = &UNK_00d36f97;
  }
  else {
    func_0x00464fc0();
  }
  puVar2 = (undefined8 *)func_0x0040e400(&UNK_00c576e0,auStack_380,&cStack_3ed);
  puStack_2a8 = (undefined *)func_0x0040ab80(*puVar2,puVar2[1]);
  puStack_2b0 = &UNK_00c42c20;
  auVar4 = func_0x004cc9c0(&UNK_00d474d7,0x79,&puStack_320,8,8);
  func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
  return;
}

