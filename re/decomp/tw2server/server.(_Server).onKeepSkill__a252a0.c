
void func_a252a0(undefined8 *param_1,int param_2,ushort *param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined8 extraout_RCX;
  int iVar3;
  char extraout_BL;
  undefined8 extraout_RBX;
  uint uVar4;
  undefined1 extraout_SIL;
  int iVar5;
  undefined8 extraout_RDI;
  uint uVar6;
  undefined8 extraout_R8;
  undefined8 extraout_R9;
  int unaff_R14;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined8 *puStack0000000000000008;
  ushort *puStack0000000000000018;
  undefined *puStack_240;
  undefined8 uStack_238;
  undefined *puStack_230;
  undefined8 uStack_228;
  undefined *puStack_220;
  undefined8 uStack_218;
  undefined *puStack_210;
  undefined8 uStack_208;
  undefined *puStack_200;
  undefined8 uStack_1f8;
  undefined *puStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined4 uStack_1b8;
  undefined4 uStack_1b4;
  undefined4 uStack_1b0;
  undefined4 uStack_1ac;
  char cStack_1a8;
  undefined7 uStack_1a7;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined1 uStack_188;
  undefined7 uStack_187;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined *puStack_170;
  undefined8 uStack_168;
  undefined *puStack_160;
  undefined *puStack_158;
  undefined *puStack_150;
  undefined8 uStack_148;
  undefined *puStack_140;
  undefined *puStack_138;
  undefined *puStack_130;
  undefined8 uStack_128;
  undefined *puStack_120;
  undefined8 uStack_118;
  undefined *puStack_110;
  undefined8 uStack_108;
  undefined *puStack_100;
  undefined8 uStack_f8;
  undefined *puStack_f0;
  undefined8 uStack_e8;
  undefined *puStack_e0;
  undefined8 uStack_d8;
  uint auStack_d0 [25];
  
  puStack0000000000000008 = param_1;
  puStack0000000000000018 = param_3;
  while (&uStack_228 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 == 0) {
    return;
  }
  if (param_4 < 3) {
    uStack_168 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_170 = &UNK_00c42c20;
    puStack_160 = &UNK_00c42360;
    puStack_158 = &UNK_0100fda8;
    uStack_148 = func_0x0040ab00(param_4);
    puStack_150 = &UNK_00c42360;
    puStack_140 = &UNK_00c42360;
    puStack_138 = &UNK_0100fbe8;
    auVar7 = func_0x004cc9c0(&UNK_00d516f7,0x95,&puStack_170,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  uVar1 = (undefined1)puStack0000000000000018[1];
  uVar6 = (uint)*puStack0000000000000018;
  iVar2 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(param_2 + 0xc0),
                          *(undefined8 *)(param_2 + 200));
  if ((extraout_BL == '\0') || (iVar2 == 0)) {
    uStack_208 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_210 = &UNK_00c42c20;
    uStack_1f8 = func_0x0040ab00(uVar6);
    puStack_200 = &UNK_00c42360;
    uStack_1e8 = func_0x0040ab00(uVar1);
    puStack_1f0 = &UNK_00c42360;
    auVar7 = func_0x004cc9c0(&UNK_00d46af5,0x78,&puStack_210,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  for (iVar3 = 0;
      (iVar3 < *(int *)(iVar2 + 0x328) && (*(uint *)(*(int *)(iVar2 + 800) + iVar3 * 8) != uVar6));
      iVar3 = iVar3 + 1) {
  }
  cStack_1a8 = func_0x00a24120(iVar2 + 0x340,
                               CONCAT71((int7)((uint)iVar3 >> 8),iVar3 < *(int *)(iVar2 + 0x328)),
                               uVar6,uVar1,*(undefined8 *)(iVar2 + 0x2d0));
  uStack_1e0 = CONCAT71(uStack_1a7,cStack_1a8);
  uStack_1c0 = CONCAT71(uStack_187,extraout_SIL);
  uStack_180._0_4_ = (undefined4)extraout_R8;
  uStack_180._4_4_ = (undefined4)((uint)extraout_R8 >> 0x20);
  uStack_178._0_4_ = (undefined4)extraout_R9;
  uStack_178._4_4_ = (undefined4)((uint)extraout_R9 >> 0x20);
  uStack_1b8 = (undefined4)uStack_180;
  uStack_1b4 = uStack_180._4_4_;
  uStack_1b0 = (undefined4)uStack_178;
  uStack_1ac = uStack_178._4_4_;
  uStack_1d8 = extraout_RBX;
  uStack_1d0 = extraout_RCX;
  uStack_1c8 = extraout_RDI;
  uStack_1a0 = extraout_RBX;
  uStack_198 = extraout_RCX;
  uStack_190 = extraout_RDI;
  uStack_188 = extraout_SIL;
  uStack_180 = extraout_R8;
  uStack_178 = extraout_R9;
  if (cStack_1a8 == '\0') {
    func_0x0046562b();
    uStack_128 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
    puStack_130 = &UNK_00c42c20;
    uStack_118 = func_0x0040ab00(*(undefined8 *)(iVar2 + 0x18));
    puStack_120 = &UNK_00c42360;
    uStack_108 = func_0x0040ac20(*(undefined8 *)(iVar2 + 800),*(undefined8 *)(iVar2 + 0x328),
                                 *(undefined8 *)(iVar2 + 0x330));
    puStack_110 = &UNK_00c3d4c0;
    uStack_f8 = func_0x0040ab00(uVar6);
    puStack_100 = &UNK_00c42360;
    uStack_e8 = func_0x0040ab00(uVar1);
    puStack_f0 = &UNK_00c42360;
    uStack_d8 = func_0x0040ab80(CONCAT44(uStack_1b4,uStack_1b8),CONCAT44(uStack_1ac,uStack_1b0));
    puStack_e0 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d20d5f,0x46,&puStack_130,6,6);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    auVar7 = func_0x0044eaa0(0,&UNK_00cf944b,0x1e,CONCAT44(uStack_1b4,uStack_1b8),
                             CONCAT44(uStack_1ac,uStack_1b0));
    func_0x00ae7be0(puStack0000000000000008,param_2,iVar2,auVar7._0_8_,auVar7._8_8_,&UNK_00cef5ac,
                    0x18);
    return;
  }
  uStack_238 = func_0x0040ab00(uVar6);
  puStack_240 = &UNK_00c42360;
  auVar7 = func_0x004cc9c0(&UNK_00cd0742,2,&puStack_240,1,1);
  auVar7 = func_0x0044eaa0(0,&UNK_00cdad4b,0xd,auVar7._0_8_,auVar7._8_8_);
  func_0x00b05140(puStack0000000000000008,param_2,iVar2,auVar7._0_8_,auVar7._8_8_);
  uStack_208 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
  puStack_210 = &UNK_00c42c20;
  uStack_1f8 = func_0x0040ab00(*(undefined8 *)(iVar2 + 0x18));
  puStack_200 = &UNK_00c42360;
  uStack_1e8 = func_0x0040ab80(CONCAT44(uStack_1b4,uStack_1b8),CONCAT44(uStack_1ac,uStack_1b0));
  puStack_1f0 = &UNK_00c42c20;
  auVar7 = func_0x004cc9c0(&UNK_00cff004,0x22,&puStack_210,3,3);
  func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
  auVar7 = func_0x00a24020(uStack_1d8);
  auVar7 = func_0x0044eaa0(0,&UNK_00cd99a3,0xc,auVar7._0_8_,auVar7._8_8_);
  func_0x00b048e0(puStack0000000000000008,param_2,iVar2,uVar6,auVar7._0_8_,auVar7._8_8_);
  auStack_d0[0] = *(uint *)(iVar2 + 0x340);
  func_0x00465938();
  uVar4 = 0;
  for (iVar3 = 0; iVar3 < 6; iVar3 = iVar3 + 1) {
    for (iVar5 = 0; iVar5 < 2; iVar5 = iVar5 + 1) {
      if ((auStack_d0[iVar3 * 4 + iVar5 * 2] == uVar6) &&
         ((int)uVar4 < (int)auStack_d0[iVar3 * 4 + iVar5 * 2 + 1])) {
        uVar4 = auStack_d0[iVar3 * 4 + iVar5 * 2 + 1];
      }
    }
  }
  uStack_228 = func_0x0040ab00();
  puStack_230 = &UNK_00c42360;
  uStack_218 = func_0x0040ab00(uVar4);
  puStack_220 = &UNK_00c42360;
  auVar7 = func_0x004cc9c0(&UNK_00d58bb4,0xaf,&puStack_230,2,2);
  func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
  auVar7 = func_0x0081e320(uVar6);
  auVar8 = func_0x00a24020(uStack_1d8);
  uStack_228 = func_0x0040ab80(auVar7._0_8_,auVar7._8_8_);
  puStack_230 = &UNK_00c42c20;
  uStack_218 = func_0x0040ab80(auVar8._0_8_,auVar8._8_8_);
  puStack_220 = &UNK_00c42c20;
  auVar7 = func_0x004cc9c0(&UNK_00cf182a,0x19,&puStack_230,2,2);
  func_0x00ae7be0(puStack0000000000000008,param_2,iVar2,auVar7._0_8_,auVar7._8_8_,&UNK_00cef594,0x18
                 );
  return;
}

