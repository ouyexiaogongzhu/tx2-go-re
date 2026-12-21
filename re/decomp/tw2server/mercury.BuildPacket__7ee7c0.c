
undefined1  [16] func_7ee7c0(byte param_1,undefined8 *param_2,int param_3)

{
  byte *pbVar1;
  byte *extraout_RAX;
  byte *extraout_RAX_00;
  byte *extraout_RAX_01;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint extraout_RCX_04;
  uint uVar2;
  uint extraout_RCX_05;
  int iVar3;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  uint uVar4;
  int iVar5;
  int extraout_RSI;
  uint uVar6;
  int extraout_RDI;
  byte bVar7;
  uint uVar8;
  undefined8 uVar9;
  int unaff_R14;
  undefined1 auVar10 [16];
  undefined1 *in_stack_00000008;
  int in_stack_00000010;
  undefined4 in_stack_00000020;
  undefined8 in_stack_00000028;
  int in_stack_00000030;
  undefined8 *puStack0000000000000040;
  undefined1 auStack_d4 [3];
  byte bStack_d1;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  int iStack_c8;
  uint uStack_c0;
  uint uStack_b8;
  undefined8 uStack_b0;
  int iStack_a8;
  uint uStack_a0;
  uint uStack_98;
  uint uStack_90;
  uint uStack_88;
  uint uStack_80;
  uint uStack_78;
  uint uStack_70;
  int iStack_68;
  byte *pbStack_60;
  undefined1 *puStack_58;
  undefined8 uStack_50;
  undefined8 *puStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined8 uStack_30;
  uint uStack_28;
  undefined8 uStack_20;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  puStack0000000000000040 = param_2;
  while (&uStack_98 <= *(uint **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if ((param_1 & 2) != 0) {
    func_0x004c9b40(&UNK_00ce0aba,0x11,0,0,0);
    return ZEXT816(0);
  }
  iStack_c8 = in_stack_00000030;
  pbVar1 = (byte *)func_0x0044af40(&UNK_00c42ea0,0,0x40);
  *pbVar1 = param_1;
  iVar5 = iStack_c8;
  if (iStack_c8 == 0) {
    iVar5 = 2;
  }
  if (param_3 == 0) {
    uVar2 = 0x40;
    uVar4 = 1;
  }
  else {
    iVar3 = 0;
    uStack_c0 = 1;
    puStack_48 = puStack0000000000000040;
    uVar4 = 0x40;
    iStack_c8 = iVar5;
    while( true ) {
      uStack_40 = *puStack_48;
      uStack_38 = puStack_48[1];
      uStack_30 = puStack_48[2];
      uStack_28 = puStack_48[3];
      uStack_20 = puStack_48[4];
      uStack_18 = *(undefined4 *)(puStack_48 + 5);
      uStack_14 = *(undefined4 *)((int)puStack_48 + 0x2c);
      uStack_10 = *(undefined4 *)(puStack_48 + 6);
      uStack_c = *(undefined4 *)((int)puStack_48 + 0x34);
      uVar2 = uStack_c0 + 1;
      bVar7 = (byte)uStack_40;
      iStack_68 = iVar3;
      if (uVar4 < uVar2) {
        bStack_d1 = (byte)uStack_40;
        func_0x0044b020(&UNK_00c42ea0,pbVar1,uStack_c0,uVar4,uVar2);
        uVar2 = extraout_RBX + 1;
        pbVar1 = extraout_RAX;
        uVar4 = extraout_RCX;
        bVar7 = bStack_d1;
      }
      pbVar1[uStack_c0] = bVar7;
      uStack_c0 = uVar2;
      if (iStack_c8 == 2) {
        uVar6 = uVar2 + 2;
        uVar8 = uStack_28;
        if (uVar4 < uVar6) {
          uStack_70 = uStack_28;
          func_0x0044b020(&UNK_00c42ea0,pbVar1,uVar2,uVar4,uVar6);
          uVar6 = extraout_RBX_00 + 2;
          pbVar1 = extraout_RAX_00;
          uVar4 = extraout_RCX_00;
          uVar8 = uStack_70;
        }
        pbVar1[uStack_c0] = (byte)(uVar8 >> 8);
        pbVar1[uStack_c0 + 1] = (byte)uVar8;
      }
      else {
        uVar6 = uVar2 + 4;
        uVar8 = uStack_28;
        if (uVar4 < uVar6) {
          uStack_70 = uStack_28;
          func_0x0044b020(&UNK_00c42ea0,pbVar1,uVar2,uVar4,uVar6);
          uVar6 = extraout_RBX_01 + 4;
          pbVar1 = extraout_RAX_01;
          uVar4 = extraout_RCX_01;
          uVar8 = uStack_70;
        }
        pbVar1[uStack_c0] = (byte)(uVar8 >> 0x18);
        pbVar1[uStack_c0 + 1] = (byte)(uVar8 >> 0x10);
        pbVar1[uStack_c0 + 2] = (byte)(uVar8 >> 8);
        pbVar1[uStack_c0 + 3] = (byte)uVar8;
      }
      uStack_c0 = uVar6 + uStack_28;
      iVar5 = iStack_c8;
      iVar3 = param_3;
      uVar2 = uStack_28;
      uVar9 = uStack_30;
      if (uVar4 < uStack_c0) {
        uStack_78 = uStack_28;
        uStack_50 = uStack_30;
        uStack_70 = uVar6;
        pbVar1 = (byte *)func_0x0044b020(&UNK_00c42ea0,pbVar1,uVar6,uVar4,uStack_c0);
        iVar5 = extraout_RSI;
        iVar3 = extraout_RDI;
        uVar6 = uStack_70;
        uVar4 = extraout_RCX_02;
        uVar2 = uStack_78;
        uVar9 = uStack_50;
      }
      uStack_b8 = uVar4;
      pbStack_60 = pbVar1;
      func_0x00465cc0(pbVar1 + uVar6,uVar9,uVar2,iVar3,iVar5);
      iVar3 = iStack_68 + 1;
      pbVar1 = pbStack_60;
      if (param_3 <= iVar3) break;
      puStack_48 = puStack_48 + 7;
      uVar4 = uStack_b8;
    }
    uVar2 = uStack_b8;
    uVar4 = uStack_c0;
  }
  if ((param_1 & 0x40) != 0) {
    uStack_b0 = in_stack_00000028;
    uVar6 = uVar4 + 8;
    if (uVar2 < uVar6) {
      uStack_88 = uVar6;
      uStack_80 = uVar4;
      pbVar1 = (byte *)func_0x0044b020(&UNK_00c42ea0,pbVar1,uVar4,uVar2);
      uVar2 = extraout_RCX_03;
      uVar4 = uStack_80;
      uVar6 = uStack_88;
    }
    *(undefined8 *)(pbVar1 + uVar4) = uStack_b0;
    uVar4 = uVar6;
  }
  if ((param_1 & 0x80) != 0) {
    uStack_cc = in_stack_00000020;
    uVar6 = uVar4 + 4;
    if (uVar2 < uVar6) {
      uStack_98 = uVar6;
      uStack_90 = uVar4;
      pbVar1 = (byte *)func_0x0044b020(&UNK_00c42ea0,pbVar1,uVar4,uVar2,uVar6);
      uVar2 = extraout_RCX_04;
      uVar4 = uStack_90;
      uVar6 = uStack_98;
    }
    *(undefined4 *)(pbVar1 + uVar4) = uStack_cc;
    uVar4 = uVar6;
  }
  if ((param_1 & 4) != 0) {
    if (in_stack_00000008 == (undefined1 *)0x0) {
      in_stack_00000010 = 0;
      in_stack_00000008 = auStack_d4;
    }
    iStack_a8 = in_stack_00000010;
    puStack_58 = in_stack_00000008;
    uStack_c0 = uVar4;
    for (iVar5 = 0; iVar5 < in_stack_00000010; iVar5 = iVar5 + 1) {
      uStack_d0 = *(undefined4 *)(in_stack_00000008 + iVar5 * 4);
      uVar4 = uStack_c0 + 4;
      if (uVar2 < uVar4) {
        uStack_a0 = uVar4;
        iStack_68 = iVar5;
        pbVar1 = (byte *)func_0x0044b020(&UNK_00c42ea0,pbVar1,uStack_c0,uVar2);
        uVar2 = extraout_RCX_05;
        in_stack_00000008 = puStack_58;
        iVar5 = iStack_68;
        uVar4 = uStack_a0;
        in_stack_00000010 = iStack_a8;
      }
      *(undefined4 *)(pbVar1 + uStack_c0) = uStack_d0;
      uStack_c0 = uVar4;
    }
    uVar4 = uStack_c0 + 1;
    if (uVar2 < uVar4) {
      auVar10 = func_0x0044b020(&UNK_00c42ea0,pbVar1,uStack_c0,uVar2);
      pbVar1 = auVar10._0_8_;
      uVar4 = auVar10._8_8_ + 1;
      in_stack_00000010 = iStack_a8;
    }
    pbVar1[uStack_c0] = (byte)in_stack_00000010;
  }
  auVar10._8_8_ = uVar4;
  auVar10._0_8_ = pbVar1;
  return auVar10;
}

