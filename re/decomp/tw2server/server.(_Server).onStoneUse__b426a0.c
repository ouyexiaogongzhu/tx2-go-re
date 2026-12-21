
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b426a0(undefined8 *param_1,int param_2,undefined8 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  int unaff_R14;
  undefined1 auVar4 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack_210;
  undefined4 uStack_208;
  undefined4 uStack_204;
  undefined4 uStack_200;
  undefined4 uStack_1fc;
  undefined4 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined *puStack_178;
  undefined8 uStack_170;
  undefined *puStack_168;
  undefined8 uStack_160;
  int iStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined4 uStack_130;
  undefined8 uStack_128;
  undefined4 uStack_120;
  undefined4 uStack_11c;
  undefined4 uStack_118;
  undefined4 uStack_114;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined *puStack_c8;
  undefined *puStack_c0;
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
  iStack0000000000000010 = param_2;
  while (&uStack_190 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uVar1 = func_0x0082a2e0(param_3);
  uStack_150 = CONCAT44(uStack_204,uStack_208);
  uStack_148 = CONCAT44(uStack_1fc,uStack_200);
  iStack_158 = iStack_210;
  uStack_130 = uStack_1e8;
  uStack_128 = uStack_1e0;
  uStack_d8 = (undefined4)uStack_1d8;
  uStack_d4 = (undefined4)((uint)uStack_1d8 >> 0x20);
  uStack_d0 = (undefined4)uStack_1d0;
  uStack_cc = (undefined4)((uint)uStack_1d0 >> 0x20);
  uStack_120 = uStack_d8;
  uStack_11c = uStack_d4;
  uStack_118 = uStack_d0;
  uStack_114 = uStack_cc;
  if (extraout_BL == '\0') {
    uStack_170 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_178 = &UNK_00c42c20;
    uStack_160 = func_0x0040ab00(param_3);
    puStack_168 = &UNK_00c42360;
    auVar4 = func_0x004cc9c0(&UNK_00d1f5d7,0x44,&puStack_178,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  iVar2 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if ((iVar2 == 0) || (iVar2 = *(int *)(iVar2 + 0x110), iVar2 == 0)) {
    uVar3 = 0;
    uStack_188 = 0;
  }
  else {
    uStack_188 = *(undefined8 *)(iVar2 + 8);
    uVar3 = *(undefined8 *)(iVar2 + 0x10);
  }
  auVar4 = func_0x00af9d60();
  uStack_180 = auVar4._0_8_;
  func_0x00465626();
  uStack_70 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                              *(undefined8 *)(iStack0000000000000010 + 200));
  puStack_78 = &UNK_00c42c20;
  uStack_60 = func_0x0040ab80(uStack_150,uStack_148);
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040ab00(iStack_158);
  puStack_58 = &UNK_00c42360;
  uStack_40 = func_0x0040aa80(uVar1);
  puStack_48 = &UNK_00c42e20;
  uStack_30 = func_0x0040ab80(uStack_180,auVar4._8_8_);
  puStack_38 = &UNK_00c42c20;
  uStack_20 = func_0x0040aa80(param_4);
  puStack_28 = &UNK_00c423e0;
  uStack_10 = func_0x0040ab80(uStack_188,uVar3);
  puStack_18 = &UNK_00c42c20;
  auVar4 = func_0x004cc9c0(&UNK_00d35e67,0x5d,&puStack_78,7,7);
  func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
  if (DAT_019d87e8 == '\0') {
    return;
  }
  func_0x00818b60(uStack_130,uStack_128,CONCAT44(uStack_11c,uStack_120),iStack_158 + 0x200000,0,0,
                  uStack_188,uVar3,0,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX,extraout_RBX,extraout_RCX,
                  iStack0000000000000010);
  uStack_190 = extraout_RAX_00;
  auVar4 = func_0x00af9d60();
  uStack_180 = auVar4._0_8_;
  func_0x00465630();
  puStack_c8 = &UNK_00c42ea0;
  puStack_c0 = &runtime_staticuint64s + (uint)tx2_internal_config_StoneCMQueryMsgID * 8;
  uStack_b0 = func_0x0040ab00(_tx2_internal_config_StoneCMQuerySubIdx);
  puStack_b8 = &UNK_00c42360;
  uStack_a0 = func_0x0040aa80(iStack_158 + 0x200000);
  puStack_a8 = &UNK_00c423e0;
  uStack_90 = func_0x0040ab80(uStack_188,uVar3);
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040ab80(uStack_180,auVar4._8_8_);
  puStack_88 = &UNK_00c42c20;
  auVar4 = func_0x004cc9c0(&UNK_00d38539,0x60,&puStack_c8,5,5);
  func_0x0096a500(puStack0000000000000008,uStack_190,extraout_RBX_00,extraout_RCX_00,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar4._0_8_,auVar4._8_8_,0);
  return;
}

