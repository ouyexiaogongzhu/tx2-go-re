
void func_94ebe0(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  char cVar1;
  int iVar2;
  undefined8 extraout_RAX;
  undefined8 uVar3;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  int iVar4;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  char extraout_DIL;
  int unaff_R14;
  undefined1 auVar5 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  int iStack_338;
  undefined8 uStack_330;
  undefined8 uStack_328;
  int iStack_320;
  undefined8 uStack_318;
  undefined8 uStack_310;
  int aiStack_308 [12];
  undefined1 auStack_2a8 [48];
  undefined1 auStack_278 [48];
  undefined1 auStack_248 [48];
  undefined1 auStack_218 [96];
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  int iStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  int iStack_180;
  undefined *puStack_178;
  undefined8 uStack_170;
  undefined *puStack_168;
  undefined8 uStack_160;
  undefined *puStack_158;
  undefined8 uStack_150;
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
  undefined8 uStack_e0;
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
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&iStack_338 <= *(int **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if ((iStack0000000000000010 == 0) || (*(int *)(iStack0000000000000010 + 0x28) == 0)) {
    return;
  }
  iStack_1a8 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_1a8 == 0)) {
    uStack_170 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_178 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d17b4e,0x3a,&puStack_178,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  cVar1 = func_0x0094e100(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028);
  uStack_1b0 = extraout_RBX;
  if (cVar1 == '\0') {
    uStack_160 = func_0x0040ab80(*(undefined8 *)(iStack_1a8 + 0x50),
                                 *(undefined8 *)(iStack_1a8 + 0x58));
    puStack_168 = &UNK_00c42c20;
    uStack_150 = func_0x0040ab80(uStack_1b0,extraout_RCX);
    puStack_158 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d16218,0x38,&puStack_168,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  iVar2 = 0;
  for (iVar4 = 0; iVar4 < 6; iVar4 = iVar4 + 1) {
    iVar2 = iVar2 + aiStack_308[iVar4];
  }
  if (iVar2 == 0) {
    uStack_160 = func_0x0040ab80(*(undefined8 *)(iStack_1a8 + 0x50),
                                 *(undefined8 *)(iStack_1a8 + 0x58));
    puStack_168 = &UNK_00c42c20;
    uStack_150 = func_0x0040ab80(uStack_1b0,extraout_RCX);
    puStack_158 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d117c6,0x33,&puStack_168,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  iStack_338 = *(int *)(iStack_1a8 + 0x2d0);
  iStack_180 = iStack_1a8 + 600;
  func_0x00465cc0(auStack_218,iStack_180,0x30);
  auVar5 = func_0x0051ef00();
  uStack_328 = auVar5._8_8_;
  uStack_1a0 = auVar5._0_8_;
  if (iStack_338 < 1) {
    iStack_338 = 1;
  }
  iVar4 = *(int *)(iStack_1a8 + 0x2d0);
  iVar2 = *(int *)(iStack_1a8 + 0x288);
  if (iVar4 < 0x33) {
    iVar4 = 0;
  }
  else if (iVar4 < 0x3d) {
    iVar4 = iVar4 * 0xe + -700;
  }
  else if (iVar4 < 0x51) {
    iVar4 = iVar4 * 0xf + -0x2f8;
  }
  else {
    iVar4 = 0x1b8;
  }
  func_0x0094e4c0(iStack_1a8);
  iVar4 = iVar4 - iVar2;
  if (iVar4 < 0) {
    iVar4 = 0;
  }
  uStack_1b8 = extraout_RBX_00;
  if (extraout_DIL == '\0') {
    auVar5 = func_0x0051ef00();
    uStack_310 = auVar5._8_8_;
    uStack_188 = auVar5._0_8_;
    func_0x00465630();
    uStack_100 = func_0x0040ab80(*(undefined8 *)(iStack_1a8 + 0x50),
                                 *(undefined8 *)(iStack_1a8 + 0x58));
    puStack_108 = &UNK_00c42c20;
    uStack_f0 = func_0x0040ab80(uStack_1b8,extraout_RCX_00);
    puStack_f8 = &UNK_00c42c20;
    uStack_e0 = func_0x0040ab80(uStack_188,uStack_310);
    puStack_e8 = &UNK_00c42c20;
    uStack_d0 = func_0x0040ab00(iVar4);
    puStack_d8 = &UNK_00c42360;
    uStack_c0 = func_0x0040ab80(uStack_1b0,extraout_RCX);
    puStack_c8 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d2378e,0x49,&puStack_108,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    func_0x0094f820(puStack0000000000000008,iStack0000000000000010,iStack_1a8,&UNK_00cfbe75,0x20);
    return;
  }
  uStack_330 = extraout_RAX;
  uVar3 = func_0x00a659a0(*(undefined8 *)(iStack_1a8 + 0x80),*(undefined8 *)(iStack_1a8 + 0x88));
  auVar5 = func_0x0051ef00();
  uStack_310 = auVar5._8_8_;
  uStack_188 = auVar5._0_8_;
  func_0x00465cc0(auStack_248,iStack_180,0x30);
  auVar5 = func_0x0051ef00();
  uStack_318 = auVar5._8_8_;
  uStack_190 = auVar5._0_8_;
  func_0x0046560f();
  uStack_b0 = func_0x0040ab80(*(undefined8 *)(iStack_1a8 + 0x50),*(undefined8 *)(iStack_1a8 + 0x58))
  ;
  puStack_b8 = &UNK_00c42c20;
  uStack_a0 = func_0x0040ab80(uStack_188,uStack_310);
  puStack_a8 = &UNK_00c42c20;
  uStack_90 = func_0x0040ab00(uStack_330);
  puStack_98 = &UNK_00c42360;
  uStack_80 = func_0x0040ab00(iVar4);
  puStack_88 = &UNK_00c42360;
  uStack_70 = func_0x0040ab00(*(undefined8 *)(iStack_1a8 + 0x250));
  puStack_78 = &UNK_00c42360;
  uStack_60 = func_0x0040ab80(uStack_1a0,uStack_328);
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040ab80(uStack_190,uStack_318);
  puStack_58 = &UNK_00c42c20;
  uStack_40 = func_0x0040ab80(uStack_1b8,extraout_RCX_00);
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab00(iStack_338);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(uVar3);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab80(uStack_1b0,extraout_RCX);
  puStack_18 = &UNK_00c42c20;
  auVar5 = func_0x004cc9c0(&UNK_00d497fe,0x7e,&puStack_b8,0xb,0xb);
  func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
  func_0x009dcee0(puStack0000000000000008,iStack0000000000000010,iStack_1a8,&UNK_00ce77c9,0x14,0);
  iStack_320 = *(int *)(iStack0000000000000010 + 0xd0);
  if (0 < iStack_320) {
    uStack_198 = puStack0000000000000008[1];
    func_0x00465cc0(auStack_278,iStack_180,0x30);
    auVar5 = func_0x00787ce0(uStack_198,iStack_320,*(undefined8 *)(iStack_1a8 + 0x288),
                             *(undefined8 *)(iStack_1a8 + 0x250));
    if (auVar5._0_8_ == 0) {
      func_0x00465cc0(auStack_2a8,iStack_180,0x30);
      auVar5 = func_0x00787da0();
      uStack_310 = auVar5._8_8_;
      uStack_188 = auVar5._0_8_;
      uStack_140 = func_0x0040ab80(*(undefined8 *)(iStack_1a8 + 0x50),
                                   *(undefined8 *)(iStack_1a8 + 0x58));
      puStack_148 = &UNK_00c42c20;
      uStack_130 = func_0x0040ab80(uStack_188,uStack_310);
      puStack_138 = &UNK_00c42c20;
      uStack_120 = func_0x0040ab00(*(undefined8 *)(iStack_1a8 + 0x288));
      puStack_128 = &UNK_00c42360;
      uStack_110 = func_0x0040ab00(*(undefined8 *)(iStack_1a8 + 0x250));
      puStack_118 = &UNK_00c42360;
      auVar5 = func_0x004cc9c0(&UNK_00d1e011,0x42,&puStack_148,4,4);
      func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    }
    else {
      func_0x00530f60(*puStack0000000000000008,&UNK_00cef57c,0x18,auVar5._0_8_,auVar5._8_8_);
    }
  }
  return;
}

