
void func_afab80(undefined8 *param_1,int param_2,undefined8 param_3,undefined4 param_4,int param_5,
                int param_6,undefined8 param_7)

{
  byte bVar1;
  int *piVar2;
  sdword *psVar3;
  uint uVar4;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined1 *extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RAX_03;
  undefined8 extraout_RAX_04;
  undefined8 extraout_RAX_05;
  int iVar5;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  uint extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  undefined8 extraout_RCX_05;
  int iVar6;
  uint uVar7;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  int extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  undefined8 extraout_RBX_05;
  uint uVar8;
  int iVar9;
  uint uVar10;
  undefined1 *puVar11;
  undefined8 uVar12;
  int extraout_R10;
  uint extraout_R11;
  uint uVar13;
  int iVar14;
  int unaff_R14;
  undefined1 auVar15 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000028;
  int iStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined8 uStack_560;
  int iStack_558;
  int iStack_550;
  int iStack_548;
  int iStack_540;
  undefined8 uStack_538;
  undefined8 uStack_530;
  undefined2 uStack_523;
  byte bStack_521;
  undefined5 uStack_520;
  undefined3 uStack_51b;
  undefined1 auStack_518 [768];
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 *puStack_208;
  int iStack_200;
  undefined *puStack_1f8;
  undefined8 uStack_1f0;
  undefined *puStack_1e8;
  undefined8 uStack_1e0;
  undefined *puStack_1d8;
  undefined8 uStack_1d0;
  undefined *puStack_1c8;
  undefined *puStack_1c0;
  undefined *puStack_1b8;
  undefined8 uStack_1b0;
  undefined *puStack_1a8;
  undefined8 uStack_1a0;
  undefined *puStack_198;
  undefined8 uStack_190;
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
  undefined *puStack_50;
  undefined *puStack_48;
  undefined *puStack_40;
  undefined *puStack_38;
  undefined *puStack_30;
  undefined *puStack_28;
  undefined *puStack_20;
  undefined *puStack_18;
  undefined *puStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  iStack0000000000000028 = param_5;
  iStack0000000000000030 = param_6;
  uStack0000000000000038 = param_7;
  while (&uStack_560 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_530 = param_3;
  auVar15 = func_0x00afa140(param_3);
  iVar14 = auVar15._8_8_;
  puStack_208 = auVar15._0_8_;
  if (puStack_208 == (undefined8 *)0x0) {
    uStack_1f0 = func_0x0040ab00(uStack_530);
    puStack_1f8 = &UNK_00c42360;
    uStack_1e0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1e8 = &UNK_00c42c20;
    auVar15 = func_0x004cc9c0(&UNK_00d247f5,0x4a,&puStack_1f8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  piVar2 = (int *)puStack_208[0x12];
  if ((((puStack_208[0x13] == 0xb) && (*piVar2 == 0x73614d6c6c696b53)) &&
      ((short)piVar2[1] == 0x6574)) && (*(char *)((int)piVar2 + 10) == 'r')) {
    func_0x00b14d80(puStack0000000000000008,iStack0000000000000010,puStack_208,param_4,
                    iStack0000000000000028,iStack0000000000000030,uStack0000000000000038);
    return;
  }
  if (((puStack_208[0x13] == 6) && ((sdword)*piVar2 == 0x746e654d)) &&
     (*(short *)((int)piVar2 + 4) == 0x726f)) {
    func_a32800(puStack0000000000000008,iStack0000000000000010,puStack_208,param_4,
                iStack0000000000000028,iStack0000000000000030,uStack0000000000000038);
    return;
  }
  if (((puStack_208[2] == 9) && (*(int *)puStack_208[1] == -0x441b7e7f165f431c)) &&
     ((char)((int *)puStack_208[1])[1] == -0x67)) {
    psVar3 = (sdword *)puStack_208[8];
    if (((puStack_208[9] == 6) &&
        (((*psVar3 == -0x1968731b && ((short)psVar3[1] == -0x686a)) ||
         ((*psVar3 == -0x1968721b && ((short)psVar3[1] == -0x686a)))))) ||
       (((puStack_208[9] == 6 && (*psVar3 == -0x19555b1b)) && ((short)psVar3[1] == -0x686a)))) {
      func_a56100(puStack0000000000000008,iStack0000000000000010,puStack_208,param_4,
                  iStack0000000000000028,iStack0000000000000030,uStack0000000000000038);
      return;
    }
  }
  if (iVar14 == 0) {
    if (iStack0000000000000030 == 6) {
      func_0x0046560b();
      uStack_c0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                  *(undefined8 *)(iStack0000000000000010 + 200));
      puStack_c8 = &UNK_00c42c20;
      uStack_b0 = func_0x0040ab80(puStack_208[8],puStack_208[9]);
      puStack_b8 = &UNK_00c42c20;
      uStack_a0 = func_0x0040ab00(uStack_530);
      puStack_a8 = &UNK_00c42360;
      uStack_90 = func_0x0040aa80(param_4);
      puStack_98 = &UNK_00c423e0;
      uStack_80 = func_0x0040ab80(puStack_208[0x12],puStack_208[0x13]);
      puStack_88 = &UNK_00c42c20;
      uStack_70 = func_0x0040ab80(puStack_208[1],puStack_208[2]);
      puStack_78 = &UNK_00c42c20;
      uStack_60 = func_0x0040ac20(iStack0000000000000028,iStack0000000000000030,
                                  uStack0000000000000038);
      puStack_68 = &UNK_00c40180;
      puStack_58 = &UNK_00c42ea0;
      puStack_50 = &runtime_staticuint64s + (uint)*(byte *)(iStack0000000000000028 + 4) * 8;
      puStack_48 = &UNK_00c42ea0;
      puStack_40 = &runtime_staticuint64s + (uint)*(byte *)(iStack0000000000000028 + 5) * 8;
      puStack_38 = &UNK_00c42360;
      puStack_30 = &UNK_0100fbe0;
      puStack_28 = &UNK_00c42360;
      puStack_20 = &UNK_0100fc98;
      puStack_18 = &UNK_00c42360;
      puStack_10 = &UNK_0100fbe0;
      auVar15 = func_0x004cc9c0(&UNK_00d67e30,0x16b,&puStack_c8,0xc,0xc);
      func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
      return;
    }
    uStack_1f0 = func_0x0040ab00(uStack_530);
    puStack_1f8 = &UNK_00c42360;
    uStack_1e0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1e8 = &UNK_00c42c20;
    auVar15 = func_0x004cc9c0(&UNK_00d2483f,0x4a,&puStack_1f8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  if (iStack0000000000000030 != 0xd) {
    uStack_1d0 = func_0x0040ab00(iStack0000000000000030);
    puStack_1d8 = &UNK_00c42360;
    puStack_1c8 = &UNK_00c42360;
    puStack_1c0 = &UNK_01010000;
    uStack_1b0 = func_0x0040ac20(iStack0000000000000028,iStack0000000000000030,
                                 uStack0000000000000038);
    puStack_1b8 = &UNK_00c40180;
    uStack_1a0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1a8 = &UNK_00c42c20;
    auVar15 = func_0x004cc9c0(&UNK_00d2f3bc,0x55,&puStack_1d8,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  bVar1 = *(byte *)(iStack0000000000000028 + 4);
  uVar4 = *(uint *)(iVar14 + 0x58);
  iVar14 = *(int *)(iVar14 + 0x50);
  if (uVar4 == 0) {
    iVar5 = 1;
  }
  else {
    iVar5 = ((int)(SUB168(SEXT816(-0x5555555555555555) * SEXT816((int)(uVar4 + 0x2f)),8) + uVar4 +
                  0x2f) >> 5) - ((int)(uVar4 + 0x2f) >> 0x3f);
  }
  if (iVar5 <= (int)(uint)bVar1) {
    uStack_1d0 = func_0x0040ab00((uint)bVar1);
    puStack_1d8 = &UNK_00c42360;
    puStack_1c0 = (undefined *)func_0x0040ab00(iVar5);
    puStack_1c8 = &UNK_00c42360;
    uStack_1b0 = func_0x0040ab00(uStack_530);
    puStack_1b8 = &UNK_00c42360;
    uStack_1a0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1a8 = &UNK_00c42c20;
    auVar15 = func_0x004cc9c0(&UNK_00d30429,0x56,&puStack_1d8,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar15._0_8_,auVar15._8_8_);
    return;
  }
  uStack_530 = *puStack_208;
  uVar7 = 0x14650fb0739d0383;
  for (iVar5 = 0; iVar5 < (int)uVar4; iVar5 = iVar5 + 1) {
    uVar7 = (uVar7 ^ *(uint *)(iVar14 + iVar5 * 8)) * 0x100000001b3;
  }
  iStack_550 = (uVar7 ^ uVar4) * 0x100000001b3;
  if ((*(int *)(iStack0000000000000028 + 5) != 0) &&
     (*(int *)(iStack0000000000000028 + 5) == iStack_550)) {
    uStack_523 = (undefined2)uStack_530;
    uStack_520 = (undefined5)iStack_550;
    uStack_51b = (undefined3)((uint)iStack_550 >> 0x28);
    iStack_540 = iStack_550;
    bStack_521 = bVar1;
    func_0x00803a60(0xffffff81,param_4,&uStack_523,0xb,0xb,0,0);
    func_0x00978500(puStack0000000000000008,extraout_RAX,extraout_RBX,extraout_RCX,
                    iStack0000000000000010);
    uStack_210 = extraout_RAX_00;
    func_0x00465630();
    uStack_190 = func_0x0040aa00(uStack_530);
    puStack_198 = &UNK_00c42de0;
    uStack_180 = func_0x0040ab00(bVar1);
    puStack_188 = &UNK_00c42360;
    uStack_170 = func_0x0040ab00(iStack_550);
    puStack_178 = &UNK_00c42e60;
    uStack_160 = func_0x0040aa80(param_4);
    puStack_168 = &UNK_00c423e0;
    uStack_150 = func_0x0040ab00(extraout_RBX_00);
    puStack_158 = &UNK_00c42360;
    auVar15 = func_0x004cc9c0(&UNK_00d36e1f,0x5e,&puStack_198,5,5);
    func_0x0096a500(puStack0000000000000008,uStack_210,extraout_RBX_00,extraout_RCX_00,
                    *(undefined8 *)(iStack0000000000000010 + 0x28),auVar15._0_8_,auVar15._8_8_,0);
    return;
  }
  iStack_200 = iVar14;
  func_0x0046553c();
  iVar6 = extraout_R10 * 0x30;
  uVar10 = 0x30;
  puVar11 = auStack_518;
  uVar7 = 0;
  uVar13 = extraout_R11;
  iStack_548 = iVar6;
  for (iVar5 = 0; iVar5 < 0x30; iVar5 = iVar5 + 1) {
    iVar9 = iVar5 + iVar6;
    uVar8 = uVar7;
    if ((-1 < iVar9) && (iVar9 < (int)uVar13)) {
      uVar8 = uVar7 + 1;
      uVar12 = *(undefined8 *)(iVar14 + iVar9 * 8);
      if (uVar10 < uVar8) {
        iStack_558 = iVar5;
        uStack_538 = uVar12;
        func_0x0044b020(&UNK_00c83ea0,puVar11,uVar7,uVar10,uVar8);
        uVar8 = extraout_RBX_01 + 1;
        iVar5 = iStack_558;
        iVar6 = iStack_548;
        uVar10 = extraout_RCX_01;
        puVar11 = extraout_RAX_01;
        uVar12 = uStack_538;
        uVar13 = uVar4;
        iVar14 = iStack_200;
      }
      iVar9 = uVar7 * 0x10;
      *(int *)(puVar11 + iVar9) = iVar5;
      *(short *)(puVar11 + iVar9 + 8) = (short)uVar12;
      *(undefined2 *)(puVar11 + iVar9 + 10) = 1;
    }
    uVar7 = uVar8;
  }
  func_0x00814340(puVar11,uVar7,uVar10);
  uStack_560 = extraout_RBX_02;
  func_0x008140c0(uStack_530,bVar1,iStack_550,extraout_RAX_02,extraout_RBX_02,extraout_RCX_02);
  func_0x00803a60(0xffffff82,param_4,extraout_RAX_03,extraout_RBX_03,extraout_RCX_03,0,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX_04,extraout_RBX_04,extraout_RCX_04,
                  iStack0000000000000010);
  uStack_218 = extraout_RAX_05;
  func_0x00465622();
  uStack_140 = func_0x0040aa00(uStack_530);
  puStack_148 = &UNK_00c42de0;
  uStack_130 = func_0x0040ab00(bVar1);
  puStack_138 = &UNK_00c42360;
  uStack_120 = func_0x0040ab00(iStack_550);
  puStack_128 = &UNK_00c42e60;
  uStack_110 = func_0x0040ab00(uVar7);
  puStack_118 = &UNK_00c42360;
  uStack_100 = func_0x0040ab00(uStack_560);
  puStack_108 = &UNK_00c42360;
  uStack_f0 = func_0x0040ab00(extraout_RBX_05);
  puStack_f8 = &UNK_00c42360;
  uStack_e0 = func_0x0040aa80(param_4);
  puStack_e8 = &UNK_00c423e0;
  uStack_d0 = func_0x0040ab80(puStack_208[8],puStack_208[9]);
  puStack_d8 = &UNK_00c42c20;
  auVar15 = func_0x004cc9c0(&UNK_00d38f0d,0x61,&puStack_148,8,8);
  func_0x0096a500(puStack0000000000000008,uStack_218,extraout_RBX_05,extraout_RCX_05,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar15._0_8_,auVar15._8_8_,0);
  return;
}

