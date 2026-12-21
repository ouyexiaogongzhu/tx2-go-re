
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a55320(undefined8 *param_1,int param_2,undefined8 *param_3,sdword param_4)

{
  sdword *psVar1;
  undefined8 uVar2;
  sdword sVar3;
  undefined1 *extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined1 (*pauVar4) [16];
  undefined8 extraout_RCX;
  undefined8 uVar5;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  char extraout_BL;
  int extraout_RBX;
  int iVar6;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  int extraout_RSI;
  sdword sVar7;
  undefined8 extraout_RDI;
  undefined8 uVar8;
  int unaff_R14;
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined8 *puStack0000000000000008;
  undefined8 *puStack0000000000000018;
  int iStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined1 *puStack_1a8;
  int iStack_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
  undefined1 auStack_178 [8];
  undefined *puStack_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined *puStack_148;
  undefined8 uStack_140;
  undefined *puStack_138;
  undefined8 uStack_130;
  undefined *puStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined8 uStack_110;
  undefined *puStack_108;
  undefined8 uStack_100;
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
  undefined *puStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  puStack0000000000000018 = param_3;
  while (&iStack_1c8 <= *(int **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if ((param_2 == 0) || (puStack0000000000000018 == (undefined8 *)0x0)) {
    return;
  }
  if (tx2_internal_config_TeleportDialogEnabled == '\0') {
    uStack_140 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_148 = &UNK_00c42c20;
    uStack_130 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
    puStack_138 = &UNK_00c42c20;
    uStack_120 = func_0x0040ab00(*puStack0000000000000018);
    puStack_128 = &UNK_00c42360;
    auVar9 = func_0x004cc9c0(&UNK_00d3110b,0x57,&puStack_148,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  iStack_1a0 = func_0x009870a0();
  if (iStack_1a0 == 0) {
    uStack_140 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_148 = &UNK_00c42c20;
    uStack_130 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
    puStack_138 = &UNK_00c42c20;
    uStack_120 = func_0x0040ab00(*puStack0000000000000018);
    puStack_128 = &UNK_00c42360;
    auVar9 = func_0x004cc9c0(&UNK_00d33a46,0x5a,&puStack_148,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
    return;
  }
  func_0x00a544e0(puStack0000000000000008,iStack_1a0,puStack0000000000000018);
  psVar1 = (sdword *)puStack0000000000000018[8];
  if (puStack0000000000000018[9] == 6) {
    if ((*psVar1 == -0x1968731b) && ((short)psVar1[1] == -0x686a)) {
      uVar8 = 0x16;
    }
    else {
      if ((*psVar1 != -0x19555b1b) || ((short)psVar1[1] != -0x686a)) goto LAB_00a553fc;
      uVar8 = 0x14;
    }
  }
  else {
LAB_00a553fc:
    uVar8 = 0x15;
  }
  puStack_1a8 = extraout_RAX;
  uVar5 = extraout_RCX;
  iVar6 = extraout_RBX;
  iStack_1c8 = extraout_RSI;
  uStack_198 = extraout_RDI;
  if (extraout_RSI == 0) {
    if (extraout_RBX != 0) goto LAB_00a555d0;
LAB_00a55430:
    puStack_170 = &UNK_00cd33b9;
    uStack_168 = 6;
    uStack_160 = 3;
    uVar5 = 1;
    iVar6 = 1;
    puStack_1a8 = auStack_178;
  }
  else if (extraout_RBX == 0) goto LAB_00a55430;
  uStack_110 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
  puStack_118 = &UNK_00c42c20;
  uStack_100 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
  puStack_108 = &UNK_00c42c20;
  uStack_f0 = func_0x0040ab00(*puStack0000000000000018);
  puStack_f8 = &UNK_00c42360;
  uStack_e0 = func_0x0040ab80(uStack_198,iStack_1c8);
  puStack_e8 = &UNK_00c42c20;
  auVar9 = func_0x004cc9c0(&UNK_00d453d6,0x75,&puStack_118,4,4);
  func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
LAB_00a555d0:
  sVar7 = param_4;
  if ((tx2_internal_config_PortProxyEnabled != '\0') &&
     (sVar3 = func_0x00a58140(puStack0000000000000008,param_2,puStack0000000000000018), sVar3 != 0))
  {
    sVar7 = sVar3;
  }
  func_0x0080b820(*(undefined8 *)(iStack_1a0 + 0x18),sVar7,uVar8,3,puStack_1a8,iVar6,uVar5,0,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX_00,extraout_RBX_00,extraout_RCX_00,param_2);
  uVar2 = *(undefined8 *)(iStack_1a0 + 0x2c8);
  uStack_1b0 = extraout_RAX_01;
  pauVar4 = (undefined1 (*) [16])
            func_0x00411380(&UNK_00c58b20,_tx2_internal_config_SchoolNames,uVar2);
  auVar9 = *pauVar4;
  if (extraout_BL == '\0') {
    uStack_180 = func_0x0040ab00(uVar2);
    puStack_188 = &UNK_00c42360;
    auVar9 = func_0x004cc9c0(&UNK_00cd6fa4,10,&puStack_188,1,1);
  }
  uStack_1b8 = auVar9._0_8_;
  auVar10 = func_0x00a55c00(puStack_1a8,iVar6,uVar5);
  uStack_1c0 = auVar10._8_8_;
  uStack_190 = auVar10._0_8_;
  func_0x00465602();
  uStack_d0 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
  puStack_d8 = &UNK_00c42c20;
  uStack_c0 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
  puStack_c8 = &UNK_00c42c20;
  uStack_b0 = func_0x0040ab00(*puStack0000000000000018);
  puStack_b8 = &UNK_00c42360;
  uStack_a0 = func_0x0040aa80(param_4);
  puStack_a8 = &UNK_00c423e0;
  uStack_90 = func_0x0040aa80(sVar7);
  puStack_98 = &UNK_00c423e0;
  uStack_80 = func_0x0040ab00(*(undefined8 *)(iStack_1a0 + 0x2d0));
  puStack_88 = &UNK_00c42360;
  uStack_70 = func_0x0040ab00(*(undefined8 *)(iStack_1a0 + 0x2c8));
  puStack_78 = &UNK_00c42360;
  uStack_60 = func_0x0040ab80(uStack_1b8,auVar9._8_8_);
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040ab00(uVar8);
  puStack_58 = &UNK_00c42360;
  puStack_48 = &UNK_00c42360;
  puStack_40 = &UNK_0100fbe8;
  uStack_30 = func_0x0040ab00(iVar6);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab80(uStack_190,uStack_1c0);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab00(extraout_RBX_01);
  puStack_18 = &UNK_00c42360;
  auVar9 = func_0x004cc9c0(&UNK_00d4c3dd,0x84,&puStack_d8,0xd,0xd);
  func_0x0096a500(puStack0000000000000008,uStack_1b0,extraout_RBX_01,extraout_RCX_01,
                  *(undefined8 *)(param_2 + 0x28),auVar9._0_8_,auVar9._8_8_,0);
  return;
}

