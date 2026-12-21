
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b45d00(undefined8 *param_1,int param_2,undefined8 param_3,int param_4)

{
  undefined8 uVar1;
  bool bVar2;
  undefined8 *puVar3;
  char cVar4;
  uint extraout_RAX;
  undefined8 *puVar5;
  undefined8 extraout_RCX;
  int extraout_RCX_00;
  char extraout_BL;
  int extraout_RBX;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  int iVar6;
  int iVar7;
  int unaff_R14;
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  int iStack0000000000000020;
  uint uStack_160;
  int iStack_158;
  uint uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  int iStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined8 uStack_110;
  uint uStack_108;
  int iStack_100;
  undefined8 uStack_f8;
  uint uStack_f0;
  int iStack_e8;
  undefined8 uStack_e0;
  uint uStack_d8;
  int iStack_d0;
  undefined8 uStack_c8;
  uint uStack_c0;
  int iStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined *puStack_80;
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
  iStack0000000000000020 = param_4;
  while (&uStack_160 <= *(uint **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iStack_138 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if (iStack0000000000000020 != 0) {
    uStack_110 = func_0x0040ab00(iStack0000000000000020);
    puStack_118 = &UNK_00c42360;
    auVar8 = func_0x004cc9c0(&UNK_00d297b4,0x4f,&puStack_118,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
  }
  if ((extraout_BL == '\0') || (iStack_138 == 0)) {
    uStack_110 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_118 = &UNK_00c42c20;
    auVar8 = func_0x004cc9c0(&UNK_00d4a1da,0x7f,&puStack_118,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    return;
  }
  cVar4 = func_0x00a1d040(puStack0000000000000008,iStack0000000000000010,iStack_138,&UNK_00cd99c7,
                          0xc);
  if (cVar4 != '\0') {
    return;
  }
  if (tx2_internal_config_StoneBackEnabled == '\0') {
    cVar4 = func_0x009532c0(puStack0000000000000008,&UNK_00cd8b27,0xc,&UNK_00cd1dce,5);
    if (cVar4 != '\0') {
      uStack_110 = func_0x0040ab80(*(undefined8 *)(iStack_138 + 0x50),
                                   *(undefined8 *)(iStack_138 + 0x58));
      puStack_118 = &UNK_00c42c20;
      auVar8 = func_0x004cc9c0(&UNK_00d529e2,0x99,&puStack_118,1,1);
      func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    }
    return;
  }
  func_0x004b31a0();
  if (_tx2_internal_config_StoneBackCoolSec < 1) {
    iVar6 = 0;
  }
  else if (*(int *)(iStack_138 + 0x128) < 1) {
    iVar6 = 0;
  }
  else {
    if ((int)extraout_RAX < 0) {
      iVar6 = ((extraout_RAX & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
    }
    else {
      iVar6 = extraout_RBX;
    }
    iVar6 = (iVar6 - *(int *)(iStack_138 + 0x128)) + -0xe7791f700;
    if (iVar6 < 0) {
      iVar6 = 0;
    }
    iVar6 = _tx2_internal_config_StoneBackCoolSec - iVar6;
    uStack_c0 = extraout_RAX;
    iStack_b8 = extraout_RBX;
    uStack_b0 = extraout_RCX;
    if (iVar6 < 1) {
      iVar6 = 0;
    }
  }
  if (0 < iVar6) {
    auVar8 = func_0x00b440a0(iStack_138,extraout_RAX,extraout_RBX,extraout_RCX);
    uStack_160 = auVar8._8_8_;
    uStack_128 = auVar8._0_8_;
    auVar8 = func_0x004aaba0(0,*(int *)(iStack_138 + 0x128) + 0xe7791f700,_time_Local,&UNK_00ce3c6d,
                             0x13);
    uStack_130 = auVar8._0_8_;
    puStack_80 = (undefined *)
                 func_0x0040ab80(*(undefined8 *)(iStack_138 + 0x50),
                                 *(undefined8 *)(iStack_138 + 0x58));
    puStack_88 = &UNK_00c42c20;
    uStack_70 = func_0x0040ab80(uStack_128,uStack_160);
    puStack_78 = &UNK_00c42c20;
    uStack_60 = func_0x0040ab80(uStack_130,auVar8._8_8_);
    puStack_68 = &UNK_00c42c20;
    auVar8 = func_0x004cc9c0(&UNK_00d443f0,0x73,&puStack_88,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
    uStack_160 = iVar6 + SUB168(SEXT816(-0x7777777777777777) * SEXT816(iVar6),8) >> 5;
    uStack_a0 = func_0x0040ab00();
    puStack_a8 = &UNK_00c42360;
    uStack_90 = func_0x0040ab00(iVar6 + uStack_160 * -0x3c);
    puStack_98 = &UNK_00c42360;
    auVar8 = func_0x004cc9c0(&UNK_00d138c4,0x35,&puStack_a8,2,2);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_138,auVar8._0_8_,
                    auVar8._8_8_,&UNK_00cfd319,0x21);
    func_0x00b44d60(puStack0000000000000008,iStack0000000000000010,iStack_138,iVar6);
    return;
  }
  if ((tx2_internal_config_ProgressBarEnabled == '\0') ||
     (iVar6 = _tx2_internal_config_StoneBackProgressSecs,
     _tx2_internal_config_StoneBackProgressSecs < 1)) {
    iVar6 = 0;
  }
  if (iVar6 < 1) {
    bVar2 = false;
  }
  else {
    if ((int)extraout_RAX < 0) {
      iVar7 = ((extraout_RAX & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
    }
    else {
      iVar7 = extraout_RBX;
    }
    bVar2 = iVar7 + -0xe7791f700 < *(int *)(iStack_138 + 0x198);
    uStack_d8 = extraout_RAX;
    iStack_d0 = extraout_RBX;
    uStack_c8 = extraout_RCX;
  }
  uStack_108 = extraout_RAX;
  uStack_f8 = extraout_RCX;
  iStack_100 = extraout_RBX;
  if (bVar2) {
    iStack_158 = extraout_RBX;
    uStack_150 = extraout_RAX;
    uStack_120 = extraout_RCX;
    cVar4 = func_0x00a75080(puStack0000000000000008,iStack0000000000000010,iStack_138,&UNK_00cd99c7,
                            0xc);
    if (cVar4 == '\0') {
      uStack_f0 = uStack_150;
      iStack_e8 = iStack_158;
      uStack_e0 = uStack_120;
      if ((int)uStack_150 < 0) {
        iVar6 = ((uStack_150 & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
      }
      else {
        iVar6 = iStack_158;
      }
      uStack_a0 = func_0x0040ab80(*(undefined8 *)(iStack_138 + 0x50),
                                  *(undefined8 *)(iStack_138 + 0x58));
      puStack_a8 = &UNK_00c42c20;
      uStack_90 = func_0x0040ab00((*(int *)(iStack_138 + 0x198) - iVar6) + 0xe7791f700);
      puStack_98 = &UNK_00c42420;
      auVar8 = func_0x004cc9c0(&UNK_00d4bfbd,0x84,&puStack_a8,2,2);
      func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
      func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_138,&UNK_00d0b70f,0x2d,
                      &UNK_00cfd33a,0x21);
      return;
    }
    uStack_108 = uStack_150;
    uStack_f8 = uStack_120;
    iStack_100 = iStack_158;
  }
  uVar1 = *(undefined8 *)(iStack_138 + 0x128);
  iVar7 = iStack_100;
  if ((int)uStack_108 < 0) {
    iVar7 = ((uStack_108 & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
  }
  *(int *)(iStack_138 + 0x128) = iVar7 + -0xe7791f700;
  if ((0 < *(int *)(iStack0000000000000010 + 0xd0)) && (puStack0000000000000008[1] != 0)) {
    auVar8 = func_0x00778b60(*(undefined8 *)(puStack0000000000000008[1] + 0x10),
                             *(int *)(iStack0000000000000010 + 0xd0));
    if (auVar8._0_8_ != 0) {
      uStack_148 = auVar8._8_8_;
      uStack_110 = func_0x0040ab80(*(undefined8 *)(iStack_138 + 0x50),
                                   *(undefined8 *)(iStack_138 + 0x58));
      puStack_118 = &UNK_00c42c20;
      auVar9 = func_0x004cc9c0(&UNK_00d30f58,0x57,&puStack_118,1,1);
      func_0x00530f60(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_,auVar8._0_8_,uStack_148);
    }
  }
  func_0x00b44d60(puStack0000000000000008,iStack0000000000000010,iStack_138,
                  _tx2_internal_config_StoneBackCoolSec);
  func_0x00b436e0(iStack_138);
  puStack_88 = &UNK_00c42360;
  puStack_80 = &UNK_010100e0;
  uStack_70 = func_0x0040ab80(extraout_RDI,extraout_RSI);
  puStack_78 = &UNK_00c42c20;
  uStack_60 = func_0x0040ab00(_tx2_internal_config_StoneBackCoolSec);
  puStack_68 = &UNK_00c42360;
  auVar8 = func_0x004cc9c0(&UNK_00d3793d,0x5f,&puStack_88,3,3);
  uStack_140 = auVar8._0_8_;
  if (iVar6 < 1) {
    func_0x00b444a0(puStack0000000000000008,iStack_138,uStack_140,auVar8._8_8_);
    return;
  }
  uStack_160 = (uint)*(dword *)(iStack_138 + 0x94);
  iVar7 = *(int *)(iStack_138 + 0x1a0);
  auVar9 = func_0x00a74300((double)iVar6,puStack0000000000000008,iStack0000000000000010,iStack_138,
                           _tx2_internal_config_ProgressActionUse,0,&UNK_00cd99c7,0xc);
  iVar7 = iVar7 + 1;
  if (tx2_internal_config_StoneRefundOnCancel != '\0') {
    *(undefined1 *)(iStack_138 + 0x1c1) = 1;
    *(int *)(iStack_138 + 0x1c8) = iVar7;
    *(undefined8 *)(iStack_138 + 0x1d0) = uVar1;
  }
  func_0x00465630(auVar9._0_8_,auVar9._8_8_,iStack_138,&puStack_88);
  uStack_50 = func_0x0040ab80(*(undefined8 *)(extraout_RCX_00 + 0x50),
                              *(undefined8 *)(extraout_RCX_00 + 0x58));
  puStack_58 = &UNK_00c42c20;
  uStack_40 = func_0x0040ab00(iVar6);
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040aa00(_tx2_internal_config_ProgressActionUse);
  puStack_38 = &UNK_00c42de0;
  uStack_20 = func_0x0040ab00(iVar7);
  puStack_28 = &UNK_00c42360;
  uStack_10 = func_0x0040ab00(uStack_160);
  puStack_18 = &UNK_00c42360;
  auVar9 = func_0x004cc9c0(&UNK_00d578d3,0xab,&puStack_58,5,5);
  func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
  puVar5 = (undefined8 *)func_0x0040d440(&UNK_00ca7c60);
  puVar3 = puStack0000000000000008;
  *puVar5 = &tx2_internal_server___Server__onBackStone_func1;
  if (_runtime_writeBarrier == 0) {
    puVar5[1] = puStack0000000000000008;
    puVar5[2] = iStack0000000000000010;
    puVar5[3] = iStack_138;
  }
  else {
    func_0x00464fc0();
    func_0x00465000();
    puVar5 = (undefined8 *)func_0x00465000();
  }
  puVar5[4] = iVar7;
  puVar5[5] = uStack_160;
  puVar5[7] = auVar8._8_8_;
  if (_runtime_writeBarrier == 0) {
    puVar5[6] = uStack_140;
  }
  else {
    puVar5 = (undefined8 *)func_0x00465000();
  }
  func_0x0094fde0(puVar3,iVar6 * 1000000000,puVar5);
  return;
}

