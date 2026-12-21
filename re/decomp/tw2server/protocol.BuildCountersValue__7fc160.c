
undefined1  [24] func_7fc160(void)

{
  uint uVar1;
  undefined4 *puVar2;
  uint extraout_RCX;
  undefined1 auVar3 [24];
  uint extraout_RCX_00;
  undefined1 auVar4 [24];
  uint uVar5;
  uint uVar6;
  undefined2 *puVar7;
  undefined2 *puVar8;
  int unaff_R14;
  undefined2 in_stack_00000008;
  undefined2 in_stack_00000010;
  undefined2 in_stack_00000018;
  undefined2 in_stack_00000020;
  undefined2 uStack_126;
  undefined2 uStack_124;
  undefined2 uStack_122;
  undefined2 uStack_120;
  undefined2 uStack_11e;
  undefined2 uStack_11c;
  undefined2 uStack_11a;
  uint uStack_118;
  uint uStack_110;
  uint uStack_108;
  uint uStack_100;
  undefined2 *puStack_f8;
  undefined2 *puStack_f0;
  uint uStack_e8;
  int iStack_e0;
  undefined4 *puStack_d8;
  undefined4 *puStack_d0;
  undefined2 *puStack_c8;
  undefined2 *puStack_c0;
  undefined2 **ppuStack_b8;
  undefined2 *puStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined2 *puStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined2 *puStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined2 *puStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined2 *puStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined2 *puStack_38;
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined2 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  while (&puStack_d0 <= *(undefined4 ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_120 = in_stack_00000008;
  uStack_122 = in_stack_00000010;
  uStack_124 = in_stack_00000018;
  if (tx2_internal_config_AttrLegacyVars == '\0') {
    uStack_126 = in_stack_00000020;
    func_0x0046562b();
    puStack_68 = &uStack_120;
    uStack_60 = 2;
    uStack_58 = 2;
    puStack_50 = &uStack_122;
    uStack_48 = 2;
    uStack_40 = 2;
    puStack_38 = &uStack_124;
    uStack_30 = 2;
    uStack_28 = 2;
    puStack_20 = &uStack_126;
    uStack_18 = 2;
    uStack_10 = 2;
    puVar2 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,4,4);
    *puVar2 = 4;
    ppuStack_b8 = &puStack_68;
    iStack_e0 = 0;
    uStack_118 = 4;
    uVar5 = 4;
    while( true ) {
      puVar7 = ppuStack_b8[1];
      uVar1 = (int)puVar7 + uStack_118;
      uVar6 = uStack_118;
      puVar8 = *ppuStack_b8;
      if (uVar5 < uVar1) {
        uStack_e8 = uStack_118;
        uStack_118 = uVar1;
        puStack_f8 = puVar7;
        puStack_c8 = *ppuStack_b8;
        puVar2 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uStack_e8,uVar5,uVar1);
        uVar5 = extraout_RCX;
        uVar6 = uStack_e8;
        puVar7 = puStack_f8;
        puVar8 = puStack_c8;
        uVar1 = uStack_118;
      }
      uStack_118 = uVar1;
      uStack_108 = uVar5;
      puStack_d8 = puVar2;
      func_0x00465cc0(uVar6 + (int)puVar2,puVar8,puVar7);
      iStack_e0 = iStack_e0 + 1;
      if (3 < iStack_e0) break;
      ppuStack_b8 = ppuStack_b8 + 3;
      puVar2 = puStack_d8;
      uVar5 = uStack_108;
    }
    auVar3._8_8_ = uStack_118;
    auVar3._0_8_ = puStack_d8;
    auVar3._16_8_ = uStack_108;
    return auVar3;
  }
  puStack_b0 = &uStack_11a;
  uStack_a8 = 2;
  uStack_a0 = 2;
  puStack_98 = &uStack_11c;
  uStack_90 = 2;
  uStack_88 = 2;
  puStack_80 = &uStack_11e;
  uStack_78 = 2;
  uStack_70 = 2;
  uStack_11e = uStack_124;
  uStack_11c = uStack_122;
  uStack_11a = uStack_120;
  puVar2 = (undefined4 *)func_0x0044af40(&UNK_00c42ea0,4,4);
  *puVar2 = 3;
  ppuStack_b8 = &puStack_b0;
  iStack_e0 = 0;
  uStack_110 = 4;
  uVar5 = 4;
  while( true ) {
    puVar7 = ppuStack_b8[1];
    uVar1 = (int)puVar7 + uStack_110;
    uVar6 = uStack_110;
    puVar8 = *ppuStack_b8;
    if (uVar5 < uVar1) {
      uStack_e8 = uStack_110;
      uStack_110 = uVar1;
      puStack_f0 = puVar7;
      puStack_c0 = *ppuStack_b8;
      puVar2 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puVar2,uStack_e8,uVar5,uVar1);
      uVar5 = extraout_RCX_00;
      uVar6 = uStack_e8;
      puVar7 = puStack_f0;
      puVar8 = puStack_c0;
      uVar1 = uStack_110;
    }
    uStack_110 = uVar1;
    uStack_100 = uVar5;
    puStack_d0 = puVar2;
    func_0x00465cc0((int)puVar2 + uVar6,puVar8,puVar7);
    iStack_e0 = iStack_e0 + 1;
    if (2 < iStack_e0) break;
    ppuStack_b8 = ppuStack_b8 + 3;
    puVar2 = puStack_d0;
    uVar5 = uStack_100;
  }
  auVar4._8_8_ = uStack_110;
  auVar4._0_8_ = puStack_d0;
  auVar4._16_8_ = uStack_100;
  return auVar4;
}

