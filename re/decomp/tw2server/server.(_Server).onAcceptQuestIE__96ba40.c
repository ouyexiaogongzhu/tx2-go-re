
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_96ba40(undefined8 *param_1,int param_2,int param_3)

{
  dword dVar1;
  undefined8 uVar2;
  int iVar3;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RAX_03;
  undefined8 extraout_RAX_04;
  undefined8 extraout_RAX_05;
  undefined8 *puVar4;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  undefined8 extraout_RCX_05;
  undefined8 extraout_RCX_06;
  undefined8 uVar5;
  int iVar6;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  int extraout_RBX_07;
  int unaff_R14;
  undefined1 auVar7 [16];
  undefined8 *puStack0000000000000008;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  int iStack_1f8;
  uint uStack_1f0;
  uint uStack_1e8;
  undefined1 auStack_1e0 [24];
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined *puStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  int iStack_198;
  int iStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
  undefined *puStack_178;
  undefined8 uStack_170;
  undefined *puStack_168;
  undefined8 uStack_160;
  undefined *puStack_158;
  undefined8 uStack_150;
  undefined *puStack_148;
  undefined8 uStack_140;
  undefined *puStack_138;
  undefined *puStack_130;
  undefined *puStack_128;
  undefined *puStack_120;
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
  undefined *puStack_c0;
  undefined *puStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  undefined *puStack_a0;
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
  undefined *puStack_10;
  
  puStack0000000000000008 = param_1;
  while (&uStack_218 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (*(int *)(param_3 + 0x18) < 6) {
    uStack_180 = func_0x0040ab00(*(int *)(param_3 + 0x18));
    puStack_188 = &UNK_00c42360;
    auVar7 = func_0x004cc9c0(&UNK_00d17e06,0x3a,&puStack_188,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  dVar1 = **(dword **)(param_3 + 0x10);
  uStack_1e8 = (uint)(ushort)(*(dword **)(param_3 + 0x10))[1];
  uStack_1f0 = (uint)(dVar1 - 0x100000 & 0xffffff);
  iVar3 = func_0x007ee040();
  if (iVar3 == 0) {
    uVar5 = 1;
    puStack_1b8 = &UNK_00cd071f;
  }
  else {
    puStack_1b8 = *(undefined **)(iVar3 + 0x10);
    uVar5 = *(undefined8 *)(iVar3 + 0x18);
  }
  auVar7 = func_0x0081b060(uStack_1e8);
  auVar7._8_8_ = auVar7._8_8_;
  uStack_1b0 = auVar7._0_8_;
  func_0x00a58620(puStack0000000000000008,&UNK_00cd5f45,9,param_2,dVar1 & 0xffffff,dVar1);
  iStack_198 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(param_2 + 0xc0),
                               *(undefined8 *)(param_2 + 200));
  if ((extraout_BL == '\0') || (iStack_198 == 0)) {
    uStack_170 = func_0x0040ab00(uStack_1e8);
    puStack_178 = &UNK_00c42360;
    uStack_160 = func_0x0040ab80(uStack_1b0,auVar7._8_8_);
    puStack_168 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d1e1df,0x42,&puStack_178,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  iVar3 = func_0x007ee040(uStack_1f0);
  if (iVar3 != 0) {
    func_0x00465cc0(auStack_1e0,iVar3 + 0x30,0x18);
    func_0x00a540a0(puStack0000000000000008,param_2,dVar1,&UNK_00cf2fc2,0x1a);
  }
  if (tx2_internal_config_QuestProbeEnabled != '\0') {
    iStack_190 = _tx2_internal_config_QuestProbeSubIdx;
    uStack_1f0 = _DAT_01966538;
    for (iStack_1f8 = 0; iStack_1f8 < (int)uStack_1f0; iStack_1f8 = iStack_1f8 + 1) {
      uVar2 = *(undefined8 *)(iStack_190 + iStack_1f8 * 8);
      func_0x00810a40(tx2_internal_config_AvatarAcceptQuestMsgID,uVar2,
                      *(undefined8 *)(iStack_198 + 0x18),uStack_1e8,0,0);
      func_0x00978500(puStack0000000000000008,extraout_RAX,extraout_RBX,extraout_RCX,param_2);
      uStack_208 = extraout_RBX_00;
      uStack_200 = extraout_RCX_00;
      uStack_1a0 = extraout_RAX_00;
      func_0x00465622();
      uStack_110 = func_0x0040ab80(*(undefined8 *)(iStack_198 + 0x50),
                                   *(undefined8 *)(iStack_198 + 0x58));
      puStack_118 = &UNK_00c42c20;
      uStack_100 = func_0x0040ab00(uStack_1e8);
      puStack_108 = &UNK_00c42360;
      uStack_f0 = func_0x0040ab80(uStack_1b0,auVar7._8_8_);
      puStack_f8 = &UNK_00c42c20;
      uStack_e0 = func_0x0040aa80(dVar1);
      puStack_e8 = &UNK_00c423e0;
      uStack_d0 = func_0x0040ab80(puStack_1b8,uVar5);
      puStack_d8 = &UNK_00c42c20;
      puStack_c8 = &UNK_00c42ea0;
      puStack_c0 = &runtime_staticuint64s + (uint)tx2_internal_config_AvatarAcceptQuestMsgID * 8;
      uStack_b0 = func_0x0040ab00(uVar2);
      puStack_b8 = &UNK_00c42360;
      puStack_a8 = &UNK_00c42360;
      puStack_a0 = &UNK_0100fd18;
      auVar7 = func_0x004cc9c0(&UNK_00d3dba9,0x68,&puStack_118,8,8);
      func_0x0096a500(puStack0000000000000008,uStack_1a0,uStack_208,uStack_200,
                      *(undefined8 *)(param_2 + 0x28),auVar7._0_8_,auVar7._8_8_,0);
    }
    return;
  }
  auVar7 = *(undefined1 (*) [16])(iStack_198 + 0xe0);
  for (iVar3 = 0; iVar6 = iStack_198, iVar3 < *(int *)(iStack_198 + 0xe8); iVar3 = iVar3 + 1) {
    if (*(uint *)(*(int *)*(undefined1 (*) [16])(iStack_198 + 0xe0) + iVar3 * 8) == uStack_1e8)
    goto LAB_0096c02f;
  }
  if (*(uint *)(iStack_198 + 0xf0) < *(int *)(iStack_198 + 0xe8) + 1U) {
    func_0x0044b020(&UNK_00c42360);
    iVar6 = iStack_198;
    auVar7._8_8_ = extraout_RBX_01;
    auVar7._0_8_ = extraout_RAX_01;
    *(undefined8 *)(iStack_198 + 0xf0) = extraout_RCX_01;
    if (_runtime_writeBarrier == 0) {
      *(undefined8 *)(iStack_198 + 0xe0) = extraout_RAX_01;
    }
    else {
      auVar7 = func_0x00464ea0();
    }
  }
  *(int *)(iVar6 + 0xe8) = auVar7._8_8_ + 1;
  *(uint *)(auVar7._0_8_ + auVar7._8_8_ * 8) = uStack_1e8;
LAB_0096c02f:
  uStack_150 = func_0x0040ab80(*(undefined8 *)(iVar6 + 0x50),*(undefined8 *)(iVar6 + 0x58));
  puStack_158 = &UNK_00c42c20;
  uStack_140 = func_0x0040ac20(*(undefined8 *)(iStack_198 + 0xe0),*(undefined8 *)(iStack_198 + 0xe8)
                               ,*(undefined8 *)(iStack_198 + 0xf0));
  puStack_148 = &UNK_00c3d4c0;
  puStack_138 = &UNK_00c42360;
  puStack_130 = &UNK_0100ff20;
  puStack_128 = &UNK_00c42360;
  puStack_120 = &UNK_010100f8;
  auVar7 = func_0x004cc9c0(&UNK_00d3ece0,0x6a,&puStack_158,4,4);
  func_0x00a75540(puStack0000000000000008,param_2,iStack_198,auVar7._0_8_,auVar7._8_8_);
  func_0x00810740(*(undefined8 *)(iStack_198 + 0x18),uStack_1e8,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX_02,extraout_RBX_02,extraout_RCX_02,param_2);
  uStack_218 = extraout_RBX_03;
  uStack_210 = extraout_RCX_03;
  uStack_1a8 = extraout_RAX_03;
  func_0x00465619();
  uStack_90 = func_0x0040ab80(*(undefined8 *)(iStack_198 + 0x50),*(undefined8 *)(iStack_198 + 0x58))
  ;
  puStack_98 = &UNK_00c42c20;
  uStack_80 = func_0x0040ab00(uStack_1e8);
  puStack_88 = &UNK_00c42360;
  uStack_70 = func_0x0040ab80(uStack_1b0,auVar7._8_8_);
  puStack_78 = &UNK_00c42c20;
  uStack_60 = func_0x0040aa80(dVar1);
  puStack_68 = &UNK_00c423e0;
  uStack_50 = func_0x0040ab80(puStack_1b8,uVar5);
  puStack_58 = &UNK_00c42c20;
  puStack_48 = &UNK_00c42ea0;
  puStack_40 = &runtime_staticuint64s + (uint)tx2_internal_config_AvatarAcceptQuestMsgID * 8;
  uStack_30 = func_0x0040ab00(_tx2_internal_config_AvatarAcceptQuestSubIdx);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040ab00(uStack_1e8);
  puStack_28 = &UNK_00c42360;
  puStack_18 = &UNK_00c42360;
  puStack_10 = &UNK_0100fd18;
  auVar7 = func_0x004cc9c0(&UNK_00d4c77b,0x85,&puStack_98,9,9);
  func_0x0096a500(puStack0000000000000008,uStack_1a8,uStack_218,uStack_210,
                  *(undefined8 *)(param_2 + 0x28),auVar7._0_8_,auVar7._8_8_,0);
  func_0x0081baa0(uStack_1e8,0);
  if (extraout_RBX_04 != 0) {
    uStack_1c8 = extraout_RAX_04;
    uStack_170 = func_0x0040ab00(uStack_1e8);
    puStack_178 = &UNK_00c42360;
    uStack_160 = func_0x0040ab80(uStack_1b0,auVar7._8_8_);
    puStack_168 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00ce58da,0x13,&puStack_178,2,2);
    func_0x00a230e0(puStack0000000000000008,param_2,iStack_198,uStack_1c8,extraout_RBX_04,
                    extraout_RCX_04,auVar7._0_8_,auVar7._8_8_);
  }
  func_0x0081baa0(uStack_1e8,3);
  uStack_1c0 = extraout_RAX_05;
  if ((extraout_RBX_05 != 0) || (func_0x0081c000(uStack_1e8), extraout_RBX_06 != 0)) {
    auVar7 = func_0x0040d440(&UNK_00ca7760);
    puVar4 = auVar7._0_8_;
    *puVar4 = &tx2_internal_server___Server__onAcceptQuestIE_func1;
    if (_runtime_writeBarrier == 0) {
      puVar4[1] = puStack0000000000000008;
      puVar4[2] = param_2;
      puVar4[3] = iStack_198;
    }
    else {
      func_0x00464fa0(puVar4,auVar7._8_8_,puStack0000000000000008,puVar4 + 1);
      iVar3 = func_0x00464fc0();
      puVar4 = (undefined8 *)func_0x00464fe0(iVar3,iStack_198,extraout_RCX_06,iVar3 + 0x18);
    }
    puVar4[5] = extraout_RBX_05;
    puVar4[6] = extraout_RCX_05;
    if (_runtime_writeBarrier == 0) {
      puVar4[4] = uStack_1c0;
    }
    else {
      puVar4 = (undefined8 *)func_0x00465000();
    }
    puVar4[7] = uStack_1e8;
    puVar4[9] = auVar7._8_8_;
    if (_runtime_writeBarrier == 0) {
      puVar4[8] = uStack_1b0;
    }
    else {
      func_0x00465040();
    }
    func_0x00442300();
  }
  func_0x00a1e500(puStack0000000000000008,iStack_198,uStack_1e8,uStack_1b0,auVar7._8_8_);
  func_0x0081c780(uStack_1e8);
  if (extraout_RBX_07 != 0) {
    auVar7 = func_0x0040d440(&UNK_00ca2a80);
    puVar4 = auVar7._0_8_;
    *puVar4 = &tx2_internal_server___Server__onAcceptQuestIE_func2;
    if (_runtime_writeBarrier == 0) {
      puVar4[1] = puStack0000000000000008;
      puVar4[2] = param_2;
      puVar4[3] = iStack_198;
    }
    else {
      auVar7 = func_0x00464fa0(puVar4,auVar7._8_8_,puStack0000000000000008,puVar4 + 1);
      auVar7 = func_0x00464fa0(auVar7._0_8_,auVar7._8_8_,param_2,auVar7._0_8_ + 0x10);
      auVar7 = func_0x00464fa0(auVar7._0_8_,auVar7._8_8_,iStack_198,auVar7._0_8_ + 0x18);
    }
    iVar3 = auVar7._0_8_;
    *(uint *)(iVar3 + 0x20) = uStack_1e8;
    *(undefined8 *)(iVar3 + 0x30) = auVar7._8_8_;
    if (_runtime_writeBarrier == 0) {
      *(undefined8 *)(iVar3 + 0x28) = uStack_1b0;
    }
    else {
      func_0x00464fa0(iVar3,auVar7._8_8_,uStack_1b0,iVar3 + 0x28);
    }
    func_0x00442300();
  }
  return;
}

