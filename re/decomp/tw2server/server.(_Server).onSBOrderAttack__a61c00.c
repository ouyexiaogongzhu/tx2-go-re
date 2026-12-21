
void func_a61c00(undefined8 *param_1,int param_2,sdword *param_3,int param_4)

{
  sdword sVar1;
  char cVar2;
  undefined8 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined8 extraout_RCX;
  char extraout_BL;
  undefined8 uVar6;
  undefined8 extraout_RBX;
  int unaff_R14;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  sdword *psStack0000000000000018;
  int iStack0000000000000020;
  int iStack_1a0;
  undefined *puStack_198;
  undefined *puStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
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
  undefined *puStack_100;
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
  psStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (&iStack_1a0 <= *(int **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  puStack_198 = &UNK_00c42360;
  puStack_190 = &UNK_0100ffe8;
  auVar7 = func_0x004cc9c0(&UNK_00cff916,0x23,&puStack_198,1);
  uVar6 = auVar7._8_8_;
  uVar3 = auVar7._0_8_;
  if (iStack0000000000000010 == 0) {
    return;
  }
  if (iStack0000000000000020 < 4) {
    uStack_130 = func_0x0040ab80();
    puStack_138 = &UNK_00c42c20;
    uStack_120 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_128 = &UNK_00c42c20;
    uStack_110 = func_0x0040ab00(iStack0000000000000020);
    puStack_118 = &UNK_00c42360;
    puStack_108 = &UNK_00c42360;
    puStack_100 = &UNK_0100fc38;
    auVar7 = func_0x004cc9c0(&UNK_00d253e7,0x4b,&puStack_138,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  sVar1 = *psStack0000000000000018;
  iStack_1a0 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_1a0 == 0)) {
    uStack_180 = func_0x0040ab80(uVar3,uVar6);
    puStack_188 = &UNK_00c42c20;
    uStack_170 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_178 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d15239,0x37,&puStack_188,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  puVar4 = (undefined4 *)func_0x00a5ef20(puStack0000000000000008,iStack0000000000000010);
  if (puVar4 == (undefined4 *)0x0) {
    uStack_160 = func_0x0040ab80(uVar3,uVar6);
    puStack_168 = &UNK_00c42c20;
    uStack_150 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_158 = &UNK_00c42c20;
    uStack_140 = func_0x0040aa80(sVar1);
    puStack_148 = &UNK_00c423e0;
    auVar7 = func_0x004cc9c0(&UNK_00d2c5a7,0x52,&puStack_168,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_1a0,&UNK_00cf1a20,0x1a,
                    &UNK_00cebdfe,0x16);
    return;
  }
  if (sVar1 == 0) {
    uStack_180 = func_0x0040ab80(uVar3,uVar6);
    puStack_188 = &UNK_00c42c20;
    uStack_170 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_178 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d27232,0x4d,&puStack_188,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  puVar5 = (undefined4 *)func_0x00a62840(puStack0000000000000008);
  if (puVar5 == (undefined4 *)0x0) {
    uStack_160 = func_0x0040ab80(uVar3,uVar6);
    puStack_168 = &UNK_00c42c20;
    uStack_150 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_158 = &UNK_00c42c20;
    uStack_140 = func_0x0040aa80(sVar1);
    puStack_148 = &UNK_00c423e0;
    auVar7 = func_0x004cc9c0(&UNK_00d43e8c,0x73,&puStack_168,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_1a0,&UNK_00cff335,0x23,
                    &UNK_00cebdfe,0x16);
    return;
  }
  if ((*(char *)(puVar5 + 0x29) != '\0') || (puVar5[0x16] == 0)) {
    uStack_130 = func_0x0040ab80(uVar3,uVar6);
    puStack_138 = &UNK_00c42c20;
    uStack_120 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_128 = &UNK_00c42c20;
    uStack_110 = func_0x0040aa80(*puVar5);
    puStack_118 = &UNK_00c423e0;
    puStack_100 = (undefined *)
                  func_0x0040ab80(*(undefined8 *)(puVar5 + 2),*(undefined8 *)(puVar5 + 4));
    puStack_108 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d16c7b,0x39,&puStack_138,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  cVar2 = func_0x00a759a0(iStack0000000000000010,puVar5);
  if (cVar2 == '\0') {
    func_0x00465630();
    uStack_f0 = func_0x0040ab80(*(undefined8 *)(iStack_1a0 + 0x50),
                                *(undefined8 *)(iStack_1a0 + 0x58));
    puStack_f8 = &UNK_00c42c20;
    uStack_e0 = func_0x0040aa80(*puVar5);
    puStack_e8 = &UNK_00c423e0;
    uStack_d0 = func_0x0040ab80(*(undefined8 *)(puVar5 + 2),*(undefined8 *)(puVar5 + 4));
    puStack_d8 = &UNK_00c42c20;
    uStack_c0 = func_0x0040ab80(extraout_RBX,extraout_RCX);
    puStack_c8 = &UNK_00c42c20;
    uStack_b0 = func_0x0040ab80(*(undefined8 *)(puVar5 + 0x24),*(undefined8 *)(puVar5 + 0x26));
    puStack_b8 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d2c5f9,0x52,&puStack_f8,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_1a0,&UNK_00d01dc3,0x24,
                    &UNK_00cebdfe,0x16);
    return;
  }
  func_0x00a60f20(puVar4,*puVar5);
  func_0x00a629c0(puStack0000000000000008,puVar4,*puVar5);
  auVar7 = *(undefined1 (*) [16])(puVar4 + 0x2a);
  if (*(int *)(puVar4 + 0x2c) == 0) {
    auVar7 = func_0x00b08d20(*(undefined8 *)(puVar4 + 6));
  }
  func_0x00465614();
  uStack_a0 = func_0x0040ab80(uVar3,uVar6);
  puStack_a8 = &UNK_00c42c20;
  uStack_90 = func_0x0040ab80(*(undefined8 *)(iStack_1a0 + 0x50),*(undefined8 *)(iStack_1a0 + 0x58))
  ;
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040ab80(auVar7._0_8_,auVar7._8_8_);
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040aa80(*puVar4);
  puStack_78 = &UNK_00c423e0;
  uStack_60 = func_0x0040ab80(*(undefined8 *)(puVar5 + 2),*(undefined8 *)(puVar5 + 4));
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040aa80(*puVar5);
  puStack_58 = &UNK_00c423e0;
  uStack_40 = func_0x0040ab00(*(undefined8 *)(puVar5 + 6));
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040ab00(*(undefined8 *)(puVar4 + 0xc));
  puStack_38 = &UNK_00c415a0;
  uStack_20 = func_0x0040ab00(*(undefined8 *)(puVar4 + 0xe));
  puStack_28 = &UNK_00c415a0;
  uStack_10 = func_0x0040ab00(*(undefined8 *)(puVar4 + 0x10));
  puStack_18 = &UNK_00c415a0;
  auVar8 = func_0x004cc9c0(&UNK_00d44875,0x74,&puStack_a8,10,10);
  func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
  uStack_180 = func_0x0040ab80(auVar7._0_8_,auVar7._8_8_);
  puStack_188 = &UNK_00c42c20;
  uStack_170 = func_0x0040ab80(*(undefined8 *)(puVar5 + 2),*(undefined8 *)(puVar5 + 4));
  puStack_178 = &UNK_00c42c20;
  auVar7 = func_0x004cc9c0(&UNK_00cedf8c,0x18,&puStack_188,2,2);
  func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_1a0,auVar7._0_8_,
                  auVar7._8_8_,&UNK_00cebdfe,0x16);
  return;
}

