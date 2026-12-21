
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b16fa0(undefined8 *param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  undefined8 extraout_RAX;
  int iVar2;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  int extraout_RCX_01;
  int iVar3;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  sdword *extraout_RBX_01;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 extraout_RDI_01;
  undefined8 extraout_R8;
  undefined8 extraout_R8_00;
  char extraout_R9B;
  undefined8 extraout_R9;
  int unaff_R14;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Db;
  undefined1 auVar4 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000018;
  undefined8 uStack_4c0;
  undefined1 auStack_440 [76];
  undefined4 uStack_3f4;
  int iStack_3f0;
  undefined8 uStack_3e8;
  uint uStack_3e0;
  uint uStack_3d8;
  int iStack_3d0;
  undefined8 uStack_3c8;
  undefined8 uStack_3c0;
  undefined *puStack_3b8;
  undefined8 uStack_3b0;
  undefined *puStack_3a8;
  undefined8 uStack_3a0;
  undefined *puStack_398;
  undefined8 uStack_390;
  undefined8 uStack_388;
  undefined8 uStack_380;
  undefined8 uStack_378;
  undefined4 uStack_370;
  undefined4 uStack_36c;
  undefined4 uStack_368;
  undefined4 uStack_364;
  char cStack_360;
  undefined7 uStack_35f;
  undefined8 uStack_358;
  undefined8 uStack_350;
  undefined8 uStack_348;
  undefined8 uStack_340;
  undefined *puStack_338;
  undefined8 uStack_330;
  undefined *puStack_328;
  undefined8 uStack_320;
  undefined *puStack_318;
  undefined *puStack_310;
  undefined8 uStack_308;
  sdword *psStack_300;
  int iStack_2f8;
  undefined8 uStack_2f0;
  undefined8 uStack_2e8;
  undefined4 uStack_2e0;
  undefined4 uStack_2dc;
  undefined4 uStack_2d8;
  undefined4 uStack_2d4;
  char cStack_2d0;
  undefined7 uStack_2cf;
  sdword *psStack_2c8;
  int iStack_2c0;
  undefined8 uStack_2b8;
  undefined8 uStack_2b0;
  undefined8 uStack_2a8;
  undefined8 uStack_2a0;
  undefined8 uStack_298;
  undefined8 uStack_290;
  undefined8 uStack_288;
  undefined8 uStack_280;
  undefined8 uStack_278;
  undefined8 uStack_270;
  undefined4 uStack_268;
  undefined4 uStack_264;
  undefined4 uStack_260;
  undefined4 uStack_25c;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined4 uStack_220;
  undefined4 uStack_21c;
  undefined *puStack_218;
  undefined8 uStack_210;
  undefined *puStack_208;
  undefined8 uStack_200;
  undefined *puStack_1f8;
  undefined8 uStack_1f0;
  undefined *puStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d0;
  undefined8 uStack_178;
  int iStack_100;
  undefined8 uStack_c0;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000018 = param_3;
  while (auStack_440 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 == 0) {
    return;
  }
  if (param_4 < 0xb) {
    uStack_330 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_338 = &UNK_00c42c20;
    uStack_320 = func_0x0040ab00(param_4);
    puStack_328 = &UNK_00c42360;
    puStack_318 = &UNK_00c42360;
    puStack_310 = &UNK_0100fdc8;
    auVar4 = func_0x004cc9c0(&UNK_00d5b8b5,0xba,&puStack_338,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  uStack_3d8 = (uint)*(byte *)(iStack0000000000000018 + 6);
  uStack_3e0 = (uint)*(ushort *)(iStack0000000000000018 + 4);
  uStack_3f4 = *(undefined4 *)(iStack0000000000000018 + 7);
  iStack_3d0 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(param_2 + 0xc0),
                               *(undefined8 *)(param_2 + 200));
  if ((extraout_BL == '\0') || (iStack_3d0 == 0)) {
    uStack_210 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_218 = &UNK_00c42c20;
    uStack_200 = func_0x0040ab00(uStack_3e0);
    puStack_208 = &UNK_00c42360;
    uStack_1f0 = func_0x0040ab00(uStack_3d8);
    puStack_1f8 = &UNK_00c42360;
    uStack_1e0 = func_0x0040aa80(uStack_3f4);
    puStack_1e8 = &UNK_00c423e0;
    auVar4 = func_0x004cc9c0(&UNK_00d472f3,0x79,&puStack_218,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  uStack_330 = func_0x0040ab00(uStack_3e0);
  puStack_338 = &UNK_00c42360;
  uStack_320 = func_0x0040ab00(uStack_3d8);
  puStack_328 = &UNK_00c42360;
  puStack_310 = (undefined *)func_0x0040aa80(uStack_3f4);
  puStack_318 = &UNK_00c423e0;
  auVar4 = func_0x004cc9c0(&UNK_00cf6896,0x1d,&puStack_338,3,3);
  cVar1 = func_0x00a1ccc0(puStack0000000000000008,param_2,iStack_3d0,&UNK_00cd9a03,0xc,auVar4._0_8_,
                          auVar4._8_8_);
  if (cVar1 != '\0') {
    return;
  }
  auVar4 = func_0x00b08d20(uStack_3e0);
  uStack_3e8 = auVar4._8_8_;
  uStack_3c0 = auVar4._0_8_;
  uStack_3a0 = func_0x0040ab00(uStack_3e0);
  puStack_3a8 = &UNK_00c42360;
  uStack_390 = func_0x0040ab80(uStack_3c0,uStack_3e8);
  puStack_398 = &UNK_00c42c20;
  auVar4 = func_0x004cc9c0(&UNK_00ce5a30,0x13,&puStack_3a8,2,2);
  func_0x00a75080(puStack0000000000000008,param_2,iStack_3d0,auVar4._0_8_,auVar4._8_8_);
  if ((((*(int *)(iStack_3d0 + 0x180) != 0) && (tx2_internal_config_SoulEnabled != '\0')) &&
      (_tx2_internal_config_SoulSkillValue != 0)) &&
     (cVar1 = func_0x00b1ca40(puStack0000000000000008,iStack_3d0,uStack_3e0), cVar1 == '\0')) {
    auVar4 = func_0x00b08d20(uStack_3e0);
    uStack_3d8 = auVar4._8_8_;
    uStack_3c0 = auVar4._0_8_;
    uStack_210 = func_0x0040ab80(*(undefined8 *)(iStack_3d0 + 0x50),
                                 *(undefined8 *)(iStack_3d0 + 0x58));
    puStack_218 = &UNK_00c42c20;
    uStack_200 = func_0x0040ab00(**(undefined8 **)(iStack_3d0 + 0x180));
    puStack_208 = &UNK_00c42360;
    uStack_1f0 = func_0x0040ab00(uStack_3e0);
    puStack_1f8 = &UNK_00c42360;
    uStack_1e0 = func_0x0040ab80(uStack_3c0,uStack_3d8);
    puStack_1e8 = &UNK_00c42c20;
    auVar4 = func_0x004cc9c0(&UNK_00d4f32f,0x8f,&puStack_218,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    func_0x00b08d20(uStack_3e0);
    uStack_3b0 = func_0x0040ab80();
    puStack_3b8 = &UNK_00c42c20;
    auVar4 = func_0x004cc9c0(&UNK_00d2be9b,0x52,&puStack_3b8,1,1);
    func_0x00ae7be0(puStack0000000000000008,param_2,iStack_3d0,auVar4._0_8_,auVar4._8_8_,
                    &UNK_00d0a56b,0x2c);
    return;
  }
  cStack_360 = func_0x00b05f80(puStack0000000000000008,iStack_3d0,uStack_3e0,uStack_3d8);
  uStack_388 = CONCAT71(uStack_35f,cStack_360);
  uStack_348._0_4_ = (undefined4)extraout_RDI;
  uStack_348._4_4_ = (undefined4)((uint)extraout_RDI >> 0x20);
  uStack_340._0_4_ = (undefined4)extraout_RSI;
  uStack_340._4_4_ = (undefined4)((uint)extraout_RSI >> 0x20);
  uStack_370 = (undefined4)uStack_348;
  uStack_36c = uStack_348._4_4_;
  uStack_368 = (undefined4)uStack_340;
  uStack_364 = uStack_340._4_4_;
  uStack_380 = extraout_RBX;
  uStack_378 = extraout_RCX;
  uStack_358 = extraout_RBX;
  uStack_350 = extraout_RCX;
  uStack_348 = extraout_RDI;
  uStack_340 = extraout_RSI;
  if (cStack_360 == '\0') {
    uStack_3c8 = *puStack0000000000000008;
    auVar4 = func_0x0044eaa0(0,extraout_RBX,extraout_RCX,&UNK_00d1f907,0x45);
    func_0x00530e00(uStack_3c8,auVar4._0_8_,auVar4._8_8_);
    func_0x00ae7be0(puStack0000000000000008,param_2,iStack_3d0,CONCAT44(uStack_36c,uStack_370),
                    CONCAT44(uStack_364,uStack_368),&UNK_00d0eb3c,0x30);
    return;
  }
  if (uStack_3e0 == 0xd3) {
    func_0x00b18380(puStack0000000000000008,iStack_3d0,uStack_3d8,uStack_3f4);
    uStack_290 = CONCAT44(extraout_XMM0_Db,extraout_XMM0_Da);
    uStack_220 = CONCAT31(uStack_220._1_3_,extraout_R9B);
    uStack_228._0_4_ = (undefined4)extraout_R8;
    uStack_228._4_4_ = (undefined4)((uint)extraout_R8 >> 0x20);
    uStack_268 = (undefined4)uStack_228;
    uStack_264 = uStack_228._4_4_;
    uStack_260 = uStack_220;
    uStack_25c = uStack_21c;
    uStack_298 = extraout_RAX;
    uStack_288 = extraout_RBX_00;
    uStack_280 = extraout_RCX_00;
    uStack_278 = extraout_RDI_00;
    uStack_270 = extraout_RSI_00;
    uStack_258 = extraout_RAX;
    uStack_250 = uStack_290;
    uStack_248 = extraout_RBX_00;
    uStack_240 = extraout_RCX_00;
    uStack_238 = extraout_RDI_00;
    uStack_230 = extraout_RSI_00;
    uStack_228 = extraout_R8;
    if (extraout_R9B == '\0') {
      uStack_3c8 = *puStack0000000000000008;
      auVar4 = func_0x0044eaa0(0,extraout_RCX_00,extraout_RDI_00,&UNK_00d2306d,0x49);
      func_0x00530e00(uStack_3c8,auVar4._0_8_,auVar4._8_8_);
      func_0x00ae7be0(puStack0000000000000008,param_2,iStack_3d0,uStack_270,
                      CONCAT44(uStack_264,uStack_268),&UNK_00d0eaac,0x30);
      return;
    }
  }
  cStack_2d0 = func_0x0094a520(puStack0000000000000008,param_2,iStack_3d0,uStack_3e0,uStack_3d8,
                               uStack_3f4);
  uStack_308 = CONCAT71(uStack_2cf,cStack_2d0);
  uStack_2a8._0_4_ = (undefined4)extraout_R8_00;
  uStack_2a8._4_4_ = (undefined4)((uint)extraout_R8_00 >> 0x20);
  uStack_2a0._0_4_ = (undefined4)extraout_R9;
  uStack_2a0._4_4_ = (undefined4)((uint)extraout_R9 >> 0x20);
  uStack_2e0 = (undefined4)uStack_2a8;
  uStack_2dc = uStack_2a8._4_4_;
  uStack_2d8 = (undefined4)uStack_2a0;
  uStack_2d4 = uStack_2a0._4_4_;
  psStack_300 = extraout_RBX_01;
  iStack_2f8 = extraout_RCX_01;
  uStack_2f0 = extraout_RDI_01;
  uStack_2e8 = extraout_RSI_01;
  psStack_2c8 = extraout_RBX_01;
  iStack_2c0 = extraout_RCX_01;
  uStack_2b8 = extraout_RDI_01;
  uStack_2b0 = extraout_RSI_01;
  uStack_2a8 = extraout_R8_00;
  uStack_2a0 = extraout_R9;
  if (cStack_2d0 == '\0') {
    uStack_3c8 = *puStack0000000000000008;
    auVar4 = func_0x0044eaa0(0,extraout_R8_00,extraout_R9,&UNK_00d2e7c8,0x55);
    func_0x00530e00(uStack_3c8,auVar4._0_8_,auVar4._8_8_);
    func_0x00ae7be0(puStack0000000000000008,param_2,iStack_3d0,uStack_2f0,uStack_2e8,&UNK_00d1534c,
                    0x37);
    if ((iStack_2f8 == 4) && (*psStack_300 == 0x65636166)) {
      func_0x009a4860(puStack0000000000000008,param_2,*(undefined8 *)(iStack_3d0 + 0x18),uStack_3f4)
      ;
    }
    return;
  }
  func_0x0046560f();
  func_0x0081dea0(uStack_3e0,uStack_3d8);
  uStack_c0 = uStack_4c0;
  func_0x00465946();
  uStack_178 = uStack_c0;
  cVar1 = func_0x00465946();
  if ((cVar1 != '\0') && (iStack_100 == 1)) {
    func_0x009a4860(puStack0000000000000008,param_2,*(undefined8 *)(iStack_3d0 + 0x18),uStack_3f4);
  }
  cVar1 = func_0x00b17dc0(puStack0000000000000008,param_2,iStack_3d0,uStack_3e0,uStack_3d8);
  if (cVar1 == '\0') {
    return;
  }
  func_0x00949e80(*(undefined8 *)(iStack_3d0 + 0x18),uStack_3e0);
  iStack_3f0 = *(int *)(iStack_3d0 + 0x2d0);
  iVar2 = func_0x009a2280(uStack_3f4);
  if ((iVar2 == 0) || (iVar3 = *(int *)(iVar2 + 0x18), *(int *)(iVar2 + 0x18) < 1)) {
    iVar3 = iStack_3f0;
  }
  iStack_3f0 = iVar3;
  uStack_3b0 = func_0x0040ab00(uStack_3e0);
  puStack_3b8 = &UNK_00c42360;
  auVar4 = func_0x004cc9c0(&UNK_00cd5f4e,9,&puStack_3b8,1,1);
  func_0x009e4b80(puStack0000000000000008,param_2,iStack_3d0,iStack_3f0,auVar4._0_8_,auVar4._8_8_);
  func_0x009e6440(puStack0000000000000008,param_2,iStack_3d0,uStack_3e0,uStack_3d8);
  func_0x0046598c();
  if (uStack_3e0 == 0xd3) {
    func_0x00b193e0(puStack0000000000000008,param_2,iStack_3d0,uStack_1d0,uStack_3f4);
  }
  else {
    func_0x00b07b40(puStack0000000000000008,param_2,iStack_3d0,uStack_3e0,uStack_1d0,uStack_3f4);
  }
  func_0x0046598c();
  func_0x009e6ea0(puStack0000000000000008,param_2,iStack_3d0,uStack_3e0,uStack_3d8);
  func_0x00b1cb80(puStack0000000000000008,param_2,iStack_3d0,uStack_3e0);
  return;
}

