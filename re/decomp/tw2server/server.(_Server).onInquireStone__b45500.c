
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b45500(undefined8 *param_1,int param_2,undefined8 param_3,int param_4)

{
  undefined4 uVar1;
  uint extraout_RAX;
  int iVar2;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RAX_03;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  char extraout_BL;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_R11;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  int iStack0000000000000020;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined4 uStack_150;
  undefined4 uStack_148;
  undefined8 *puStack_140;
  undefined8 uStack_138;
  int iStack_130;
  undefined8 uStack_128;
  undefined *puStack_120;
  undefined8 uStack_118;
  uint uStack_110;
  int iStack_108;
  undefined8 uStack_100;
  undefined *puStack_f8;
  undefined8 uStack_f0;
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined *puStack_d8;
  undefined *puStack_d0;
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
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (&uStack_168 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iStack_130 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if (iStack0000000000000020 != 0) {
    uStack_118 = func_0x0040ab00(iStack0000000000000020);
    puStack_120 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00d2c837,0x52,&puStack_120,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  }
  if ((extraout_BL == '\0') || (iStack_130 == 0)) {
    uStack_118 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_120 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d4b2ef,0x82,&puStack_120,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  func_0x004b31a0();
  if (_tx2_internal_config_StoneBackCoolSec < 1) {
    iVar2 = 0;
  }
  else if (*(int *)(iStack_130 + 0x128) < 1) {
    iVar2 = 0;
  }
  else {
    iVar2 = extraout_RBX;
    if ((int)extraout_RAX < 0) {
      iVar2 = ((extraout_RAX & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
    }
    iVar2 = (iVar2 - *(int *)(iStack_130 + 0x128)) + -0xe7791f700;
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    iVar2 = _tx2_internal_config_StoneBackCoolSec - iVar2;
    uStack_110 = extraout_RAX;
    iStack_108 = extraout_RBX;
    uStack_100 = extraout_RCX;
    if (iVar2 < 1) {
      iVar2 = 0;
    }
  }
  puStack_140 = *(undefined8 **)(iStack_130 + 0x110);
  if ((puStack_140 == (undefined8 *)0x0) || (puStack_140[2] == 0)) {
    func_0x004b31a0();
    auVar3 = func_0x00b440a0(iStack_130,extraout_RAX_03,extraout_RBX_03,extraout_RCX_03);
    uStack_160 = auVar3._8_8_;
    uStack_128 = auVar3._0_8_;
    uStack_f0 = func_0x0040ab80(*(undefined8 *)(iStack_130 + 0x50),
                                *(undefined8 *)(iStack_130 + 0x58));
    puStack_f8 = &UNK_00c42c20;
    uStack_e0 = func_0x0040ab80(uStack_128,uStack_160);
    puStack_e8 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d5c8ee,0xc0,&puStack_f8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  func_0x004b31a0();
  auVar3 = func_0x00b440a0(iStack_130,extraout_RAX_00,extraout_RBX_00,extraout_RCX_00);
  uStack_160 = auVar3._8_8_;
  uStack_128 = auVar3._0_8_;
  func_0x00465622();
  uStack_80 = func_0x0040ab80(*(undefined8 *)(iStack_130 + 0x50),*(undefined8 *)(iStack_130 + 0x58))
  ;
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040ab80(puStack_140[1],puStack_140[2]);
  puStack_78 = &UNK_00c42c20;
  uStack_60 = func_0x0040ab00(*puStack_140);
  puStack_68 = &UNK_00c42360;
  uStack_50 = func_0x0040aa80(*(undefined4 *)(puStack_140 + 3));
  puStack_58 = &UNK_00c42e20;
  uStack_40 = func_0x0040ab00(puStack_140[4]);
  puStack_48 = &UNK_00c415a0;
  uStack_30 = func_0x0040ab00(puStack_140[5]);
  puStack_38 = &UNK_00c415a0;
  uStack_20 = func_0x0040ab00(puStack_140[6]);
  puStack_28 = &UNK_00c415a0;
  uStack_10 = func_0x0040ab80(uStack_128,uStack_160);
  puStack_18 = &UNK_00c42c20;
  auVar3 = func_0x004cc9c0(&UNK_00d4931c,0x7d,&puStack_88,8,8);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  if (DAT_019d87e8 == '\0') {
    return;
  }
  uStack_160 = *(undefined8 *)(iStack_130 + 0x18);
  uStack_128 = puStack_140[1];
  uStack_168 = puStack_140[2];
  uVar1 = *(undefined4 *)(puStack_140 + 3);
  func_0x00465cc0(&uStack_158,puStack_140 + 4,0x18);
  func_0x00819040(uStack_160,0,0,uStack_128,uStack_168,uVar1,0,0,extraout_R11,uStack_158,uStack_150,
                  uStack_148);
  func_0x00978500(puStack0000000000000008,extraout_RAX_01,extraout_RBX_01,extraout_RCX_01,
                  iStack0000000000000010);
  uStack_138 = extraout_RAX_02;
  func_0x00465630();
  puStack_d8 = &UNK_00c42ea0;
  puStack_d0 = &runtime_staticuint64s + (uint)tx2_internal_config_AvatarStoneWhereMsgID * 8;
  uStack_c0 = func_0x0040ab00(_tx2_internal_config_AvatarStoneWhereSubIdx);
  puStack_c8 = &UNK_00c42360;
  uStack_b0 = func_0x0040ab00(*(undefined8 *)(iStack_130 + 0x18));
  puStack_b8 = &UNK_00c42360;
  uStack_a0 = func_0x0040ab80(puStack_140[1],puStack_140[2]);
  puStack_a8 = &UNK_00c42c20;
  uStack_90 = func_0x0040aa80(*(undefined4 *)(puStack_140 + 3));
  puStack_98 = &UNK_00c42e20;
  auVar3 = func_0x004cc9c0(&UNK_00d5d826,0xc5,&puStack_d8,5,5);
  func_0x0096a500(puStack0000000000000008,uStack_138,extraout_RBX_02,extraout_RCX_02,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar3._0_8_,auVar3._8_8_,0);
  func_0x00b44d60(puStack0000000000000008,iStack0000000000000010,iStack_130,iVar2);
  return;
}

