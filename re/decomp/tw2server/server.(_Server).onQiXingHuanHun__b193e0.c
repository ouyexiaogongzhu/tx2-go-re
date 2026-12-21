
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b193e0(undefined8 *param_1,undefined8 param_2,int param_3,undefined8 param_4,
                undefined4 param_5)

{
  undefined8 uVar1;
  sdword sVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int extraout_RAX;
  undefined8 extraout_RAX_00;
  int iVar5;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RSI;
  sdword sVar6;
  undefined8 extraout_RDI;
  undefined8 extraout_R8;
  char extraout_R9B;
  int unaff_R14;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Db;
  undefined8 in_XMM15_Qb;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined1 auStack_208 [32];
  int iStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined *puStack_1c8;
  undefined *puStack_1c0;
  undefined *puStack_1b8;
  undefined8 uStack_1b0;
  undefined *puStack_1a8;
  undefined8 uStack_1a0;
  undefined *puStack_198;
  undefined8 *puStack_190;
  int iStack_188;
  sdword sStack_180;
  undefined4 uStack_17c;
  undefined8 uStack_178;
  int iStack_170;
  int iStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined4 uStack_138;
  undefined4 uStack_134;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  int iStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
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
  undefined *puStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined *puStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000018 = param_3;
  uStack0000000000000020 = param_4;
  while (uVar3 = (undefined4)((uint)in_XMM15_Qb >> 0x20),
        auStack_208 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_1d0 = param_2;
  func_0x00b18380(puStack0000000000000008,iStack0000000000000018,uStack0000000000000020,param_5);
  uStack_160 = CONCAT44(extraout_XMM0_Db,extraout_XMM0_Da);
  uStack_f0 = CONCAT31(uStack_f0._1_3_,extraout_R9B);
  uStack_f8._0_4_ = (undefined4)extraout_R8;
  uStack_f8._4_4_ = (undefined4)((uint)extraout_R8 >> 0x20);
  uStack_138 = (undefined4)uStack_f8;
  uStack_134 = uStack_f8._4_4_;
  uStack_130 = uStack_f0;
  uStack_12c = uStack_ec;
  iStack_168 = extraout_RAX;
  uStack_158 = extraout_RBX;
  uStack_150 = extraout_RCX;
  uStack_148 = extraout_RDI;
  uStack_140 = extraout_RSI;
  iStack_128 = extraout_RAX;
  uStack_120 = uStack_160;
  uStack_118 = extraout_RBX;
  uStack_110 = extraout_RCX;
  uStack_108 = extraout_RDI;
  uStack_100 = extraout_RSI;
  uStack_f8 = extraout_R8;
  if (extraout_R9B == '\0') {
    func_0x00530e00(*puStack0000000000000008,extraout_RCX,extraout_RDI);
    func_0x00ae7be0(puStack0000000000000008,uStack_1d0,iStack0000000000000018,uStack_140,
                    CONCAT44(uStack_134,uStack_138),&UNK_00cfd232,0x21);
    return;
  }
  *(sdword *)(extraout_RAX + 0x1f8) = (sdword)*(undefined8 *)(iStack0000000000000018 + 0x18);
  iStack_1e8 = extraout_RAX;
  func_0x004b31a0();
  iVar5 = iStack_1e8;
  *(undefined8 *)(iStack_1e8 + 0x200) = extraout_RAX_00;
  *(undefined8 *)(iStack_1e8 + 0x208) = extraout_RBX_00;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iStack_1e8 + 0x210) = extraout_RCX_00;
  }
  else {
    func_0x00464fa0();
  }
  *(undefined8 *)(iVar5 + 0x218) = uStack0000000000000020;
  auVar7 = func_0x0081e320(0xd3);
  if (auVar7._8_8_ == 0) {
    puStack_1c8 = &UNK_00c42360;
    puStack_1c0 = &UNK_01010088;
    auVar7 = func_0x004cc9c0(&UNK_00cd4f6e,8,&puStack_1c8,1,1);
  }
  uStack_1e0 = auVar7._0_8_;
  iVar5 = func_0x00b19c40(uStack0000000000000020);
  if (tx2_internal_config_SkillIntonate != '\0') {
    uVar1 = *(undefined8 *)(iStack_1e8 + 0x18);
    sVar2 = func_0x00b255e0();
    auVar8 = func_0x00a24020(uStack0000000000000020);
    uStack_1d8 = auVar8._0_8_;
    func_0x00465622();
    uStack_80 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000018 + 0x50),
                                *(undefined8 *)(iStack0000000000000018 + 0x58));
    puStack_88 = &UNK_00c42c20;
    uStack_70 = func_0x0040ab00(*(undefined8 *)(iStack0000000000000018 + 0x18));
    puStack_78 = &UNK_00c42360;
    puStack_68 = &UNK_00c42360;
    puStack_60 = &UNK_0100fe38;
    uStack_50 = func_0x0040ab80(*(undefined8 *)(iStack_1e8 + 0x50),
                                *(undefined8 *)(iStack_1e8 + 0x58));
    puStack_58 = &UNK_00c42c20;
    uStack_40 = func_0x0040ab00(*(undefined8 *)(iStack_1e8 + 0x18));
    puStack_48 = &UNK_00c42360;
    puStack_38 = &UNK_00c42360;
    puStack_30 = &UNK_01010088;
    uStack_20 = func_0x0040ab80(uStack_1d8,auVar8._8_8_);
    puStack_28 = &UNK_00c42c20;
    uStack_10 = func_0x0040ab00((double)iVar5 / 1000.0);
    puStack_18 = &UNK_00c415a0;
    auVar8 = func_0x004cc9c0(&UNK_00d49ee2,0x7e,&puStack_88,8,8);
    puStack_198 = &tx2_internal_server___Server__onQiXingHuanHun_func1;
    puStack_190 = puStack0000000000000008;
    iStack_188 = iStack0000000000000018;
    sVar6 = (sdword)uVar1;
    if (sVar2 != 0) {
      sVar6 = sVar2;
    }
    _sStack_180 = CONCAT44(uVar3,sVar6);
    uStack_178 = uStack0000000000000020;
    iStack_170 = iVar5;
    auVar8 = func_0x0044eaa0(auStack_208,&UNK_00cef63c,0x18,auVar8._0_8_,auVar8._8_8_);
    auVar8 = func_0x00b19ea0(puStack0000000000000008,iStack0000000000000018,auVar8._0_8_,
                             auVar8._8_8_,&puStack_198);
    uVar3 = func_0x00b07420(puStack0000000000000008,*(undefined8 *)(iStack0000000000000018 + 0x10),
                            iStack0000000000000018,sVar6,1);
    uVar4 = func_0x00b07420(puStack0000000000000008,0,iStack0000000000000018,sVar6,1);
    func_0x0046562b();
    uStack_e0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000018 + 0x50),
                                *(undefined8 *)(iStack0000000000000018 + 0x58));
    puStack_e8 = &UNK_00c42c20;
    uStack_d0 = func_0x0040ab00(*(undefined8 *)(iStack0000000000000018 + 0x18));
    puStack_d8 = &UNK_00c42360;
    uStack_c0 = func_0x0040ab00(auVar8._0_8_);
    puStack_c8 = &UNK_00c42360;
    uStack_b0 = func_0x0040ab00(auVar8._8_8_);
    puStack_b8 = &UNK_00c42360;
    uStack_a0 = func_0x0040aa80(uVar3);
    puStack_a8 = &UNK_00c423e0;
    uStack_90 = func_0x0040aa80(uVar4);
    puStack_98 = &UNK_00c423e0;
    auVar8 = func_0x004cc9c0(&UNK_00d60fe7,0xe6,&puStack_e8,6,6);
    func_0x00530e00(*puStack0000000000000008,auVar8._0_8_,auVar8._8_8_);
  }
  uStack_1b0 = func_0x0040ab80(*(undefined8 *)(iStack_1e8 + 0x50),*(undefined8 *)(iStack_1e8 + 0x58)
                              );
  puStack_1b8 = &UNK_00c42c20;
  uStack_1a0 = func_0x0040ab80(uStack_1e0,auVar7._8_8_);
  puStack_1a8 = &UNK_00c42c20;
  auVar7 = func_0x004cc9c0(&UNK_00ce7d0c,0x15,&puStack_1b8,2,2);
  func_0x00ae7be0(puStack0000000000000008,uStack_1d0,iStack0000000000000018,auVar7._0_8_,
                  auVar7._8_8_,&UNK_00cfbed5,0x20);
  func_0x00b1a8c0(extraout_XMM0_Da,puStack0000000000000008,uStack_1d0,iStack0000000000000018,
                  iStack_1e8,uStack0000000000000020,iVar5);
  return;
}

