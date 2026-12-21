
void func_a7b3e0(undefined8 *param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  uint uVar2;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000018;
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
  while (&puStack_18 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 == 0) {
    return;
  }
  if (param_4 < 5) {
    uStack_50 = func_0x0040ab00(param_4);
    puStack_58 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00d26421,0x4c,&puStack_58,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  uVar2 = (uint)*(byte *)(iStack0000000000000018 + 4);
  iVar1 = iStack0000000000000018 + (uint)((dword)(-(param_5 + -5) >> 0x3f) & 5);
  param_4 = param_4 + -5;
  if (uVar2 < 0x7f) {
    if (0x79 < uVar2) {
      if (uVar2 < 0x7c) {
        if (uVar2 == 0x7a) {
          func_a2ab60();
          return;
        }
        func_a304a0();
        return;
      }
      if (uVar2 == 0x7c) {
        func_0x00b45d00();
        return;
      }
      if (uVar2 == 0x7d) {
        func_a1b940();
        return;
      }
      func_0x00b45500();
      return;
    }
    if (uVar2 < 0x76) {
      if (uVar2 < 0x17) {
        func_0x00b4bfa0(puStack0000000000000008,param_2,uVar2,iVar1,param_4);
        return;
      }
      if (0x69 < uVar2) {
        func_0x00b54060(puStack0000000000000008,param_2,uVar2,iVar1,param_4);
        return;
      }
    }
    else {
      if (uVar2 == 0x78) {
        func_0x00aff8c0();
        return;
      }
      if (uVar2 == 0x79) {
        func_0x00aff9c0();
        return;
      }
    }
  }
  else if (uVar2 < 0x86) {
    if (uVar2 < 0x82) {
      if (uVar2 == 0x80) {
        func_0x00b1fce0();
        return;
      }
      if (uVar2 == 0x81) {
        func_0x00ae72e0();
        return;
      }
    }
    else {
      if (uVar2 == 0x82) {
        func_0x00a80620();
        return;
      }
      if (uVar2 == 0x83) {
        func_0x00a7bec0();
        return;
      }
      if (uVar2 == 0x85) {
        func_a76ae0();
        return;
      }
    }
  }
  else if (uVar2 < 0x89) {
    if (uVar2 == 0x86) {
      func_a252a0();
      return;
    }
    if (uVar2 == 0x88) {
      func_a610e0();
      return;
    }
  }
  else {
    if (uVar2 == 0x89) {
      func_a5f720();
      return;
    }
    if (uVar2 == 0x8a) {
      func_a61c00();
      return;
    }
    if (uVar2 == 0x8b) {
      func_a5f020();
      return;
    }
  }
  uStack_40 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab00(uVar2);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(uVar2 + 0x3d);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab00(param_4);
  puStack_18 = &UNK_00c42360;
  auVar3 = func_0x004cc9c0(&UNK_00d44c15,0x74,&puStack_48,4,4);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  return;
}

