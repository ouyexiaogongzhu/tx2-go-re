
void func_afeee0(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  dword dVar1;
  int iVar2;
  uint uVar3;
  char extraout_CL;
  dword dVar4;
  char extraout_BL;
  uint uVar5;
  uint uVar6;
  uint extraout_RBX;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  int unaff_R14;
  undefined1 auVar7 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined *puStack_f8;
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
  undefined *puStack_a0;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined *puStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined *puStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&puStack_d8 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iVar2 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iVar2 == 0)) {
    uStack_f0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_f8 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d17b14,0x3a,&puStack_f8,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  auVar7 = func_0x00afea80(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028);
  uVar5 = auVar7._8_8_;
  uVar3 = auVar7._0_8_;
  if (extraout_CL == '\0') {
    uStack_e0 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
    puStack_e8 = &UNK_00c42c20;
    uStack_d0 = func_0x0040ab80(extraout_RDI,extraout_RSI);
    puStack_d8 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d161a8,0x38,&puStack_e8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  dVar1 = *(dword *)(iVar2 + 0x31c);
  if (uVar3 < 3) {
    if (auVar7[8] == '\0') {
      dVar4 = dVar1 & ~(1 << (auVar7._0_4_ & 0x1f));
    }
    else {
      dVar4 = dVar1 | 1 << (auVar7._0_4_ & 0x1f);
    }
  }
  else {
    dVar4 = dVar1;
  }
  *(dword *)(iVar2 + 0x31c) = dVar4;
  if (dVar4 == dVar1) {
    uStack_90 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
    puStack_98 = &UNK_00c42c20;
    uStack_80 = func_0x0040ab00(uVar3);
    puStack_88 = &UNK_00c42360;
    puStack_78 = &UNK_00c40d60;
    puStack_70 = &runtime_staticuint64s + (uVar5 & 0xff) * 8;
    uStack_60 = func_0x0040ab80(extraout_RDI,extraout_RSI);
    puStack_68 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d1a0c8,0x3d,&puStack_98,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  uVar6 = uVar5;
  if ((uVar3 == 1) && (auVar7[8] != '\0')) {
    func_0x00a75080(puStack0000000000000008,iStack0000000000000010,iVar2,&UNK_00ce3932,0x12);
    uVar6 = uVar5 & 0xff;
  }
  if ((*(char *)(iVar2 + 0x459) != '\0') && (uVar3 == 0)) {
    *(undefined1 *)(iVar2 + 0x459) = 0;
    *(undefined4 *)(iVar2 + 0x45c) = 0;
    uStack_c0 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58),iVar2,
                                extraout_RDI,extraout_RSI);
    puStack_c8 = &UNK_00c42c20;
    uStack_b0 = func_0x0040ab00(0);
    puStack_b8 = &UNK_00c42360;
    puStack_a8 = &UNK_00c40d60;
    puStack_a0 = &runtime_staticuint64s + (uVar5 & 0xff) * 8;
    auVar7 = func_0x004cc9c0(&UNK_00d409db,0x6d,&puStack_c8,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    uVar6 = extraout_RBX;
  }
  auVar7 = func_0x00afeda0(*(undefined4 *)(iVar2 + 0x31c),uVar6);
  func_0x00465630();
  uStack_50 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
  puStack_58 = &UNK_00c42c20;
  uStack_40 = func_0x0040ab80(auVar7._0_8_,auVar7._8_8_);
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab00(uVar3);
  puStack_38 = &UNK_00c42360;
  puStack_28 = &UNK_00c40d60;
  puStack_20 = &runtime_staticuint64s + (uVar5 & 0xff) * 8;
  uStack_10 = func_0x0040ab80(extraout_RDI,extraout_RSI);
  puStack_18 = &UNK_00c42c20;
  auVar7 = func_0x004cc9c0(&UNK_00d0b601,0x2d,&puStack_58,5,5);
  func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
  func_0x00aff540(puStack0000000000000008,iStack0000000000000010,iVar2,&UNK_00cd7fde,0xb);
  return;
}


INFO  REPORT: Save succeeded for processed file: /tw2server.exe (HeadlessAnalyzer)  