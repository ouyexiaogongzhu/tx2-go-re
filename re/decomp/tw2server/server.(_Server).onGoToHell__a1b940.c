
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a1b940(undefined8 *param_1,int param_2,undefined8 param_3,int param_4)

{
  int iVar1;
  bool bVar2;
  char cVar3;
  int extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 uVar4;
  uint extraout_RCX;
  uint uVar5;
  undefined8 extraout_RCX_00;
  byte bVar6;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 extraout_RDI_01;
  undefined8 extraout_RDI_02;
  undefined8 extraout_RDI_03;
  undefined8 extraout_RDI_04;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  int iStack0000000000000020;
  undefined8 uStack_438;
  undefined4 uStack_430;
  undefined4 uStack_42c;
  undefined4 uStack_428;
  undefined4 uStack_424;
  undefined1 auStack_3b8 [55];
  byte bStack_381;
  undefined8 uStack_380;
  undefined8 uStack_378;
  undefined8 uStack_370;
  int iStack_368;
  undefined8 uStack_360;
  int iStack_358;
  undefined8 uStack_350;
  undefined8 uStack_348;
  undefined8 uStack_340;
  undefined8 uStack_338;
  undefined8 uStack_330;
  undefined8 uStack_328;
  undefined8 uStack_320;
  undefined8 uStack_318;
  undefined8 uStack_310;
  undefined8 uStack_308;
  undefined8 uStack_300;
  undefined4 uStack_2f8;
  undefined4 uStack_2f4;
  undefined4 uStack_2f0;
  undefined4 uStack_2ec;
  undefined8 uStack_2d0;
  undefined8 uStack_2c8;
  undefined8 uStack_2c0;
  undefined8 uStack_2b8;
  undefined8 uStack_2b0;
  undefined8 uStack_2a8;
  int iStack_2a0;
  undefined8 uStack_298;
  undefined *puStack_290;
  undefined8 uStack_288;
  undefined *puStack_280;
  undefined8 uStack_278;
  undefined *puStack_270;
  undefined8 uStack_268;
  undefined *puStack_260;
  undefined8 uStack_258;
  undefined *puStack_250;
  undefined8 uStack_248;
  undefined *puStack_240;
  undefined8 uStack_238;
  undefined *puStack_230;
  undefined8 uStack_228;
  undefined *puStack_220;
  undefined8 uStack_218;
  undefined *puStack_198;
  undefined8 uStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
  undefined *puStack_178;
  undefined8 uStack_170;
  undefined *puStack_168;
  undefined *puStack_160;
  undefined *puStack_158;
  undefined *puStack_150;
  undefined *puStack_148;
  undefined8 uStack_140;
  undefined *puStack_138;
  undefined8 uStack_130;
  undefined *puStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined8 uStack_110;
  undefined *puStack_108;
  undefined8 uStack_100;
  undefined *puStack_f8;
  undefined8 uStack_f0;
  undefined *puStack_e8;
  undefined *puStack_e0;
  undefined *puStack_d8;
  undefined8 uStack_d0;
  undefined *puStack_c8;
  undefined8 uStack_c0;
  undefined *puStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (auStack_3b8 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                  *(undefined8 *)(iStack0000000000000010 + 200));
  uStack_2a8 = *(undefined8 *)(iStack0000000000000010 + 0xc0);
  uStack_350 = *(undefined8 *)(iStack0000000000000010 + 200);
  bVar6 = (byte)extraout_RBX;
  if ((bVar6 != 0) && (extraout_RAX != 0)) {
    uStack_2a8 = *(undefined8 *)(extraout_RAX + 0x50);
    uStack_350 = *(undefined8 *)(extraout_RAX + 0x58);
  }
  uVar5 = extraout_RCX;
  uVar4 = extraout_RBX;
  iStack_2a0 = extraout_RAX;
  if (iStack0000000000000020 != 0) {
    bStack_381 = bVar6;
    uStack_288 = func_0x0040ab00(iStack0000000000000020);
    puStack_290 = &UNK_00c42360;
    auVar7 = func_0x004cc9c0(&UNK_00d22c35,0x48,&puStack_290,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    uVar5 = (uint)bStack_381;
    uVar4 = extraout_RBX_00;
    bVar6 = bStack_381;
  }
  if ((bVar6 == 0) || (iStack_2a0 == 0)) {
    uStack_288 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200),uVar5,uStack_350,
                                 uStack_2a8);
    puStack_290 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d4ab57,0x81,&puStack_290,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  if (tx2_internal_config_HellEnabled == '\0') {
    cVar3 = func_0x009532c0(puStack0000000000000008,&UNK_00cd4a76,8,&UNK_00cd1dce,5);
    if (cVar3 != '\0') {
      uStack_288 = func_0x0040ab80(uStack_2a8,uStack_350);
      puStack_290 = &UNK_00c42c20;
      auVar7 = func_0x004cc9c0(&UNK_00d4f182,0x8f,&puStack_290,1,1);
      func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    }
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_2a0,&UNK_00d1f8c3,0x44,
                    &UNK_00cfd2d7,0x21);
    return;
  }
  if (*(char *)(iStack_2a0 + 0x1d8) == '\0') {
    cVar3 = func_0x009532c0(puStack0000000000000008,&UNK_00cda68a,0xd,&UNK_00cd1dce,5);
    if (cVar3 != '\0') {
      uStack_278 = func_0x0040ab80(uStack_2a8,uStack_350);
      puStack_280 = &UNK_00c42c20;
      uStack_268 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0x158));
      puStack_270 = &UNK_00c42360;
      auVar7 = func_0x004cc9c0(&UNK_00d46e3d,0x78,&puStack_280,2,2);
      func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    }
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_2a0,&UNK_00d11991,0x33,
                    &UNK_00cf8c35,0x1e);
    return;
  }
  if (*(sdword *)(iStack_2a0 + 0x94) == 0xe) {
    uVar4 = func_0x00465630(uStack_350,uVar4,uVar5,&puStack_290);
    uStack_258 = func_0x0040ab80(extraout_RSI,uVar4);
    puStack_260 = &UNK_00c42c20;
    uStack_248 = func_0x0040aa80(*(undefined4 *)(iStack_2a0 + 0x94));
    puStack_250 = &UNK_00c42e20;
    uStack_238 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0x98));
    puStack_240 = &UNK_00c415a0;
    uStack_228 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0xa0));
    puStack_230 = &UNK_00c415a0;
    uStack_218 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0xa8));
    puStack_220 = &UNK_00c415a0;
    auVar7 = func_0x004cc9c0(&UNK_00d2f268,0x55,&puStack_260,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_2a0,&UNK_00d012a7,0x24,
                    &UNK_00cf8c17,0x1e);
    return;
  }
  iStack_358 = func_0x00a1ad00(*(undefined8 *)(iStack_2a0 + 0x18));
  func_0x00a1af40(*(undefined8 *)(iStack_2a0 + 0x18));
  uStack_300 = uStack_438;
  uStack_2f8 = uStack_430;
  uStack_2f4 = uStack_42c;
  uStack_2f0 = uStack_428;
  uStack_2ec = uStack_424;
  uStack_360 = extraout_RCX_00;
  uStack_348 = extraout_RAX_00;
  uStack_2b0 = extraout_RBX_01;
  func_0x00a1ae80(*(undefined8 *)(iStack_2a0 + 0x18),extraout_RAX_00);
  *(undefined8 *)(iStack_2a0 + 0x248) = uStack_348;
  func_0x00a1a140(puStack0000000000000008,iStack0000000000000010,iStack_2a0);
  uStack_330 = in_XMM15_Qa;
  uStack_328 = in_XMM15_Qa;
  uStack_320 = in_XMM15_Qb;
  if (_DAT_019664d8 == 0) {
    bVar2 = false;
    uVar4 = extraout_RDI;
  }
  else {
    iVar1 = *(int *)(iStack_2a0 + 0x248);
    if ((iVar1 < 0) || (_DAT_019664d8 <= iVar1)) {
      func_0x00465cc0(&uStack_330,_tx2_internal_config_HellStonePoints,0x18);
      bVar2 = false;
      uVar4 = extraout_RDI_00;
    }
    else {
      func_0x00465cc0(&uStack_330,_tx2_internal_config_HellStonePoints + iVar1 * 0x18,0x18);
      bVar2 = true;
      uVar4 = extraout_RDI_01;
    }
  }
  uStack_318 = uStack_330;
  uStack_310 = uStack_328;
  uStack_308 = uStack_320;
  if (!bVar2) {
    uStack_318 = in_XMM15_Qa;
    uStack_310 = in_XMM15_Qa;
    uStack_308 = in_XMM15_Qb;
  }
  *(undefined8 *)(iStack_2a0 + 0x228) = *(undefined8 *)(iStack_2a0 + 0x98);
  *(undefined4 *)(iStack_2a0 + 0x230) = *(undefined4 *)(iStack_2a0 + 0xa0);
  *(undefined4 *)(iStack_2a0 + 0x234) = *(undefined4 *)(iStack_2a0 + 0xa4);
  *(undefined4 *)(iStack_2a0 + 0x238) = *(undefined4 *)(iStack_2a0 + 0xa8);
  *(undefined4 *)(iStack_2a0 + 0x23c) = *(undefined4 *)(iStack_2a0 + 0xac);
  *(undefined1 *)(iStack_2a0 + 0x240) = *(undefined1 *)(iStack_2a0 + 0x5a9);
  *(undefined4 *)(iStack_2a0 + 0x244) = *(undefined4 *)(iStack_2a0 + 0x94);
  *(undefined1 *)(iStack_2a0 + 0x220) = 1;
  if ((0 < *(int *)(iStack0000000000000010 + 0xd0)) && (puStack0000000000000008[1] != 0)) {
    auVar7 = func_0x00778320((sdword)*(undefined8 *)(iStack_2a0 + 0x98),
                             *(undefined8 *)(iStack_2a0 + 0xa0),*(undefined8 *)(iStack_2a0 + 0xa8),
                             *(undefined8 *)(puStack0000000000000008[1] + 0x10),
                             *(int *)(iStack0000000000000010 + 0xd0),
                             *(undefined1 *)(iStack_2a0 + 0x5a9),*(undefined4 *)(iStack_2a0 + 0x94))
    ;
    uVar4 = extraout_RDI_02;
    if (auVar7._0_8_ != 0) {
      iStack_368 = auVar7._0_8_;
      uStack_2b8 = auVar7._8_8_;
      uStack_288 = func_0x0040ab80(uStack_2a8,uStack_350);
      puStack_290 = &UNK_00c42c20;
      auVar7 = func_0x004cc9c0(&UNK_00d1e095,0x42,&puStack_290,1,1);
      func_0x00530f60(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_,iStack_368,uStack_2b8);
      uVar4 = extraout_RDI_03;
    }
  }
  uStack_338 = _DAT_019664b8;
  if (_tx2_internal_config_HellArrivalKnob < 0) {
    auVar7._8_8_ = 0x23;
    auVar7._0_8_ = &UNK_00d0037a;
  }
  else {
    uStack_288 = func_0x0040ab00(_tx2_internal_config_HellArrivalKnob);
    puStack_290 = &UNK_00c42360;
    auVar7 = func_0x004cc9c0(&UNK_00cf7a7c,0x1d,&puStack_290,1,1);
    uVar4 = extraout_RDI_04;
  }
  uStack_370 = auVar7._8_8_;
  uStack_2c0 = auVar7._0_8_;
  if (tx2_internal_config_HellReturnEnabled == '\0') {
    auVar8._8_8_ = 0x1a;
    auVar8._0_8_ = &UNK_00cf2e8a;
  }
  else {
    uStack_288 = func_0x0040ab00(_tx2_internal_config_HellReturnR,uStack_370,uStack_338,uVar4,
                                 puStack0000000000000008);
    puStack_290 = &UNK_00c415a0;
    auVar8 = func_0x004cc9c0(&UNK_00d097eb,0x2b,&puStack_290,1,1);
    auVar7._8_8_ = uStack_370;
    auVar7._0_8_ = uStack_2c0;
  }
  uStack_378 = auVar8._8_8_;
  uStack_2c8 = auVar8._0_8_;
  uStack_370 = auVar7._8_8_;
  uStack_2c0 = auVar7._0_8_;
  auVar9 = func_0x00a1b500();
  uStack_340 = auVar9._8_8_;
  uStack_298 = auVar9._0_8_;
  if (iStack_358 < 0) {
    auVar10._8_8_ = 6;
    auVar10._0_8_ = &UNK_00cd3617;
  }
  else {
    uStack_288 = func_0x0040ab00(iStack_358);
    puStack_290 = &UNK_00c42360;
    auVar10 = func_0x004cc9c0(&UNK_00cd0a6f,3,&puStack_290,1,1);
    auVar9._8_8_ = uStack_340;
    auVar9._0_8_ = uStack_298;
  }
  uStack_380 = auVar10._8_8_;
  uStack_2d0 = auVar10._0_8_;
  uStack_340 = auVar9._8_8_;
  uStack_298 = auVar9._0_8_;
  func_0x004655bd();
  uStack_190 = func_0x0040ab80(uStack_2a8,uStack_350);
  puStack_198 = &UNK_00c42c20;
  uStack_180 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0x18));
  puStack_188 = &UNK_00c42360;
  uStack_170 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0x2d0));
  puStack_178 = &UNK_00c42360;
  puStack_168 = &UNK_00c42360;
  puStack_160 = &UNK_0100ff58;
  puStack_158 = &UNK_00c42c20;
  puStack_150 = &UNK_010111b0;
  uStack_140 = func_0x0040ab00(uStack_348);
  puStack_148 = &UNK_00c42360;
  uStack_130 = func_0x0040ab00(uStack_300);
  puStack_138 = &UNK_00c415a0;
  uStack_120 = func_0x0040ab00(CONCAT44(uStack_2f4,uStack_2f8));
  puStack_128 = &UNK_00c415a0;
  uStack_110 = func_0x0040ab00(CONCAT44(uStack_2ec,uStack_2f0));
  puStack_118 = &UNK_00c415a0;
  uStack_100 = func_0x0040ab00(uStack_338);
  puStack_108 = &UNK_00c42360;
  uStack_f0 = func_0x0040ab80(uStack_2c0,uStack_370);
  puStack_f8 = &UNK_00c42c20;
  puStack_e8 = &UNK_00c42360;
  puStack_e0 = &UNK_0100fbe0;
  uStack_d0 = func_0x0040aa80(*(undefined4 *)(iStack_2a0 + 0x244));
  puStack_d8 = &UNK_00c42e20;
  uStack_c0 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0x228));
  puStack_c8 = &UNK_00c415a0;
  uStack_b0 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0x230));
  puStack_b8 = &UNK_00c415a0;
  uStack_a0 = func_0x0040ab00(*(undefined8 *)(iStack_2a0 + 0x238));
  puStack_a8 = &UNK_00c415a0;
  uStack_90 = func_0x0040ab80(uStack_2c8,uStack_378);
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040ab00(uStack_348);
  puStack_88 = &UNK_00c42360;
  uStack_70 = func_0x0040ab00(uStack_318);
  puStack_78 = &UNK_00c415a0;
  uStack_60 = func_0x0040ab00(uStack_310);
  puStack_68 = &UNK_00c415a0;
  uStack_50 = func_0x0040ab00(uStack_308);
  puStack_58 = &UNK_00c415a0;
  uStack_40 = func_0x0040ab00(_tx2_internal_config_HellReturnR);
  puStack_48 = &UNK_00c415a0;
  uStack_30 = func_0x0040ab80(uStack_2b0,uStack_360);
  puStack_38 = &UNK_00c42c20;
  uStack_20 = func_0x0040ab80(uStack_298,uStack_340);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab80(uStack_2d0,uStack_380);
  puStack_18 = &UNK_00c42c20;
  auVar7 = func_0x004cc9c0(&UNK_00d69526,0x229,&puStack_198,0x19,0x19);
  func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
  func_0x00a1b7a0(uStack_348,*(undefined4 *)(iStack_2a0 + 0x94),&UNK_00cea10f,0x15);
  func_0x0046597e();
  uStack_288 = func_0x0040ab00(uStack_348);
  puStack_290 = &UNK_00c42360;
  func_0x004cc9c0(&UNK_00d065ec,0x28,&puStack_290,1,1);
  auVar7 = func_0x0046597e();
  cVar3 = func_0x00a662e0(puStack0000000000000008,iStack_2a0,auVar7._0_8_,auVar7._8_8_);
  if (cVar3 != '\0') {
    return;
  }
  if (tx2_internal_config_HellReturnEnabled != '\0') {
    func_0x00a1aa40(puStack0000000000000008,iStack_2a0);
  }
  return;
}

