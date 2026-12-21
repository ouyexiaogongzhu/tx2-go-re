
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_afc540(undefined8 *param_1,int param_2,undefined8 param_3,undefined4 param_4,int param_5,
                int param_6,undefined8 param_7)

{
  bool bVar1;
  int iVar2;
  undefined8 extraout_RAX;
  int extraout_RAX_00;
  undefined8 extraout_RCX;
  undefined8 *extraout_RCX_00;
  int extraout_RCX_01;
  uint uVar3;
  int iVar4;
  char extraout_BL;
  undefined8 extraout_RBX;
  int *piVar5;
  int extraout_RBX_00;
  int extraout_RSI;
  int extraout_RSI_00;
  int iVar6;
  undefined8 *extraout_RDI;
  undefined8 *puVar7;
  int extraout_R8;
  int extraout_R9;
  int extraout_R9_00;
  int extraout_R11;
  int unaff_R14;
  int in_XMM15_Qa;
  undefined1 auVar8 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000028;
  int iStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined1 auStack_2c0 [4];
  undefined4 uStack_2bc;
  uint uStack_2b8;
  int iStack_2b0;
  uint uStack_2a8;
  int iStack_2a0;
  uint uStack_298;
  uint uStack_290;
  uint uStack_288;
  undefined8 uStack_280;
  int iStack_278;
  int iStack_270;
  undefined8 *puStack_268;
  undefined8 uStack_260;
  undefined8 uStack_258;
  undefined *puStack_250;
  undefined8 uStack_248;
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
  undefined *puStack_1e0;
  undefined8 uStack_1d8;
  undefined *puStack_1d0;
  undefined8 uStack_1c8;
  undefined *puStack_1c0;
  undefined8 uStack_1b8;
  int iStack_1b0;
  undefined8 uStack_1a0;
  uint uStack_198;
  undefined8 uStack_158;
  int iStack_140;
  int iStack_100;
  int iStack_f8;
  int iStack_e8;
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
  iStack0000000000000028 = param_5;
  iStack0000000000000030 = param_6;
  uStack0000000000000038 = param_7;
  while (auStack_2c0 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_2bc = param_4;
  uStack_280 = param_3;
  iVar2 = func_0x00afa140(param_3);
  if ((((iVar2 != 0) && (piVar5 = *(int **)(iVar2 + 0x90), *(int *)(iVar2 + 0x98) == 0xb)) &&
      (*piVar5 == 0x73614d6c6c696b53)) &&
     (((short)piVar5[1] == 0x6574 && (*(char *)((int)piVar5 + 10) == 'r')))) {
    func_0x00b12980(puStack0000000000000008,iStack0000000000000010,iVar2,uStack_2bc,
                    iStack0000000000000028,iStack0000000000000030,uStack0000000000000038);
    return;
  }
  auVar8 = func_0x00afa140(uStack_280);
  if ((auVar8._0_8_ == 0) || (auVar8._8_8_ == 0)) {
    return;
  }
  uVar3 = iStack0000000000000030 - 7;
  if (8 < uVar3) {
    uStack_218 = func_0x0040ab00();
    puStack_220 = &UNK_00c42360;
    uStack_208 = func_0x0040ac20(iStack0000000000000028,iStack0000000000000030,
                                 uStack0000000000000038);
    puStack_210 = &UNK_00c40180;
    uStack_1f8 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_200 = &UNK_00c42c20;
    auVar8 = func_0x004cc9c0(&UNK_00d277e9,0x4d,&puStack_220,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    return;
  }
  uStack_290 = (uint)*(byte *)(iStack0000000000000028 + 4);
  uStack_288 = (uint)*(byte *)(iStack0000000000000028 + 5);
  uStack_2b8 = 0;
  for (; -1 < (int)uVar3; uVar3 = uVar3 - 1) {
    uStack_2b8 = uStack_2b8 << 8 | (uint)*(byte *)(iStack0000000000000028 + 6 + uVar3);
  }
  iVar2 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  uVar3 = uStack_2b8;
  if (uStack_2b8 == 0) {
    uVar3 = 1;
  }
  if ((extraout_BL == '\0') || (iVar2 == 0)) {
    uStack_248 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_250 = &UNK_00c42c20;
    auVar8 = func_0x004cc9c0(&UNK_00d13613,0x35,&puStack_250,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    return;
  }
  iStack_1b0 = in_XMM15_Qa;
  iStack_270 = func_0x00465630();
  piVar5 = *(int **)(iStack_270 + 0x2e0);
  if (*(int *)(iStack_270 + 0x2e8) == 0) {
    bVar1 = false;
  }
  else {
    while( true ) {
      iStack_100 = *piVar5;
      func_0x0046599a();
      if (((iStack_100 == extraout_R9_00) && (iStack_f8 == extraout_R8)) && (0 < iStack_e8)) {
        iStack_1b0 = iStack_100;
        iStack_270 = func_0x0046599a();
        bVar1 = true;
        goto LAB_00afc8d5;
      }
      if (extraout_RCX_01 <= extraout_R11 + 1) break;
      piVar5 = (int *)(extraout_RBX_00 + 0x58);
    }
    bVar1 = false;
    iStack_270 = extraout_RAX_00;
  }
LAB_00afc8d5:
  if (!bVar1) {
    uStack_1e8 = func_0x0040ab00(uStack_290);
    puStack_1f0 = &UNK_00c42360;
    uStack_1d8 = func_0x0040ab00(uStack_288);
    puStack_1e0 = &UNK_00c42360;
    uStack_1c8 = func_0x0040ab00(uStack_280);
    puStack_1d0 = &UNK_00c42360;
    uStack_1b8 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1c0 = &UNK_00c42c20;
    auVar8 = func_0x004cc9c0(&UNK_00d33afa,0x5a,&puStack_1f0,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    return;
  }
  uStack_298 = uStack_198;
  uStack_2a8 = uVar3;
  iStack_278 = func_0x007e8160(uStack_1a0);
  uVar3 = uStack_2a8;
  if ((int)uStack_298 < (int)uStack_2a8) {
    uVar3 = uStack_298;
  }
  if (iStack_278 == 0) {
    uStack_238 = func_0x0040ab00(uStack_1a0);
    puStack_240 = &UNK_00c42360;
    uStack_228 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_230 = &UNK_00c42c20;
    auVar8 = func_0x004cc9c0(&UNK_00d1ec8e,0x43,&puStack_240,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    return;
  }
  if (*(int *)(iStack_278 + 0x30) == 0) {
    auVar8 = func_0x007e6680(uStack_1a0);
    uStack_280 = auVar8._8_8_;
    uStack_258 = auVar8._0_8_;
    uStack_218 = func_0x0040ab00(uStack_1a0);
    puStack_220 = &UNK_00c42360;
    uStack_208 = func_0x0040ab80(uStack_258,uStack_280);
    puStack_210 = &UNK_00c42c20;
    uStack_1f8 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_200 = &UNK_00c42c20;
    auVar8 = func_0x004cc9c0(&UNK_00d3c258,0x66,&puStack_220,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_270,&UNK_00cf96fd,0x1e,
                    &UNK_00cf64f2,0x1c);
    return;
  }
  uStack_2a8 = uVar3;
  uStack_298 = *(int *)(iStack_278 + 0x30);
  func_0x00afe700(*(undefined8 *)(iStack_270 + 0x2e0),*(undefined8 *)(iStack_270 + 0x2e8),
                  *(undefined8 *)(iStack_270 + 0x2f0),uStack_290,uStack_288);
  iVar2 = iStack_270;
  *(undefined8 *)(iStack_270 + 0x2e8) = extraout_RBX;
  *(undefined8 *)(iStack_270 + 0x2f0) = extraout_RCX;
  iStack_2b0 = uStack_298 * uStack_2a8;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iStack_270 + 0x2e0) = extraout_RAX;
    iVar6 = extraout_RSI;
    puVar7 = extraout_RDI;
  }
  else {
    func_0x00464ea0(extraout_RAX,extraout_RBX,extraout_RDI,iStack_270 + 0x2e0);
    iVar6 = extraout_RSI_00;
    puVar7 = extraout_RCX_00;
    iStack_2b0 = extraout_R9;
  }
  piVar5 = (int *)(iVar2 + 0x148);
  *piVar5 = *piVar5 + iStack_2b0;
  if (iVar6 != 0) {
    iVar4 = 0;
    iStack_2a0 = iVar6;
    while( true ) {
      uStack_158 = *puVar7;
      uStack_298 = iVar4;
      puStack_268 = puVar7;
      func_0x0046599a();
      if (iStack_140 < 1) {
        func_0x0046599a();
        func_0x00a23a80(puStack0000000000000008,iStack0000000000000010,iVar2,&UNK_00cdc1f2,0xe);
      }
      else {
        func_0x0046599a();
        func_0x00a22860(puStack0000000000000008,iStack0000000000000010,iVar2,&UNK_00ce7931,0x14);
      }
      iVar4 = uStack_298 + 1;
      if (iStack_2a0 <= iVar4) break;
      puVar7 = puStack_268 + 0xb;
      iVar2 = iStack_270;
    }
  }
  auVar8 = func_0x007e6680(uStack_1a0);
  uStack_298 = auVar8._8_8_;
  uStack_258 = auVar8._0_8_;
  func_0x00465614();
  uStack_a0 = func_0x0040ab80(*(undefined8 *)(iStack_270 + 0x50),*(undefined8 *)(iStack_270 + 0x58))
  ;
  puStack_a8 = &UNK_00c42c20;
  uStack_90 = func_0x0040ab00(uStack_1a0);
  puStack_98 = &UNK_00c42360;
  uStack_80 = func_0x0040ab80(uStack_258,uStack_298);
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040ab00(uStack_2a8);
  puStack_78 = &UNK_00c42360;
  uStack_60 = func_0x0040ab00(*(undefined8 *)(iStack_278 + 0x30));
  puStack_68 = &UNK_00c42360;
  uStack_50 = func_0x0040ab00(iStack_2b0);
  puStack_58 = &UNK_00c42360;
  uStack_40 = func_0x0040ab00(*(undefined8 *)(iStack_270 + 0x148));
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040ab00(uStack_290);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(uStack_288);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab00(uStack_280);
  puStack_18 = &UNK_00c42360;
  auVar8 = func_0x004cc9c0(&UNK_00d3f16e,0x6a,&puStack_a8,10,10);
  func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
  auVar8 = func_0x007e6680(uStack_1a0);
  uStack_280 = auVar8._8_8_;
  uStack_258 = auVar8._0_8_;
  auVar8 = func_0x00afe520(iStack_2b0);
  uStack_288 = auVar8._8_8_;
  uStack_260 = auVar8._0_8_;
  uStack_218 = func_0x0040ab80(uStack_258,uStack_280);
  puStack_220 = &UNK_00c42c20;
  uStack_208 = func_0x0040ab00(uStack_2a8);
  puStack_210 = &UNK_00c42360;
  uStack_1f8 = func_0x0040ab80(uStack_260,uStack_288);
  puStack_200 = &UNK_00c42c20;
  auVar8 = func_0x004cc9c0(&UNK_00cf7a25,0x1d,&puStack_220,3,3);
  func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_270,auVar8._0_8_,
                  auVar8._8_8_,&UNK_00cebef0,0x16);
  func_0x00afe280(puStack0000000000000008,iStack0000000000000010,iStack_270);
  return;
}

