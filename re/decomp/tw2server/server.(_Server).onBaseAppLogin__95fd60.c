
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_95fd60(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  undefined4 uVar1;
  uint uVar2;
  undefined8 uVar3;
  int iVar4;
  int iVar5;
  undefined8 extraout_RAX;
  undefined2 *puVar6;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RSI;
  dword dVar7;
  int iVar8;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar9 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined1 auStack_48 [16];
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined1 auStack_28 [16];
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&uStack_80 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  iVar4 = func_0x00af5ec0(puStack0000000000000008,uStack0000000000000020,uStack0000000000000028,
                          uStack0000000000000018);
  if (iVar4 == 0) {
    uVar3 = *puStack0000000000000008;
    auVar9 = func_0x0044eb40(0,&UNK_00cf05e7,0x19,uStack0000000000000020,uStack0000000000000028,
                             &UNK_00cd9ac3,0xc);
    func_0x00530e00(uVar3,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iVar4 + 0x28) = uStack0000000000000018;
  }
  else {
    iVar4 = func_0x00464fc0();
  }
  iVar5 = *(int *)(iVar4 + 0x158);
  uVar2 = *(uint *)(iVar4 + 0x150);
  if ((int)uVar2 < 0) {
    iVar8 = ((uVar2 & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
  }
  else {
    iVar8 = iVar5;
  }
  if (((iVar8 != 0) || ((uVar2 & 0x3fffffff) != 0)) || (*(int *)(iVar4 + 0x138) != 0)) {
    if ((int)uVar2 < 0) {
      iVar8 = ((uVar2 & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
    }
    else {
      iVar8 = iVar5;
    }
    if ((iVar8 == 0) && ((uVar2 & 0x3fffffff) == 0)) {
      auStack_48._8_8_ = 3;
      auStack_48._0_8_ = &UNK_00cd0fd0;
    }
    else {
      auStack_48 = func_0x004aaba0(uVar2,iVar5,*(undefined8 *)(iVar4 + 0x160),&UNK_00cd434e,8);
    }
    func_0x00477c60(*(undefined8 *)(iVar4 + 0x138),10);
    auStack_28 = func_0x00465626();
    puStack_78 = &UNK_00cfdb38;
    uStack_70 = 0x21;
    uStack_68 = uStack0000000000000020;
    uStack_60 = uStack0000000000000028;
    puStack_58 = &UNK_00d0dc9d;
    uStack_50 = 0x2f;
    puStack_38 = &UNK_00cd6fc2;
    uStack_30 = 10;
    puStack_18 = &UNK_00cd36e0;
    uStack_10 = 7;
    uVar3 = *puStack0000000000000008;
    auVar9 = func_0x0044e800(0,&puStack_78,7);
    func_0x00530e00(uVar3,auVar9._0_8_,auVar9._8_8_);
    iVar5 = extraout_RBX;
  }
  *(undefined8 *)(iVar4 + 0x150) = in_XMM15_Qa;
  *(undefined8 *)(iVar4 + 0x158) = in_XMM15_Qb;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iVar4 + 0x160) = 0;
    iVar5 = iVar4;
  }
  else {
    iVar5 = func_0x00464fa0(iVar4,iVar5,0,iVar4 + 0x160);
  }
  *(undefined8 *)(iVar5 + 0x138) = 0;
  *(undefined8 *)(iVar5 + 0x180) = in_XMM15_Qa;
  *(undefined8 *)(iVar5 + 0x188) = in_XMM15_Qb;
  *(undefined8 *)(iVar5 + 0x188) = in_XMM15_Qa;
  *(undefined8 *)(iVar5 + 400) = in_XMM15_Qb;
  *(undefined1 *)(iVar5 + 0x198) = 0;
  func_0x004b31a0();
  *(undefined8 *)(iVar4 + 0x80) = extraout_RAX;
  *(undefined8 *)(iVar4 + 0x88) = extraout_RBX_00;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iVar4 + 0x90) = extraout_RCX;
  }
  else {
    func_0x00464fa0();
  }
  dVar7 = *(sdword *)(iStack0000000000000010 + 0x40) * 0x1010101 ^ 0x52e55202;
  *(dword *)(iVar4 + 0x34) = dVar7;
  *(undefined8 *)(iVar4 + 0x18) = 0xc;
  if (_runtime_writeBarrier == 0) {
    *(undefined **)(iVar4 + 0x10) = &UNK_00cd8b6f;
    iVar4 = iStack0000000000000010;
  }
  else {
    func_0x00464fc0();
    iVar4 = extraout_RSI;
  }
  uVar1 = *(undefined4 *)(iVar4 + 0x40);
  puVar6 = (undefined2 *)func_0x0044af40(&UNK_00c42ea0,0xf,0xf);
  *puVar6 = 0xff00;
  *(undefined4 *)(puVar6 + 1) = 0x9000000;
  *(undefined4 *)(puVar6 + 3) = uVar1;
  *(dword *)(puVar6 + 5) = dVar7;
  *(undefined1 *)(puVar6 + 7) = 0xa5;
  func_0x00515fc0(puStack0000000000000008[0x38],puVar6,0xf,0xf,uStack0000000000000018);
  if (extraout_RBX_01 == 0) {
    uStack_90 = func_0x0040aa80(*(undefined4 *)(iStack0000000000000010 + 0x40));
    puStack_98 = &UNK_00c42e20;
    uStack_80 = func_0x0040aa80(dVar7);
    puStack_88 = &UNK_00c42e20;
    auVar9 = func_0x004cc9c0(&UNK_00d12af4,0x34,&puStack_98,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    func_0x00531180(*puStack0000000000000008,&UNK_00cdb072,0xe,puVar6,0xf,0xf);
    return;
  }
  func_0x00530f60(*puStack0000000000000008,&UNK_00cf1b58,0x1a,extraout_RBX_01,extraout_RCX_00);
  return;
}

