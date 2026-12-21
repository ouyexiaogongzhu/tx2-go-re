
/* WARNING: Removing unreachable block (ram,0x00806a62) */

void func_8069c0(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined2 param_4,
                undefined4 param_5,undefined1 param_6,undefined8 param_7,undefined8 param_8)

{
  undefined4 *extraout_RAX;
  undefined4 *extraout_RAX_00;
  undefined4 *puVar1;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint uVar2;
  int extraout_RBX;
  int extraout_RBX_00;
  uint uVar3;
  int extraout_RDI;
  int extraout_RDI_00;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 uStack0000000000000018;
  undefined1 uStack_82;
  undefined1 uStack_81;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  int iStack_70;
  int iStack_68;
  uint uStack_60;
  uint uStack_58;
  uint uStack_50;
  undefined1 auStack_48 [2];
  undefined4 uStack_46;
  undefined1 uStack_42;
  undefined1 uStack_41;
  undefined1 uStack_40;
  undefined1 uStack_3f;
  undefined1 auStack_3e [6];
  undefined2 uStack_38;
  undefined6 uStack_36;
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined4 *puStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uStack0000000000000018 = param_6;
  while (auStack_48 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_38 = (undefined2)in_XMM15_Qb;
  uStack_36 = (undefined6)((uint)in_XMM15_Qb >> 0x10);
  uStack_41 = (undefined1)param_4;
  uStack_40 = (undefined1)((ushort)param_4 >> 8);
  uStack_60 = 0xb;
  puStack_20 = &uStack_46;
  uStack_58 = 0x16;
  uStack_3f = (undefined1)param_5;
  auStack_3e._3_3_ = SUB83((uint)in_XMM15_Qa >> 0x28,0);
  auStack_3e._0_3_ = SUB43((dword)param_5 >> 8,0);
  uStack_7c = 0x2e290280;
  uStack_78 = param_5;
  uStack_74 = param_1;
  uStack_46 = param_2;
  uStack_42 = param_3;
  uStack_18 = param_7;
  uStack_10 = param_8;
  auVar4 = func_0x007eeda0(&uStack_7c,4,4);
  if (extraout_RDI != 0) {
    uStack_81 = 0;
    auVar4._8_8_ = 1;
    auVar4._0_8_ = &uStack_81;
  }
  iStack_68 = auVar4._8_8_;
  uStack_50 = iStack_68 + 0xb;
  if (uStack_58 < uStack_50) {
    uStack_28 = auVar4._0_8_;
    puStack_20 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puStack_20,uStack_60);
    auVar4._8_8_ = iStack_68;
    auVar4._0_8_ = uStack_28;
    uStack_58 = extraout_RCX;
  }
  iStack_68 = auVar4._8_8_;
  func_0x00465cc0((int)puStack_20 + 0xb,auVar4._0_8_,iStack_68);
  uVar3 = iStack_68 + 0xc;
  if (uStack_58 < uVar3) {
    func_0x0044b020(&UNK_00c42ea0,puStack_20,uStack_50,uStack_58,uVar3);
    uVar3 = extraout_RBX + 1;
    puStack_20 = extraout_RAX;
    uStack_58 = extraout_RCX_00;
  }
  *(undefined1 *)(iStack_68 + 0xb + (int)puStack_20) = uStack0000000000000018;
  uStack_80 = 0x2e290280;
  uStack_60 = uVar3;
  auVar5 = func_0x007eeda0(&uStack_80,4,4);
  if (extraout_RDI_00 != 0) {
    uStack_82 = 0;
    auVar5._8_8_ = 1;
    auVar5._0_8_ = &uStack_82;
  }
  iStack_70 = auVar5._8_8_;
  uStack_50 = iStack_70 + uStack_60;
  if (uStack_58 < uStack_50) {
    uStack_30 = auVar5._0_8_;
    puStack_20 = (undefined4 *)func_0x0044b020(&UNK_00c42ea0,puStack_20);
    auVar5._8_8_ = iStack_70;
    auVar5._0_8_ = uStack_30;
    uStack_58 = extraout_RCX_01;
  }
  iStack_70 = auVar5._8_8_;
  func_0x00465cc0((int)puStack_20 + uStack_60,auVar5._0_8_,iStack_70);
  uVar3 = iStack_70 + uStack_60 + 1;
  if (uStack_58 < uVar3) {
    func_0x0044b020(&UNK_00c42ea0,puStack_20,uStack_50);
    uVar3 = extraout_RBX_00 + 1;
    puVar1 = extraout_RAX_00;
    uVar2 = extraout_RCX_02;
  }
  else {
    puVar1 = puStack_20;
    uVar2 = uStack_58;
  }
  *(undefined1 *)((int)puVar1 + uStack_50) = 0;
  func_803a60(0xffffff83,uStack_74,puVar1,uVar3,uVar2,uStack_18,uStack_10);
  return;
}

