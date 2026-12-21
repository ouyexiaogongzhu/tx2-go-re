
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a7a6e0(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int iVar1;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 extraout_RSI_01;
  undefined8 uVar2;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  char extraout_R8B;
  int extraout_R8;
  int extraout_R8_00;
  undefined8 extraout_R9;
  undefined8 extraout_R10;
  undefined8 extraout_R11;
  undefined8 extraout_R11_00;
  undefined8 extraout_R11_01;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined8 uStack_100;
  int iStack_f8;
  undefined8 uStack_f0;
  int iStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  int iStack_d0;
  undefined8 uStack_c8;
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
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&uStack_100 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iStack_d0 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0)
                              ,*(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_d0 == 0)) {
    uStack_b0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_b8 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d1c8ea,0x40,&puStack_b8,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  func_0x00a793a0(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028);
  uStack_e0 = extraout_R9;
  if (extraout_R8B == '\0') {
    uStack_a0 = func_0x0040ab80(*(undefined8 *)(iStack_d0 + 0x50),*(undefined8 *)(iStack_d0 + 0x58))
    ;
    puStack_a8 = &UNK_00c42c20;
    uStack_90 = func_0x0040ab80(uStack_e0,extraout_R10);
    puStack_98 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d1aff6,0x3e,&puStack_a8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  iStack_f8 = *(int *)(iStack_d0 + 0x2e8);
  uStack_100 = extraout_RDI;
  if (iStack_f8 == 0) {
    uStack_c8 = 0;
    uStack_f0 = 0;
    uVar2 = *(undefined8 *)(iStack_d0 + 0x2e0);
  }
  else {
    uStack_c0 = *(undefined8 *)(iStack_d0 + 0x2e0);
    uStack_c8 = func_0x0044b020(&UNK_00caf5e0,0,0,0,iStack_f8);
    uVar2 = uStack_c0;
    uStack_f0 = extraout_RCX_00;
  }
  func_0x00413960(&UNK_00caf5e0,uStack_c8,iStack_f8,uVar2,iStack_f8);
  func_0x00a79820(*(undefined8 *)(iStack_d0 + 0x2e0),*(undefined8 *)(iStack_d0 + 0x2e8),
                  *(undefined8 *)(iStack_d0 + 0x2f0),extraout_RAX,extraout_RBX,extraout_RCX,
                  uStack_100,extraout_RSI);
  iVar1 = iStack_d0;
  *(undefined8 *)(iStack_d0 + 0x2e8) = extraout_RBX_00;
  *(undefined8 *)(iStack_d0 + 0x2f0) = extraout_RCX_01;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iStack_d0 + 0x2e0) = extraout_RAX_00;
    uVar2 = extraout_RSI_00;
    uStack_d8 = extraout_RDI_00;
    iStack_e8 = extraout_R8;
  }
  else {
    func_0x00464ea0(extraout_RAX_00,extraout_RDI_00,iStack_d0 + 0x2e0,iStack_d0 + 0x2e0);
    uVar2 = extraout_RSI_01;
    uStack_d8 = extraout_RBX_01;
    iStack_e8 = extraout_R8_00;
  }
  if (iStack_e8 == 0) {
    func_0x00465622();
    uStack_80 = func_0x0040ab80(*(undefined8 *)(iVar1 + 0x50),*(undefined8 *)(iVar1 + 0x58));
    puStack_88 = &UNK_00c42c20;
    uStack_70 = func_0x0040ab00(extraout_RAX);
    puStack_78 = &UNK_00c42360;
    uStack_60 = func_0x0040ab00(extraout_RBX);
    puStack_68 = &UNK_00c42360;
    uStack_50 = func_0x0040ab00(extraout_RCX);
    puStack_58 = &UNK_00c42360;
    uStack_40 = func_0x0040ab00(uStack_100);
    puStack_48 = &UNK_00c42360;
    uStack_30 = func_0x0040ab00(extraout_RSI);
    puStack_38 = &UNK_00c42360;
    uStack_20 = func_0x0040ab80(uStack_d8,uVar2);
    puStack_28 = &UNK_00c42c20;
    uStack_10 = func_0x0040ab80(uStack_e0,extraout_R10);
    puStack_18 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d1e119,0x42,&puStack_88,8,8);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  func_0x00465622();
  uStack_80 = func_0x0040ab80(*(undefined8 *)(iVar1 + 0x50),*(undefined8 *)(iVar1 + 0x58));
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040ab00(extraout_RAX);
  puStack_78 = &UNK_00c42360;
  uStack_60 = func_0x0040ab00(extraout_RBX);
  puStack_68 = &UNK_00c42360;
  uStack_50 = func_0x0040ab00(extraout_RCX);
  puStack_58 = &UNK_00c42360;
  uStack_40 = func_0x0040ab00(uStack_100);
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040ab00(extraout_RSI);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab80(uStack_d8,uVar2);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab80(uStack_e0,extraout_R10);
  puStack_18 = &UNK_00c42c20;
  auVar3 = func_0x004cc9c0(&UNK_00d1f4c7,0x44,&puStack_88,8,8);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  auVar3 = func_0x004c3000(&UNK_00cdcba6,0xf);
  if ((auVar3._8_8_ != 1) || (uVar2 = extraout_R11, *auVar3._0_8_ != '0')) {
    func_0x00a7af20(puStack0000000000000008,iStack0000000000000010,iStack_d0,extraout_RAX,
                    extraout_RBX,extraout_RCX,uStack_100,extraout_RSI,iStack_e8);
    uVar2 = extraout_R11_00;
  }
  func_0x009e3760(puStack0000000000000008,iStack0000000000000010,iStack_d0,uStack_c8,iStack_f8,
                  uStack_f0,extraout_RAX,extraout_RBX,uVar2,&UNK_00cd7208,0xb);
  func_0x009e3760(puStack0000000000000008,iStack0000000000000010,iStack_d0,uStack_c8,iStack_f8,
                  uStack_f0,uStack_100,extraout_RSI,extraout_R11_01,&UNK_00cdaf30,0xe);
  if (0 < *(int *)(iStack0000000000000010 + 0xd0)) {
    auVar3 = func_0x007880c0(puStack0000000000000008[1],*(int *)(iStack0000000000000010 + 0xd0),
                             *(undefined8 *)(iStack_d0 + 0x2e0),*(undefined8 *)(iStack_d0 + 0x2e8),
                             *(undefined8 *)(iStack_d0 + 0x2f0));
    if (auVar3._0_8_ != 0) {
      func_0x00530f60(*puStack0000000000000008,&UNK_00cf8c8f,0x1e,auVar3._0_8_,auVar3._8_8_);
    }
  }
  return;
}

