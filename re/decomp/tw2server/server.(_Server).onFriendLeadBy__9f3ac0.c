
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9f3ac0(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  undefined8 *puVar1;
  int iVar2;
  byte bVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar7;
  int iVar8;
  int iVar9;
  undefined *puVar10;
  char extraout_BL;
  char extraout_BL_00;
  int iVar11;
  int iVar12;
  int unaff_R14;
  undefined1 auVar13 [16];
  undefined8 *puStack0000000000000008;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  int iStack_f8;
  undefined *puStack_f0;
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined *puStack_d8;
  undefined *puStack_d0;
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
  undefined *puStack_70;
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
  uStack0000000000000018 = param_3;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&iStack_f8 <= *(int **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  iVar5 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(param_2 + 0xc0),
                          *(undefined8 *)(param_2 + 200));
  if ((extraout_BL == '\0') || (iVar5 == 0)) {
    return;
  }
  bVar3 = func_0x009f63e0(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028);
  if (extraout_BL_00 == '\0') {
    uStack_c0 = func_0x0040ab80(*(undefined8 *)(iVar5 + 0x50),*(undefined8 *)(iVar5 + 0x58));
    puStack_c8 = &UNK_00c42c20;
    uStack_b0 = func_0x0040ab00(uStack0000000000000020);
    puStack_b8 = &UNK_00c42360;
    uStack_a0 = func_0x0040ac20(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028
                               );
    puStack_a8 = &UNK_00c40180;
    auVar13 = func_0x004cc9c0(&UNK_00d2b7a4,0x51,&puStack_c8,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
    return;
  }
  uStack_90 = func_0x0040ab80(*(undefined8 *)(iVar5 + 0x50),*(undefined8 *)(iVar5 + 0x58));
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040ab00(uStack0000000000000020);
  puStack_88 = &UNK_00c42360;
  puStack_70 = (undefined *)
               func_0x0040ac20(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028)
  ;
  puStack_78 = &UNK_00c40180;
  puStack_68 = &UNK_00c40d60;
  puStack_f0 = &runtime_staticuint64s + (uint)bVar3 * 8;
  puStack_60 = puStack_f0;
  auVar13 = func_0x004cc9c0(&UNK_00d1af3c,0x3e,&puStack_98,4,4);
  func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
  puVar1 = *(undefined8 **)(iVar5 + 0x540);
  if (puVar1 == (undefined8 *)0x0) {
    uStack_e0 = func_0x0040ab80(*(undefined8 *)(iVar5 + 0x50),*(undefined8 *)(iVar5 + 0x58));
    puStack_e8 = &UNK_00c42c20;
    puStack_d8 = &UNK_00c40d60;
    puStack_d0 = puStack_f0;
    auVar13 = func_0x004cc9c0(&UNK_00d34650,0x5b,&puStack_e8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
    return;
  }
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iVar5 + 0x540) = 0;
  }
  else {
    func_0x00465000();
  }
  iVar6 = func_0x004b2c40(puVar1[3],puVar1[4],puVar1[5]);
  if (_tx2_internal_config_FriendTPAskMS * 1000000 < iVar6) {
    uStack_90 = func_0x0040ab80(*(undefined8 *)(iVar5 + 0x50),*(undefined8 *)(iVar5 + 0x58));
    puStack_98 = &UNK_00c42c20;
    uStack_80 = func_0x0040ab80(*puVar1,puVar1[1]);
    puStack_88 = &UNK_00c42c20;
    puStack_78 = &UNK_00c40d60;
    puStack_70 = puStack_f0;
    puStack_60 = (undefined *)func_0x0040ab00(iVar6 / 1000000);
    puStack_68 = &UNK_00c42420;
    auVar13 = func_0x004cc9c0(&UNK_00d351c0,0x5c,&puStack_98,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
    return;
  }
  if (bVar3 == 0) {
    if (iVar6 + _tx2_internal_config_FriendTPLeadInternal * -1000000000 + 399999999U < 1199999999) {
      uVar7 = 0x2a;
      puVar10 = &UNK_00d085c0;
    }
    else {
      uVar7 = 0xc;
      puVar10 = &UNK_00cd96a3;
    }
    func_0x00465630();
    uStack_50 = func_0x0040ab80(*(undefined8 *)(iVar5 + 0x50),*(undefined8 *)(iVar5 + 0x58));
    puStack_58 = &UNK_00c42c20;
    uStack_40 = func_0x0040ab80(*puVar1,puVar1[1]);
    puStack_48 = &UNK_00c42c20;
    uStack_30 = func_0x0040ab00(iVar6 / 1000000);
    puStack_38 = &UNK_00c42420;
    uStack_20 = func_0x0040ab00(_tx2_internal_config_FriendTPLeadInternal);
    puStack_28 = &UNK_00c42360;
    uStack_10 = func_0x0040ab80(puVar10,uVar7);
    puStack_18 = &UNK_00c42c20;
    auVar13 = func_0x004cc9c0(&UNK_00d42cd8,0x70,&puStack_58,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
    func_0x009f4560(puStack0000000000000008,iVar5,puVar1,0);
    return;
  }
  if (((*(char *)(iVar5 + 0x1d8) != '\0') || (*(sdword *)(iVar5 + 0x94) == 0xe)) ||
     (*(sdword *)(iVar5 + 0x94) == 0x11)) {
    uStack_90 = func_0x0040ab80(*(undefined8 *)(iVar5 + 0x50),*(undefined8 *)(iVar5 + 0x58));
    puStack_98 = &UNK_00c42c20;
    uStack_80 = func_0x0040ab80(*puVar1,puVar1[1]);
    puStack_88 = &UNK_00c42c20;
    puStack_78 = &UNK_00c40d60;
    puStack_70 = &runtime_staticuint64s + (uint)*(byte *)(iVar5 + 0x1d8) * 8;
    puStack_60 = (undefined *)func_0x0040aa80(*(undefined4 *)(iVar5 + 0x94));
    puStack_68 = &UNK_00c42e20;
    auVar13 = func_0x004cc9c0(&UNK_00d32b35,0x59,&puStack_98,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
    if (tx2_internal_config_FriendTPNotice != '\0') {
      func_0x009ebde0(puStack0000000000000008,iVar5,&UNK_00d14718,0x36);
    }
    func_0x009f4560(puStack0000000000000008,iVar5,puVar1,0);
    return;
  }
  iVar6 = *(int *)(iVar5 + 0x430);
  iVar11 = *(int *)(iVar5 + 0x428);
  uVar7 = *puVar1;
  iVar2 = puVar1[1];
  iStack_f8 = iVar11;
  for (iVar8 = 0; iVar8 < iVar6; iVar8 = iVar8 + 1) {
    iVar12 = iVar8 * 0x60;
    iVar9 = iVar11 + iVar12;
    if (*(int *)(iVar11 + 8 + iVar12) == iVar2) {
      cVar4 = func_0x004029c0(*(undefined8 *)(iVar11 + iVar12),uVar7);
      if (cVar4 != '\0') goto LAB_009f4390;
      iVar11 = iStack_f8;
    }
  }
  iVar9 = 0;
LAB_009f4390:
  if (iVar9 == 0) {
    uStack_e0 = func_0x0040ab80(*(undefined8 *)(iVar5 + 0x50),*(undefined8 *)(iVar5 + 0x58));
    puStack_e8 = &UNK_00c42c20;
    puStack_d0 = (undefined *)func_0x0040ab80(*puVar1,puVar1[1]);
    puStack_d8 = &UNK_00c42c20;
    auVar13 = func_0x004cc9c0(&UNK_00d4603f,0x77,&puStack_e8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
  }
  uStack_e0 = func_0x0040ab80(*(undefined8 *)(iVar5 + 0x50),*(undefined8 *)(iVar5 + 0x58));
  puStack_e8 = &UNK_00c42c20;
  puStack_d0 = (undefined *)func_0x0040ab80(*puVar1,puVar1[1]);
  puStack_d8 = &UNK_00c42c20;
  auVar13 = func_0x004cc9c0(&UNK_00d2646d,0x4c,&puStack_e8,2,2);
  func_0x00530e00(*puStack0000000000000008,auVar13._0_8_,auVar13._8_8_);
  func_0x009f4560(puStack0000000000000008,iVar5,puVar1,1);
  return;
}

