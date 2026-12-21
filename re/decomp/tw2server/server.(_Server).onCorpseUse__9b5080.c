
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9b5080(undefined8 *param_1,int param_2,int param_3,undefined4 param_4)

{
  char cVar1;
  undefined8 uVar2;
  int iVar3;
  int extraout_RAX;
  int extraout_RAX_00;
  undefined8 *extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RAX_03;
  int iVar4;
  undefined8 extraout_RCX;
  uint uVar5;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint uVar6;
  uint extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  uint uVar7;
  undefined8 extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int iVar8;
  int extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  undefined8 extraout_RBX_05;
  int extraout_RSI;
  undefined8 *puVar9;
  undefined8 *extraout_RDI;
  int iVar10;
  uint uVar11;
  uint extraout_R9;
  uint extraout_R9_00;
  int unaff_R14;
  undefined1 auVar12 [16];
  undefined8 *puStack0000000000000008;
  uint uStack_1a0;
  uint uStack_198;
  uint uStack_190;
  uint uStack_188;
  uint uStack_180;
  int iStack_178;
  int iStack_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 *puStack_158;
  int iStack_150;
  int iStack_148;
  undefined8 uStack_140;
  undefined8 *puStack_138;
  int iStack_130;
  undefined *puStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined8 uStack_110;
  undefined *puStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  int iStack_e8;
  undefined8 uStack_e0;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined *puStack_60;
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
  while (&uStack_1a0 <= *(uint **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_3 == 0) {
    uStack_120 = func_0x0040aa80(param_4);
    puStack_128 = &UNK_00c423e0;
    auVar12 = func_0x004cc9c0(&UNK_00d311b9,0x57,&puStack_128,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  uVar2 = func_0x009870a0();
  cVar1 = func_0x00a1d040(puStack0000000000000008,param_2,uVar2,&UNK_00cd96f7,0xc);
  if (cVar1 != '\0') {
    return;
  }
  uStack_140 = func_0x009870a0(puStack0000000000000008,param_2);
  auVar12 = func_0x0044eaa0(0,&UNK_00cdc1c8,0xe,&UNK_00cd96f7,0xc);
  func_0x00a75080(puStack0000000000000008,param_2,uStack_140,auVar12._0_8_,auVar12._8_8_);
  if (tx2_internal_config_LootWindowEnabled == '\0') {
    uStack_120 = func_0x0040aa80(param_4);
    puStack_128 = &UNK_00c423e0;
    auVar12 = func_0x004cc9c0(&UNK_00d3b617,0x65,&puStack_128,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  if (*(char *)(param_3 + 0xa4) == '\0') {
    uStack_110 = func_0x0040aa80(param_4);
    puStack_118 = &UNK_00c423e0;
    uStack_100 = func_0x0040ab80(*(undefined8 *)(param_3 + 8),*(undefined8 *)(param_3 + 0x10));
    puStack_108 = &UNK_00c42c20;
    auVar12 = func_0x004cc9c0(&UNK_00d1a2ed,0x3d,&puStack_118,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  iVar3 = 0;
  for (iVar4 = 0; iVar4 < *(int *)(param_3 + 0xe8); iVar4 = iVar4 + 1) {
    if (*(int *)(*(int *)(param_3 + 0xe0) + iVar4 * 8) != 0) {
      iVar3 = iVar3 + 1;
    }
  }
  if (iVar3 == 0) {
    func_0x009b4e20(puStack0000000000000008,param_2,param_4,1,&UNK_00cf512a,0x1b);
    iStack_170 = *(undefined8 *)(param_3 + 0xe8);
    uStack_90 = func_0x0040aa80(param_4);
    puStack_98 = &UNK_00c423e0;
    uStack_80 = func_0x0040ab80(*(undefined8 *)(param_3 + 8),*(undefined8 *)(param_3 + 0x10));
    puStack_88 = &UNK_00c42c20;
    uStack_70 = func_0x0040ab00(iStack_170);
    puStack_78 = &UNK_00c42360;
    auVar12 = func_0x004cc9c0(&UNK_00d38fcf,0x61,&puStack_98,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  uVar2 = func_0x009870a0(puStack0000000000000008,param_2);
  cVar1 = func_0x009b8980(puStack0000000000000008,uVar2,param_3);
  if (cVar1 == '\0') {
    iVar3 = 0;
    for (iVar4 = 0; iVar4 < *(int *)(param_3 + 0xe8); iVar4 = iVar4 + 1) {
      if (*(int *)(*(int *)(param_3 + 0xe0) + iVar4 * 8) != 0) {
        iVar3 = iVar3 + 1;
      }
    }
    uStack_168 = extraout_RBX;
    func_0x0046562b();
    puStack_60 = (undefined *)func_0x0040aa80(param_4);
    puStack_68 = &UNK_00c423e0;
    uStack_50 = func_0x0040ab80(*(undefined8 *)(param_3 + 8),*(undefined8 *)(param_3 + 0x10));
    puStack_58 = &UNK_00c42c20;
    uStack_40 = func_0x0040ab80(uStack_168,extraout_RCX);
    puStack_48 = &UNK_00c42c20;
    uStack_30 = func_0x0040aa80(*(undefined4 *)(param_3 + 0x108));
    puStack_38 = &UNK_00c423e0;
    uStack_20 = func_0x0040ab00(*(undefined8 *)(param_3 + 0x110));
    puStack_28 = &UNK_00c42e60;
    uStack_10 = func_0x0040ab00(iVar3);
    puStack_18 = &UNK_00c42360;
    auVar12 = func_0x004cc9c0(&UNK_00d3f9c5,0x6c,&puStack_68,6,6);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  func_0x009b4e20(puStack0000000000000008,param_2,param_4,0,&UNK_00cde145,0xf);
  uVar6 = *(uint *)(param_3 + 0xe8);
  iVar3 = *(int *)(param_3 + 0xe0);
  uVar5 = 0;
  for (iVar4 = 0; iVar4 < (int)uVar6; iVar4 = iVar4 + 1) {
    if (*(int *)(iVar3 + iVar4 * 8) != 0) {
      uVar5 = uVar5 + 1;
    }
  }
  uVar7 = *(uint *)(param_3 + 0xf0);
  if (uVar5 != uVar6) {
    uStack_190 = uVar6;
    iStack_148 = iVar3;
    iVar3 = func_0x0044af40(&UNK_00c38900,0);
    uVar6 = 0;
    uVar7 = uStack_190;
    iVar8 = iStack_148;
    for (iVar4 = 0; iVar4 < (int)uVar7; iVar4 = iVar4 + 1) {
      iVar10 = *(int *)(iVar8 + iVar4 * 8);
      if (iVar10 != 0) {
        uVar11 = uVar6 + 1;
        if (uVar5 < uVar11) {
          iStack_170 = iVar4;
          iStack_150 = iVar10;
          func_0x0044b020(&UNK_00c38900,iVar3,uVar6,uVar5,uVar11);
          uVar11 = extraout_RBX_00 + 1;
          iVar3 = extraout_RAX;
          uVar5 = extraout_RCX_00;
          uVar7 = uStack_190;
          iVar4 = iStack_170;
          iVar8 = iStack_148;
          iVar10 = iStack_150;
        }
        if (_runtime_writeBarrier == 0) {
          *(int *)(iVar3 + uVar6 * 8) = iVar10;
          uVar6 = uVar11;
        }
        else {
          func_0x00465020();
          iVar3 = extraout_RAX_00;
          uVar5 = extraout_RCX_01;
          iVar4 = extraout_RBX_01;
          iVar8 = extraout_RSI;
          uVar6 = extraout_R9;
        }
      }
    }
    uVar7 = uVar5;
  }
  *(uint *)(param_3 + 0xe8) = uVar6;
  *(uint *)(param_3 + 0xf0) = uVar7;
  if (_runtime_writeBarrier == 0) {
    *(int *)(param_3 + 0xe0) = iVar3;
  }
  else {
    func_0x00465000();
    uVar6 = extraout_R9_00;
  }
  puStack_138 = (undefined8 *)func_0x0044af40(&UNK_00c98520,0,uVar6);
  iVar3 = *(int *)(param_3 + 0xe0);
  iVar4 = *(int *)(param_3 + 0xe8);
  uStack_1a0 = 0;
  iStack_170 = iVar4;
  iStack_130 = iVar3;
  for (iVar8 = 0; iVar8 < iVar4; iVar8 = iVar8 + 1) {
    puVar9 = *(undefined8 **)(iVar3 + iVar8 * 8);
    if (puVar9 != (undefined8 *)0x0) {
      uStack_c8 = *puVar9;
      uStack_c0 = puVar9[1];
      uStack_b8 = puVar9[2];
      uStack_b0 = puVar9[3];
      uStack_a8 = puVar9[4];
      uStack_a0 = puVar9[5];
      uVar5 = uStack_1a0 + 1;
      iStack_178 = iVar8;
      if (uVar6 < uVar5) {
        func_0x0044b020(&UNK_00c98520,puStack_138,uStack_1a0,uVar6,uVar5);
        uVar5 = extraout_RBX_02 + 1;
        puStack_138 = extraout_RAX_01;
        uVar6 = extraout_RCX_02;
        iVar3 = iStack_130;
        iVar4 = iStack_170;
      }
      puVar9 = puStack_138 + uStack_1a0 * 6;
      if (_runtime_writeBarrier == 0) {
        *puVar9 = uStack_c8;
        puVar9[1] = uStack_c0;
        puStack_138[uStack_1a0 * 6 + 2] = uStack_b8;
        puStack_138[uStack_1a0 * 6 + 3] = uStack_b0;
        *(undefined4 *)(puStack_138 + uStack_1a0 * 6 + 4) = (undefined4)uStack_a8;
        *(undefined4 *)((int)puStack_138 + uStack_1a0 * 0x30 + 0x24) = uStack_a8._4_4_;
        *(undefined4 *)(puStack_138 + uStack_1a0 * 6 + 5) = (undefined4)uStack_a0;
        *(undefined4 *)((int)puStack_138 + uStack_1a0 * 0x30 + 0x2c) = uStack_a0._4_4_;
        iVar8 = iStack_178;
        uStack_1a0 = uVar5;
      }
      else {
        uStack_198 = uVar6;
        uStack_180 = uVar5;
        puStack_158 = puStack_138;
        func_0x004137a0(&UNK_00c98520,puVar9,&uStack_c8);
        puStack_138 = puStack_158;
        uVar6 = uStack_198;
        iVar8 = iStack_178;
        iVar3 = iStack_130;
        iVar4 = iStack_170;
        uStack_1a0 = uStack_180;
      }
    }
  }
  uStack_188 = uVar6;
  func_0x0080f2e0(param_4,puStack_138,uStack_1a0,uVar6,0,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX_02,extraout_RBX_03,extraout_RCX_03,param_2);
  if (uStack_1a0 == 0) {
    iVar3 = 0;
    puVar9 = extraout_RDI;
  }
  else {
    iVar4 = 0;
    iVar3 = 0;
    puVar9 = puStack_138;
    while( true ) {
      uStack_f8 = *puVar9;
      uStack_f0 = puVar9[1];
      iStack_e8 = puVar9[2];
      uStack_e0 = puVar9[3];
      uStack_d8 = (undefined4)puVar9[4];
      uStack_d4 = *(undefined4 *)((int)puVar9 + 0x24);
      uStack_d0 = *(undefined4 *)(puVar9 + 5);
      uStack_cc = *(undefined4 *)((int)puVar9 + 0x2c);
      if ((0 < iStack_e8) || (puVar9[4] != 0)) {
        iVar3 = iVar3 + 1;
      }
      iVar4 = iVar4 + 1;
      if ((int)uStack_1a0 <= iVar4) break;
      puVar9 = puVar9 + 6;
    }
    puVar9 = puStack_138;
  }
  uStack_160 = extraout_RAX_03;
  func_0x0080f260(puStack_138,uStack_1a0,uStack_188,puVar9);
  iStack_170 = extraout_RBX_05;
  func_0x0046562b();
  puStack_68 = &UNK_00c42ea0;
  puStack_60 = &runtime_staticuint64s + (uint)tx2_internal_config_LootShowItemMsgID * 8;
  uStack_50 = func_0x0040aa80(param_4);
  puStack_58 = &UNK_00c423e0;
  uStack_40 = func_0x0040ab80(*(undefined8 *)(param_3 + 8),*(undefined8 *)(param_3 + 0x10));
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab00(uStack_1a0);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(iVar3);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab00(iStack_170);
  puStack_18 = &UNK_00c42360;
  auVar12 = func_0x004cc9c0(&UNK_00d4ca15,0x86,&puStack_68,6,6);
  func_0x0096a500(puStack0000000000000008,uStack_160,extraout_RBX_04,extraout_RCX_04,
                  *(undefined8 *)(param_2 + 0x28),auVar12._0_8_,auVar12._8_8_,0);
  return;
}

