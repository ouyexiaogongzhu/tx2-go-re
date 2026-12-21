
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_963fc0(undefined8 *param_1,int param_2,int param_3)

{
  char cVar1;
  undefined8 extraout_RAX;
  int extraout_RAX_00;
  undefined8 *puVar2;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RAX_02;
  int iVar3;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  int iVar4;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  undefined8 extraout_RBX_05;
  undefined8 uVar5;
  undefined8 *extraout_R8;
  int unaff_R14;
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined8 uStack_360;
  undefined4 uStack_358;
  undefined4 uStack_354;
  undefined4 uStack_350;
  undefined4 uStack_34c;
  undefined1 auStack_2e0 [8];
  int iStack_2d8;
  int iStack_2d0;
  undefined8 uStack_2c8;
  undefined8 uStack_2c0;
  int iStack_2b8;
  int iStack_2b0;
  undefined8 uStack_2a8;
  undefined1 auStack_2a0 [32];
  undefined8 uStack_280;
  undefined8 uStack_278;
  undefined8 uStack_270;
  undefined8 uStack_268;
  undefined8 uStack_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  int iStack_238;
  undefined8 uStack_230;
  code *pcStack_228;
  undefined8 *puStack_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  int iStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined4 uStack_168;
  undefined4 uStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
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
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined8 uStack_20;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  while (auStack_2e0 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_230 = *(undefined8 *)(param_2 + 0x28);
  iStack_238 = *(int *)(param_3 + 0x48);
  if (iStack_238 == 0) {
    uStack_210 = 0;
    uStack_200 = 0;
    uStack_218 = 0;
    uStack_208 = 0;
  }
  else {
    uStack_218 = *(undefined8 *)(iStack_238 + 0x20);
    uStack_210 = *(undefined8 *)(iStack_238 + 0x28);
    uStack_208 = *(undefined8 *)(iStack_238 + 0x10);
    uStack_200 = *(undefined8 *)(iStack_238 + 0x18);
  }
  pcStack_228 = (code *)&tx2_internal_server___Server__onCreateCharacter_func1;
  puStack_220 = param_1;
  iStack_1f8 = param_2;
  uStack_1f0 = uStack_230;
  if (iStack_238 != 0) {
    if (*(int *)(iStack_238 + 0x68) == 0) {
      uStack_240 = func_0x0044af40(&UNK_00c42ea0,0xf,0xf);
      uStack_280 = *(undefined8 *)(iStack_238 + 0x30);
      uStack_278 = *(undefined8 *)(iStack_238 + 0x38);
      uStack_270 = *(undefined8 *)(iStack_238 + 0x40);
      uStack_268 = *(undefined8 *)(iStack_238 + 0x48);
      uStack_260 = *(undefined8 *)(iStack_238 + 0x50);
      func_0x007eb3a0(uStack_280);
      if (*(int *)(param_2 + 0x40) == 0) {
        (*pcStack_228)(&UNK_00d04d7b,0x27);
        return;
      }
      uStack_2c8 = extraout_RBX;
      uStack_2c0 = extraout_RCX;
      uStack_258 = extraout_RAX;
      cVar1 = func_0x008206e0(*(undefined8 *)(iStack_238 + 0x20),*(undefined8 *)(iStack_238 + 0x28))
      ;
      if (cVar1 == '\0') {
        func_0x0044eaa0(0,&UNK_00ce35e4,0x12,extraout_RBX_00,extraout_RCX_00);
        (*pcStack_228)();
        return;
      }
      func_0x00787900(param_1[1],*(undefined8 *)(iStack_238 + 0x20),
                      *(undefined8 *)(iStack_238 + 0x28),*(undefined8 *)(iStack_238 + 0x10),
                      *(undefined8 *)(iStack_238 + 0x18));
      if ((extraout_RBX_01 == 0) && (extraout_RAX_00 != 0)) {
        if ((*(int *)(param_2 + 0x40) == *(int *)(extraout_RAX_00 + 0x10)) &&
           (cVar1 = func_0x004029c0(*(undefined8 *)(extraout_RAX_00 + 8),
                                    *(undefined8 *)(param_2 + 0x38)), cVar1 != '\0')) {
          (*pcStack_228)(&UNK_00d147f0,0x36);
        }
        else {
          (*pcStack_228)(&UNK_00ce9f17,0x15);
        }
        return;
      }
      if (extraout_RBX_01 != 0) {
        func_0x00530f60(*param_1,&UNK_00cef81c,0x18,extraout_RBX_01,extraout_RCX_01);
      }
      puVar2 = (undefined8 *)
               func_0x00411380(&UNK_00c590c0,_tx2_internal_looks_Birthplaces,
                               *(undefined8 *)(iStack_238 + 0x58));
      uStack_1e8 = *puVar2;
      uStack_1e0 = puVar2[1];
      uStack_1d8 = puVar2[2];
      uStack_1d0 = puVar2[3];
      uStack_1c8 = puVar2[4];
      uStack_1c0 = puVar2[5];
      uStack_1b8 = puVar2[6];
      uStack_1b0 = puVar2[7];
      uStack_1a8 = puVar2[8];
      uStack_158 = uStack_1e8;
      uStack_150 = uStack_1e0;
      uStack_148 = uStack_1d8;
      uStack_140 = uStack_1d0;
      uStack_138 = uStack_1c8;
      uStack_130 = uStack_1c0;
      uStack_128 = uStack_1b8;
      uStack_120 = uStack_1b0;
      uStack_118 = uStack_1a8;
      uStack_110 = uStack_1e8;
      uStack_108 = uStack_1e0;
      uStack_100 = uStack_1d8;
      uStack_f8 = uStack_1d0;
      uStack_f0 = uStack_1c8;
      uStack_e8 = uStack_1c0;
      uStack_e0 = uStack_1b8;
      uStack_d8 = uStack_1b0;
      uStack_d0 = uStack_1a8;
      if (extraout_BL == '\0') {
        puVar2 = (undefined8 *)func_0x004111e0(&UNK_00c590c0,_tx2_internal_looks_Birthplaces,1);
        uStack_1e8 = *puVar2;
        uStack_1e0 = puVar2[1];
        uStack_1d8 = puVar2[2];
        uStack_1d0 = puVar2[3];
        uStack_1c8 = puVar2[4];
        uStack_1c0 = puVar2[5];
        uStack_1b8 = puVar2[6];
        uStack_1b0 = puVar2[7];
        uStack_1a8 = puVar2[8];
      }
      uStack_1a0 = uStack_1e8;
      uStack_198 = uStack_1e0;
      uStack_190 = uStack_1d8;
      uStack_188 = uStack_1d0;
      uStack_180 = uStack_1c8;
      uStack_178 = uStack_1c0;
      uStack_170 = uStack_1b8;
      uStack_168 = (undefined4)uStack_1b0;
      uStack_164 = uStack_1b0._4_4_;
      uStack_160 = (undefined4)uStack_1a8;
      uStack_15c = uStack_1a8._4_4_;
      func_0x00465626();
      uStack_78 = *(undefined8 *)(iStack_238 + 0x20);
      uStack_70 = *(undefined8 *)(iStack_238 + 0x28);
      uStack_68 = *(undefined8 *)(iStack_238 + 0x10);
      uStack_60 = *(undefined8 *)(iStack_238 + 0x18);
      uStack_58 = uStack_240;
      uStack_50 = 0xf;
      uStack_48 = 0xf;
      uStack_40 = uStack_258;
      uStack_38 = uStack_2c8;
      uStack_30 = uStack_2c0;
      uStack_28 = *(undefined8 *)(iStack_238 + 0x58);
      uStack_20 = uStack_180;
      uStack_18 = (undefined4)uStack_178;
      uStack_14 = uStack_178._4_4_;
      uStack_10 = (undefined4)uStack_170;
      uStack_c = uStack_170._4_4_;
      func_0x0046597e(param_1[1],*(undefined8 *)(param_2 + 0x38),*(undefined8 *)(param_2 + 0x40),
                      &uStack_360,&uStack_78);
      func_0x007888c0();
      if (extraout_RBX_02 != 0) {
        func_0x00530f60(*param_1,&UNK_00ce358a,0x12,extraout_RBX_02,extraout_RCX_02);
        (*pcStack_228)(&UNK_00d0eefc,0x30);
        return;
      }
      uStack_360 = uStack_180;
      uStack_358 = (undefined4)uStack_178;
      uStack_354 = uStack_178._4_4_;
      uStack_350 = (undefined4)uStack_170;
      uStack_34c = uStack_170._4_4_;
      uStack_250 = extraout_RAX_01;
      auVar7 = func_0x00af9ec0();
      uStack_2a8 = auVar7._8_8_;
      uStack_248 = auVar7._0_8_;
      func_0x00465630();
      uStack_c0 = func_0x0040ab80(*(undefined8 *)(iStack_238 + 0x20),
                                  *(undefined8 *)(iStack_238 + 0x28));
      puStack_c8 = &UNK_00c42c20;
      uStack_b0 = func_0x0040ab80(*(undefined8 *)(iStack_238 + 0x10),
                                  *(undefined8 *)(iStack_238 + 0x18));
      puStack_b8 = &UNK_00c42c20;
      uStack_a0 = func_0x0040ab00(*(undefined8 *)(iStack_238 + 0x30));
      puStack_a8 = &UNK_00c42360;
      uStack_90 = func_0x0040ab80(uStack_190,uStack_188);
      puStack_98 = &UNK_00c42c20;
      uStack_80 = func_0x0040ab80(uStack_248,uStack_2a8);
      puStack_88 = &UNK_00c42c20;
      auVar7 = func_0x004cc9c0(&UNK_00d22e75,0x48,&puStack_c8,5,5);
      func_0x00530e00(*param_1,auVar7._0_8_,auVar7._8_8_);
      auVar7 = func_0x00766620(&UNK_00ce38fc,0x12);
      auVar7 = func_0x0044ee40(auStack_2a0,auVar7._0_8_,auVar7._8_8_);
      func_0x00800e80(1,2,auVar7._0_8_,auVar7._8_8_,0,0);
      func_0x0096a500(param_1,extraout_RAX_02,extraout_RBX_03,extraout_RCX_03,uStack_230,
                      &UNK_00d1d6d5,0x41,0);
      iStack_2d0 = _tx2_internal_config_CreateReturnRepeat;
      iStack_2b0 = _tx2_internal_config_CreateReturnGapMS;
      iVar4 = 0;
      uVar5 = extraout_RBX_04;
      while (iVar4 < iStack_2d0) {
        iStack_2b8 = iVar4;
        puVar2 = (undefined8 *)func_0x0040d440(&UNK_00ca7b60,uVar5,iStack_2b0);
        auVar7._8_8_ = iStack_2b8;
        auVar7._0_8_ = puVar2;
        *puVar2 = &tx2_internal_server___Server__onCreateCharacter_func2;
        iVar4 = iStack_2b0 * iStack_2b8;
        if (_runtime_writeBarrier == 0) {
          puVar2[1] = param_1;
          puVar2[2] = param_2;
          puVar2[3] = uStack_250;
          puVar2[4] = uStack_230;
          puVar2 = param_1;
        }
        else {
          func_0x00465020();
          func_0x00465040();
          func_0x00465040();
          auVar7 = func_0x00465040();
          puVar2 = extraout_R8;
        }
        iVar3 = auVar7._0_8_;
        iStack_2d8 = auVar7._8_8_ + 1;
        *(int *)(iVar3 + 0x28) = iStack_2d8;
        *(int *)(iVar3 + 0x30) = iStack_2d0;
        func_0x0094fde0(puVar2,(iVar4 + 0x78) * 1000000,iVar3);
        uVar5 = extraout_RBX_05;
        iVar4 = iStack_2d8;
      }
      if (tx2_internal_config_CreateAutoEnter != '\0') {
        puVar2 = (undefined8 *)func_0x0040d440(&UNK_00c92920,uVar5,iStack_2b0);
        *puVar2 = &tx2_internal_server___Server__onCreateCharacter_func3;
        if (_runtime_writeBarrier == 0) {
          puVar2[1] = param_1;
          puVar2[2] = param_2;
          puVar2[3] = uStack_250;
        }
        else {
          func_0x00464fc0();
          func_0x00465000();
          puVar2 = (undefined8 *)func_0x00465000();
        }
        func_0x0094fde0(param_1,_tx2_internal_config_CreateAutoEnterMS * 1000000,puVar2);
      }
      return;
    }
    if (iStack_238 != 0) {
      if (*(int *)(iStack_238 + 0x68) != 0) {
        auVar6 = func_0x0044eb40(0,&UNK_00cef84c,0x18,*(undefined8 *)(iStack_238 + 0x60),
                                 *(int *)(iStack_238 + 0x68),&UNK_00cd1090,3);
        goto LAB_009648e4;
      }
    }
  }
  auVar6._8_8_ = 0x15;
  auVar6._0_8_ = &UNK_00ce9afd;
LAB_009648e4:
  (*pcStack_228)(auVar6._0_8_,auVar6._8_8_);
  return;
}

