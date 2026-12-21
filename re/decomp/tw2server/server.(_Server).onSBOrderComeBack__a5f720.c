
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a5f720(undefined8 *param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined8 uVar3;
  double dVar4;
  undefined8 uVar5;
  int iVar6;
  int extraout_RAX;
  uint uVar7;
  int iVar8;
  uint extraout_RCX;
  int iVar9;
  char extraout_BL;
  undefined8 uVar10;
  int iVar11;
  int extraout_RBX;
  uint uVar12;
  uint uVar13;
  int unaff_R14;
  undefined1 auVar14 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  int iStack0000000000000020;
  undefined4 uStack_148;
  undefined4 uStack_144;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined4 *puStack_128;
  int iStack_120;
  undefined *puStack_118;
  undefined *puStack_110;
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
  iStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (&uStack_148 <= *(undefined4 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  puStack_118 = &UNK_00c42360;
  puStack_110 = &UNK_0100fe90;
  auVar14 = func_0x004cc9c0(&UNK_00d0245b,0x25,&puStack_118,1);
  uVar10 = auVar14._8_8_;
  uStack_130 = auVar14._0_8_;
  if (iStack0000000000000010 == 0) {
    return;
  }
  iStack_120 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_120 == 0)) {
    uStack_100 = func_0x0040ab80(uStack_130,uVar10);
    puStack_108 = &UNK_00c42c20;
    uStack_f0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_f8 = &UNK_00c42c20;
    auVar14 = func_0x004cc9c0(&UNK_00d117f9,0x33,&puStack_108,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar14._0_8_,auVar14._8_8_);
    return;
  }
  if (iStack0000000000000020 != 0) {
    uVar7 = iStack0000000000000020 << 1;
    iVar6 = func_0x0044af40(&UNK_00c42ea0,0);
    iVar8 = iStack0000000000000020;
    iVar9 = iStack0000000000000018;
    uVar12 = 0;
    for (iVar11 = 0; iVar11 < iVar8; iVar11 = iVar11 + 1) {
      uVar13 = uVar12 + 2;
      uVar1 = (&UNK_00cde343)[*(byte *)(iVar11 + iVar9) >> 4];
      uVar2 = (&UNK_00cde343)[*(byte *)(iVar11 + iVar9) & 0xf];
      if (uVar7 < uVar13) {
        func_0x0044b020(&UNK_00c42ea0,iVar6,uVar12,uVar7,uVar13);
        uVar13 = extraout_RBX + 2;
        iVar6 = extraout_RAX;
        iVar8 = iStack0000000000000020;
        iVar9 = iStack0000000000000018;
        uVar7 = extraout_RCX;
      }
      *(undefined1 *)(iVar6 + uVar12) = uVar1;
      *(undefined1 *)(iVar6 + 1 + uVar12) = uVar2;
      uVar12 = uVar13;
    }
    auVar14 = func_0x0044ee40(0,iVar6,uVar12);
    uStack_138 = auVar14._0_8_;
    uStack_e0 = func_0x0040ab80(uStack_130,uVar10);
    puStack_e8 = &UNK_00c42c20;
    uStack_d0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_d8 = &UNK_00c42c20;
    uStack_c0 = func_0x0040ab00(iStack0000000000000020);
    puStack_c8 = &UNK_00c42360;
    uStack_b0 = func_0x0040ab80(uStack_138,auVar14._8_8_);
    puStack_b8 = &UNK_00c42c20;
    auVar14 = func_0x004cc9c0(&UNK_00d24683,0x4a,&puStack_e8,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar14._0_8_,auVar14._8_8_);
  }
  puStack_128 = (undefined4 *)func_0x00a5ef20(puStack0000000000000008,iStack0000000000000010);
  if (puStack_128 == (undefined4 *)0x0) {
    uStack_100 = func_0x0040ab80(uStack_130,uVar10);
    puStack_108 = &UNK_00c42c20;
    uStack_f0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_f8 = &UNK_00c42c20;
    auVar14 = func_0x004cc9c0(&UNK_00d24639,0x4a,&puStack_108,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar14._0_8_,auVar14._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_120,&UNK_00cf1a20,0x1a,
                    &UNK_00cedbda,0x17);
    return;
  }
  uVar3 = *(undefined8 *)(puStack_128 + 0xc);
  uVar5 = *(undefined8 *)(puStack_128 + 0xe);
  uStack_148 = puStack_128[0x10];
  uStack_144 = puStack_128[0x11];
  func_0x00a60f20(puStack_128,0);
  dVar4 = _tx2_internal_config_PetFollowM * 0.5;
  *(double *)(puStack_128 + 0xc) = *(double *)(iStack_120 + 0x98) + dVar4;
  *(undefined8 *)(puStack_128 + 0xe) = *(undefined8 *)(iStack_120 + 0xa0);
  *(double *)(puStack_128 + 0x10) = *(double *)(iStack_120 + 0xa8) + dVar4;
  *(undefined8 *)(puStack_128 + 0x12) = *(undefined8 *)(iStack_120 + 0x598);
  func_0x00a5ffe0(puStack0000000000000008,puStack_128,&UNK_00cedbda,0x17);
  auVar14 = *(undefined1 (*) [16])(puStack_128 + 0x2a);
  if (*(int *)(puStack_128 + 0x2c) == 0) {
    auVar14 = func_0x00b08d20(*(undefined8 *)(puStack_128 + 6));
  }
  uStack_140 = auVar14._0_8_;
  func_0x00465614();
  uStack_a0 = func_0x0040ab80(uStack_130,uVar10);
  puStack_a8 = &UNK_00c42c20;
  uStack_90 = func_0x0040ab80(*(undefined8 *)(iStack_120 + 0x50),*(undefined8 *)(iStack_120 + 0x58))
  ;
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040ab80(uStack_140,auVar14._8_8_);
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040aa80(*puStack_128);
  puStack_78 = &UNK_00c423e0;
  uStack_60 = func_0x0040ab00(uVar3);
  puStack_68 = &UNK_00c415a0;
  uStack_50 = func_0x0040ab00(uVar5);
  puStack_58 = &UNK_00c415a0;
  uStack_40 = func_0x0040ab00(CONCAT44(uStack_144,uStack_148));
  puStack_48 = &UNK_00c415a0;
  uStack_30 = func_0x0040ab00(*(undefined8 *)(puStack_128 + 0xc));
  puStack_38 = &UNK_00c415a0;
  uStack_20 = func_0x0040ab00(*(undefined8 *)(puStack_128 + 0xe));
  puStack_28 = &UNK_00c415a0;
  uStack_10 = func_0x0040ab00(*(undefined8 *)(puStack_128 + 0x10));
  puStack_18 = &UNK_00c415a0;
  auVar14 = func_0x004cc9c0(&UNK_00d48cc9,0x7c,&puStack_a8,10,10);
  func_0x00530e00(*puStack0000000000000008,auVar14._0_8_,auVar14._8_8_);
  auVar14 = *(undefined1 (*) [16])(puStack_128 + 0x2a);
  if (*(int *)(puStack_128 + 0x2c) == 0) {
    auVar14 = func_0x00b08d20(*(undefined8 *)(puStack_128 + 6));
  }
  puStack_110 = (undefined *)func_0x0040ab80(auVar14._0_8_,auVar14._8_8_);
  puStack_118 = &UNK_00c42c20;
  auVar14 = func_0x004cc9c0(&UNK_00cf5206,0x1c,&puStack_118,1,1);
  func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_120,auVar14._0_8_,
                  auVar14._8_8_,&UNK_00cedbda,0x17);
  return;
}

