
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b42cc0(undefined8 *param_1,int param_2,undefined8 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined8 uVar2;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  char extraout_BL;
  char extraout_BL_00;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  int extraout_RDI;
  undefined8 extraout_R11;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int in_stack_fffffffffffffd38;
  undefined4 in_stack_fffffffffffffd40;
  undefined4 uStack_2bc;
  undefined4 in_stack_fffffffffffffd48;
  undefined4 uStack_2b4;
  undefined8 uStack_2b0;
  undefined8 uStack_2a8;
  undefined8 uStack_290;
  undefined8 uStack_288;
  int iStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined4 uStack_220;
  undefined4 uStack_21c;
  undefined4 uStack_218;
  undefined4 uStack_214;
  int *piStack_210;
  int iStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  int iStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined *puStack_1d8;
  undefined8 uStack_1d0;
  undefined *puStack_1c8;
  undefined8 uStack_1c0;
  undefined *puStack_1b8;
  undefined8 uStack_1b0;
  undefined *puStack_1a8;
  undefined *puStack_1a0;
  undefined *puStack_198;
  undefined8 uStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
  int iStack_178;
  int iStack_170;
  int iStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined4 uStack_140;
  undefined4 uStack_13c;
  undefined4 uStack_138;
  undefined4 uStack_134;
  undefined4 uStack_f8;
  undefined4 uStack_f4;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
  undefined *puStack_e8;
  undefined *puStack_e0;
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
  iStack0000000000000010 = param_2;
  while (&iStack_248 <= *(int **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_230 = param_3;
  uVar1 = func_0x0082a2e0(param_3);
  iStack_170 = CONCAT44(uStack_2bc,in_stack_fffffffffffffd40);
  iStack_168 = CONCAT44(uStack_2b4,in_stack_fffffffffffffd48);
  uStack_160 = uStack_2b0;
  uStack_158 = uStack_2a8;
  uStack_f8 = (undefined4)uStack_290;
  uStack_f4 = (undefined4)((uint)uStack_290 >> 0x20);
  uStack_f0 = (undefined4)uStack_288;
  uStack_ec = (undefined4)((uint)uStack_288 >> 0x20);
  uStack_140 = uStack_f8;
  uStack_13c = uStack_f4;
  uStack_138 = uStack_f0;
  uStack_134 = uStack_ec;
  if (extraout_BL == '\0') {
    uStack_1c0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1c8 = &UNK_00c42c20;
    uStack_1b0 = func_0x0040ab00(uStack_230);
    puStack_1b8 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00d1f61b,0x44,&puStack_1c8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  iStack_178 = in_stack_fffffffffffffd38;
  iStack_1f0 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL_00 == '\0') || (iStack_1f0 == 0)) {
    uStack_1d0 = func_0x0040ab00(uStack_230);
    puStack_1d8 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00d17eb4,0x3a,&puStack_1d8,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  uStack_228 = *(undefined8 *)(iStack_1f0 + 0x98);
  uStack_220 = *(undefined4 *)(iStack_1f0 + 0xa0);
  uStack_21c = *(undefined4 *)(iStack_1f0 + 0xa4);
  uStack_218 = *(undefined4 *)(iStack_1f0 + 0xa8);
  uStack_214 = *(undefined4 *)(iStack_1f0 + 0xac);
  piStack_210 = (int *)func_0x0040d440(&UNK_00c99ea0);
  *piStack_210 = iStack_178;
  piStack_210[2] = iStack_168;
  if (_runtime_writeBarrier == 0) {
    piStack_210[1] = iStack_170;
  }
  else {
    piStack_210 = (int *)func_0x00464fa0();
  }
  *(undefined4 *)(piStack_210 + 3) = uVar1;
  uVar2 = func_0x00465cc0(piStack_210 + 4,&uStack_228,0x18);
  if (_runtime_writeBarrier == 0) {
    *(int **)(iStack_1f0 + 0x110) = piStack_210;
  }
  else {
    func_0x00464fe0(uVar2,piStack_210,iStack_1f0,iStack_1f0 + 0x110);
  }
  if (0 < *(int *)(iStack0000000000000010 + 0xd0)) {
    auVar3 = func_0x0056a780(&UNK_00c3a500);
    if (extraout_RDI == 0) {
      iStack_208 = puStack0000000000000008[1];
      uStack_240 = *(undefined8 *)(iStack0000000000000010 + 0xd0);
      auVar3 = func_0x0044ee40(0,auVar3._0_8_,auVar3._8_8_);
      auVar3 = func_0x00778a40(*(undefined8 *)(iStack_208 + 0x10),uStack_240,auVar3._0_8_,
                               auVar3._8_8_);
      if (auVar3._0_8_ != 0) {
        func_0x00530f60(*puStack0000000000000008,&UNK_00cfaa9c,0x1f,auVar3._0_8_,auVar3._8_8_);
      }
    }
    else {
      func_0x00530f60(*puStack0000000000000008,&UNK_00cff0ae,0x22);
    }
  }
  auVar3 = func_0x00af9d60();
  uStack_230 = auVar3._8_8_;
  uStack_1e0 = auVar3._0_8_;
  auVar3 = func_0x00af9d60();
  uStack_238 = auVar3._8_8_;
  uStack_1e8 = auVar3._0_8_;
  func_0x00465622();
  uStack_80 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                              *(undefined8 *)(iStack0000000000000010 + 200));
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040ab80(iStack_170,iStack_168);
  puStack_78 = &UNK_00c42c20;
  uStack_60 = func_0x0040ab00(iStack_178);
  puStack_68 = &UNK_00c42360;
  uStack_50 = func_0x0040aa80(uVar1);
  puStack_58 = &UNK_00c42e20;
  uStack_40 = func_0x0040aa80(param_4);
  puStack_48 = &UNK_00c423e0;
  uStack_30 = func_0x0040ab00(*(undefined8 *)(iStack0000000000000010 + 0xd0));
  puStack_38 = &UNK_00c42420;
  uStack_20 = func_0x0040ab80(uStack_1e0,uStack_230);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab80(uStack_1e8,uStack_238);
  puStack_18 = &UNK_00c42c20;
  auVar3 = func_0x004cc9c0(&UNK_00d5f154,0xd0,&puStack_88,8,8);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  if (DAT_019d87e8 == '\0') {
    return;
  }
  func_0x00818e40(iStack_178 + 0x200000,0,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX,extraout_RBX,extraout_RCX,
                  iStack0000000000000010);
  iStack_248 = iStack_178;
  puStack_1a8 = &UNK_00c42ea0;
  puStack_1a0 = &runtime_staticuint64s + (uint)tx2_internal_config_StoneCMBindMsgID * 8;
  uStack_1f8 = extraout_RAX_00;
  uStack_190 = func_0x0040ab00(_tx2_internal_config_StoneCMBindSubIdx);
  puStack_198 = &UNK_00c42360;
  uStack_180 = func_0x0040aa80(iStack_248 + 0x200000);
  puStack_188 = &UNK_00c423e0;
  auVar3 = func_0x004cc9c0(&UNK_00d2d769,0x53,&puStack_1a8,3,3);
  func_0x0096a500(puStack0000000000000008,uStack_1f8,extraout_RBX_00,extraout_RCX_00,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar3._0_8_,auVar3._8_8_,0);
  func_0x00818f00(*(undefined8 *)(iStack_1f0 + 0x18),uStack_160,uStack_158,iStack_170,iStack_168,
                  uVar1,0,0,extraout_R11,uStack_228,uStack_220,uStack_218);
  func_0x00978500(puStack0000000000000008,extraout_RAX_01,extraout_RBX_01,extraout_RCX_01,
                  iStack0000000000000010);
  uStack_200 = extraout_RAX_02;
  auVar3 = func_0x00af9d60();
  uStack_230 = auVar3._8_8_;
  uStack_1e0 = auVar3._0_8_;
  func_0x0046562b();
  puStack_e8 = &UNK_00c42ea0;
  puStack_e0 = &runtime_staticuint64s + (uint)tx2_internal_config_AvatarStoneBindMsgID * 8;
  uStack_d0 = func_0x0040ab00(_tx2_internal_config_AvatarStoneBindSubIdx);
  puStack_d8 = &UNK_00c42360;
  uStack_c0 = func_0x0040ab00(*(undefined8 *)(iStack_1f0 + 0x18));
  puStack_c8 = &UNK_00c42360;
  uStack_b0 = func_0x0040ab80(iStack_170,iStack_168);
  puStack_b8 = &UNK_00c42c20;
  uStack_a0 = func_0x0040aa80(uVar1);
  puStack_a8 = &UNK_00c42e20;
  uStack_90 = func_0x0040ab80(uStack_1e0,uStack_230);
  puStack_98 = &UNK_00c42c20;
  auVar3 = func_0x004cc9c0(&UNK_00d50d29,0x93,&puStack_e8,6,6);
  func_0x0096a500(puStack0000000000000008,uStack_200,extraout_RBX_02,extraout_RCX_02,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar3._0_8_,auVar3._8_8_,0);
  return;
}

