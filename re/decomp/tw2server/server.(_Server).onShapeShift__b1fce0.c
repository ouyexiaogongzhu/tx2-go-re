
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b1fce0(undefined8 *param_1,int param_2,int param_3,int param_4,undefined8 param_5)

{
  undefined8 uVar1;
  char cVar2;
  int iVar3;
  uint extraout_RAX;
  undefined8 *puVar4;
  undefined8 extraout_RCX;
  int iVar5;
  char extraout_BL;
  int extraout_RBX;
  int iVar6;
  uint uVar7;
  undefined8 *puVar8;
  int unaff_R14;
  undefined1 auVar9 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  int iStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined8 uStack_118;
  undefined *puStack_110;
  undefined8 uStack_108;
  uint uStack_100;
  int iStack_f8;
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
  uStack0000000000000028 = param_5;
  iStack0000000000000020 = param_4;
  while (&uStack_118 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if ((iStack0000000000000010 == 0) || (tx2_internal_config_SoulEnabled == '\0')) {
    return;
  }
  iVar3 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iVar3 == 0)) {
    uStack_108 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_110 = &UNK_00c42c20;
    auVar9 = func_0x004cc9c0(&UNK_00d1c86a,0x40,&puStack_110,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  if (iStack0000000000000020 < 1) {
    uStack_e0 = func_0x0040ab80(*(undefined8 *)(iVar3 + 0x50),*(undefined8 *)(iVar3 + 0x58));
    puStack_e8 = &UNK_00c42c20;
    uStack_d0 = func_0x0040ab00(iStack0000000000000020);
    puStack_d8 = &UNK_00c42360;
    auVar9 = func_0x004cc9c0(&UNK_00d21f9e,0x47,&puStack_e8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  uVar7 = (uint)*(byte *)(iStack0000000000000020 + -1 + iStack0000000000000018);
  if (uVar7 == 0) {
    func_0x00b225c0(puStack0000000000000008,iStack0000000000000010,iVar3,&UNK_00cef99c,0x18);
    return;
  }
  cVar2 = func_0x00a1d040(puStack0000000000000008,iStack0000000000000010,iVar3,&UNK_00cd30b9,6);
  if (cVar2 != '\0') {
    return;
  }
  func_0x00465630();
  uStack_50 = func_0x0040ab80(*(undefined8 *)(iVar3 + 0x50),*(undefined8 *)(iVar3 + 0x58));
  puStack_58 = &UNK_00c42c20;
  uStack_40 = func_0x0040ab00(uVar7);
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040ab00();
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(iStack0000000000000020);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ac20(iStack0000000000000018,iStack0000000000000020,uStack0000000000000028);
  puStack_18 = &UNK_00c40180;
  auVar9 = func_0x004cc9c0(&UNK_00d3a6e0,99,&puStack_58,5,5);
  func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
  iVar5 = *(int *)(iVar3 + 0x168);
  for (iVar6 = 0; iVar6 < *(int *)(iVar3 + 0x170); iVar6 = iVar6 + 1) {
    puVar8 = (undefined8 *)(iVar5 + iVar6 * 0x68);
    if (*(int *)(iVar5 + iVar6 * 0x68) == uVar7 - 1) goto LAB_00b20100;
  }
  puVar8 = (undefined8 *)0x0;
LAB_00b20100:
  if (puVar8 == (undefined8 *)0x0) {
    auVar9 = func_0x00b1d6a0(iVar5,*(int *)(iVar3 + 0x170),*(undefined8 *)(iVar3 + 0x178));
    uStack_118 = auVar9._0_8_;
    uStack_90 = func_0x0040ab80(*(undefined8 *)(iVar3 + 0x50),*(undefined8 *)(iVar3 + 0x58));
    puStack_98 = &UNK_00c42c20;
    uStack_80 = func_0x0040ab00(uVar7);
    puStack_88 = &UNK_00c42360;
    uStack_70 = func_0x0040ab00(uVar7 - 1);
    puStack_78 = &UNK_00c42360;
    uStack_60 = func_0x0040ab80(uStack_118,auVar9._8_8_);
    puStack_68 = &UNK_00c42c20;
    auVar9 = func_0x004cc9c0(&UNK_00d338de,0x5a,&puStack_98,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  if (*(int *)(iVar3 + 0x180) == 0) {
    uStack_e0 = func_0x0040ab00(puVar8[1]);
    puStack_e8 = &UNK_00c42360;
    uStack_d0 = func_0x0040ab00(*puVar8);
    puStack_d8 = &UNK_00c42360;
    auVar9 = func_0x004cc9c0(&UNK_00cdc22a,0xe,&puStack_e8,2,2);
    func_0x00a75080(puStack0000000000000008,iStack0000000000000010,iVar3,auVar9._0_8_,auVar9._8_8_);
  }
  if ((((tx2_internal_config_ProgressBarEnabled != '\0') &&
       (0 < _tx2_internal_config_SoulProgressSecs)) && (*(int *)(iVar3 + 0x180) == 0)) &&
     (*(char *)(iVar3 + 0x1d8) == '\0')) {
    if (_tx2_internal_config_SoulHunShiftValue < 0) {
      iVar5 = 0;
    }
    else {
      iVar5 = _tx2_internal_config_SoulHunShiftValue;
      if (0xffff < _tx2_internal_config_SoulHunShiftValue) {
        iVar5 = 0xffff;
      }
    }
    if (((iVar5 < 1) || (iVar5 <= (int)puVar8[2])) &&
       ((_tx2_internal_config_SoulPPValue == 0 ||
        (((int)puVar8[0xb] < 1 || ((int)puVar8[0xb] <= *(int *)(iVar3 + 0x150))))))) {
      func_0x004b31a0();
      iVar6 = _tx2_internal_config_SoulProgressSecs;
      iVar5 = extraout_RBX;
      if ((int)extraout_RAX < 0) {
        iVar5 = ((extraout_RAX & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
      }
      uStack_100 = extraout_RAX;
      iStack_f8 = extraout_RBX;
      uStack_f0 = extraout_RCX;
      if (iVar5 + -0xe7791f700 < *(int *)(iVar3 + 0x198)) {
        uStack_c0 = func_0x0040ab80(*(undefined8 *)(iVar3 + 0x50),*(undefined8 *)(iVar3 + 0x58));
        puStack_c8 = &UNK_00c42c20;
        uStack_b0 = func_0x0040ab00(puVar8[1]);
        puStack_b8 = &UNK_00c42360;
        uStack_a0 = func_0x0040ab00((*(int *)(iVar3 + 0x198) - iVar5) + 0xe7791f700);
        puStack_a8 = &UNK_00c42420;
        auVar9 = func_0x004cc9c0(&UNK_00d31bfd,0x58,&puStack_c8,3,3);
        func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
        return;
      }
      iVar5 = *(int *)(iVar3 + 0x1a0);
      uStack_e0 = func_0x0040ab00(puVar8[1]);
      puStack_e8 = &UNK_00c42360;
      uStack_d0 = func_0x0040ab00(*puVar8);
      puStack_d8 = &UNK_00c42360;
      auVar9 = func_0x004cc9c0(&UNK_00cdc22a,0xe,&puStack_e8,2,2);
      func_0x00a74300((double)iVar6,puStack0000000000000008,iStack0000000000000010,iVar3,
                      _tx2_internal_config_ProgressActionUse,0,auVar9._0_8_,auVar9._8_8_);
      func_0x00465630();
      uStack_50 = func_0x0040ab80(*(undefined8 *)(iVar3 + 0x50),*(undefined8 *)(iVar3 + 0x58));
      puStack_58 = &UNK_00c42c20;
      uStack_40 = func_0x0040ab00(puVar8[1]);
      puStack_48 = &UNK_00c42360;
      uStack_30 = func_0x0040ab00(*puVar8);
      puStack_38 = &UNK_00c42360;
      uStack_20 = func_0x0040ab00(iVar6);
      puStack_28 = &UNK_00c42360;
      uStack_10 = func_0x0040ab00();
      puStack_18 = &UNK_00c42360;
      auVar9 = func_0x004cc9c0(&UNK_00d4ad5b,0x81,&puStack_58,5,5);
      func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
      uVar1 = *puVar8;
      puVar4 = (undefined8 *)func_0x0040d440(&UNK_00ca2fc0);
      puVar8 = puStack0000000000000008;
      *puVar4 = &tx2_internal_server___Server__onShapeShift_func1;
      if (_runtime_writeBarrier == 0) {
        puVar4[1] = puStack0000000000000008;
        puVar4[2] = iStack0000000000000010;
        puVar4[3] = iVar3;
      }
      else {
        func_0x00464fc0();
        func_0x00465000();
        puVar4 = (undefined8 *)func_0x00465000();
      }
      puVar4[4] = uVar1;
      puVar4[5] = iVar5 + 1;
      func_0x0094fde0(puVar8,iVar6 * 1000000000,puVar4);
      return;
    }
  }
  func_0x00b20f40(puStack0000000000000008,iStack0000000000000010,iVar3,puVar8);
  return;
}

