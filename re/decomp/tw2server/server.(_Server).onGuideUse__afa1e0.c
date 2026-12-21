
void func_afa1e0(undefined8 *param_1,int param_2,int param_3,undefined4 param_4)

{
  int *piVar1;
  int iVar2;
  sdword *psVar3;
  int unaff_R14;
  undefined1 auVar4 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  undefined1 auStack_110 [24];
  int iStack_f8;
  int iStack_f0;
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
  while (&puStack_d8 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_0x00a58620(puStack0000000000000008,&UNK_00cd5db9,9,iStack0000000000000010,
                  iStack0000000000000018 + 0x210000,param_4);
  auVar4 = func_0x00afa140(iStack0000000000000018);
  iStack_f8 = auVar4._8_8_;
  iStack_f0 = auVar4._0_8_;
  if (iStack_f0 == 0) {
    uStack_e0 = func_0x0040ab00(iStack0000000000000018);
    puStack_e8 = &UNK_00c42360;
    uStack_d0 = func_0x0040aa80(param_4);
    puStack_d8 = &UNK_00c423e0;
    uStack_c0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_c8 = &UNK_00c42c20;
    auVar4 = func_0x004cc9c0(&UNK_00d266cd,0x4c,&puStack_e8,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  func_0x00465cc0(auStack_110,iStack_f0 + 0xe8,0x18);
  func_0x00a540a0(puStack0000000000000008,iStack0000000000000010,param_4,&UNK_00cddf56,0xf);
  piVar1 = *(int **)(iStack_f0 + 0x90);
  iVar2 = *(int *)(iStack_f0 + 0x98);
  if ((((iVar2 == 0xb) && (*piVar1 == 0x73614d6c6c696b53)) && ((short)piVar1[1] == 0x6574)) &&
     (*(char *)((int)piVar1 + 10) == 'r')) {
    func_0x00b14c20(puStack0000000000000008,iStack0000000000000010,iStack_f0,param_4);
    return;
  }
  if (((iVar2 == 6) && ((sdword)*piVar1 == 0x746e654d)) && (*(short *)((int)piVar1 + 4) == 0x726f))
  {
    func_a31d80(puStack0000000000000008,iStack0000000000000010,iStack_f0,param_4);
    return;
  }
  if (((*(int *)(iStack_f0 + 0x10) == 9) && (**(int **)(iStack_f0 + 8) == -0x441b7e7f165f431c)) &&
     ((char)(*(int **)(iStack_f0 + 8))[1] == -0x67)) {
    psVar3 = *(sdword **)(iStack_f0 + 0x40);
    if (((*(int *)(iStack_f0 + 0x48) == 6) &&
        (((*psVar3 == -0x1968731b && ((short)psVar3[1] == -0x686a)) ||
         ((*psVar3 == -0x1968721b && ((short)psVar3[1] == -0x686a)))))) ||
       (((*(int *)(iStack_f0 + 0x48) == 6 && (*psVar3 == -0x19555b1b)) &&
        ((short)psVar3[1] == -0x686a)))) {
      func_a55320(puStack0000000000000008,iStack0000000000000010,iStack_f0,param_4);
      return;
    }
  }
  if (iStack_f8 != 0) {
    func_0x00afa820(puStack0000000000000008,iStack0000000000000010,iStack_f0,iStack_f8,param_4);
    return;
  }
  if (((iVar2 == 0xc) && (*piVar1 == 0x72546d6574737953)) && ((sdword)piVar1[1] == 0x72656461)) {
    func_0x0046562b();
    uStack_60 = func_0x0040ab00(iStack0000000000000018);
    puStack_68 = &UNK_00c42360;
    uStack_50 = func_0x0040ab80(*(undefined8 *)(iStack_f0 + 0x40),*(undefined8 *)(iStack_f0 + 0x48))
    ;
    puStack_58 = &UNK_00c42c20;
    uStack_40 = func_0x0040ab80(*(undefined8 *)(iStack_f0 + 0x90),*(undefined8 *)(iStack_f0 + 0x98))
    ;
    puStack_48 = &UNK_00c42c20;
    uStack_30 = func_0x0040ab80(*(undefined8 *)(iStack_f0 + 8),*(undefined8 *)(iStack_f0 + 0x10));
    puStack_38 = &UNK_00c42c20;
    uStack_20 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_28 = &UNK_00c42c20;
    uStack_10 = func_0x0040aa80(param_4);
    puStack_18 = &UNK_00c423e0;
    auVar4 = func_0x004cc9c0(&UNK_00d62829,0xf7,&puStack_68,6,6);
    func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
    return;
  }
  func_0x00465630();
  uStack_b0 = func_0x0040ab00(iStack0000000000000018);
  puStack_b8 = &UNK_00c42360;
  uStack_a0 = func_0x0040ab80(*(undefined8 *)(iStack_f0 + 0x40),*(undefined8 *)(iStack_f0 + 0x48));
  puStack_a8 = &UNK_00c42c20;
  uStack_90 = func_0x0040ab80(*(undefined8 *)(iStack_f0 + 0x90),*(undefined8 *)(iStack_f0 + 0x98));
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040ab80(*(undefined8 *)(iStack_f0 + 8),*(undefined8 *)(iStack_f0 + 0x10));
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                              *(undefined8 *)(iStack0000000000000010 + 200));
  puStack_78 = &UNK_00c42c20;
  auVar4 = func_0x004cc9c0(&UNK_00d4a05d,0x7f,&puStack_b8,5,5);
  func_0x00530e00(*puStack0000000000000008,auVar4._0_8_,auVar4._8_8_);
  return;
}

