
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9cf200(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined4 param_7)

{
  undefined8 uVar1;
  char extraout_CL;
  char extraout_CL_00;
  char extraout_BL;
  char extraout_BL_00;
  char extraout_BL_01;
  char extraout_DIL;
  undefined *puVar2;
  undefined8 extraout_R10;
  undefined8 extraout_R11;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined8 uStack0000000000000030;
  undefined8 in_stack_fffffffffffffd20;
  undefined1 auStack_260 [32];
  char cStack_240;
  char cStack_23f;
  char cStack_23e;
  char cStack_23d;
  undefined4 uStack_23c;
  undefined8 uStack_238;
  undefined8 uStack_230;
  int iStack_228;
  int iStack_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  int iStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  int iStack_1e0;
  undefined *puStack_1d8;
  undefined8 uStack_1d0;
  undefined *puStack_1c8;
  undefined8 uStack_1c0;
  undefined *puStack_1b8;
  undefined8 uStack_1b0;
  undefined *puStack_1a8;
  undefined8 uStack_1a0;
  undefined *puStack_198;
  undefined8 uStack_190;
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
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 uStack_a0;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  uStack0000000000000030 = param_6;
  while (auStack_260 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  uStack_23c = param_7;
  uStack_1f8 = param_3;
  uStack_1c0 = func_0x0040ab00(param_3);
  puStack_1c8 = &UNK_00c42360;
  auVar3 = func_0x004cc9c0(&UNK_00cd0a6f,3,&puStack_1c8,1,1);
  uStack_218 = auVar3._8_8_;
  uStack_1e8 = auVar3._0_8_;
  func_0x00465619();
  func_0x007ddc00(uStack_1f8);
  uStack_a0 = in_stack_fffffffffffffd20;
  func_0x00465962();
  uStack_138 = uStack_a0;
  func_0x00465962();
  if (extraout_BL == '\0') {
    uStack_130 = uStack_1e8;
    uStack_128 = uStack_218;
  }
  uStack_218 = uStack_128;
  uStack_1e8 = uStack_130;
  iStack_1e0 = func_0x009cbd40(puStack0000000000000008,iStack0000000000000010,uStack_1f8);
  if (iStack_1e0 == 0) {
    uStack_1b0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1b8 = &UNK_00c42c20;
    uStack_1a0 = func_0x0040ab80(uStack_1e8,uStack_218);
    puStack_1a8 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d3ca50,0x66,&puStack_1b8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  cStack_23f = extraout_CL;
  cStack_23e = extraout_DIL;
  cStack_23d = extraout_BL_00;
  auVar3 = func_0x009cfde0(uStack0000000000000020,uStack0000000000000028,uStack0000000000000030);
  uStack_210 = auVar3._8_8_;
  iStack_220 = auVar3._0_8_;
  if (extraout_CL_00 == '\0') {
    func_0x0046562b();
    uStack_190 = func_0x0040ab80(*(undefined8 *)(iStack_1e0 + 0x50),
                                 *(undefined8 *)(iStack_1e0 + 0x58));
    puStack_198 = &UNK_00c42c20;
    uStack_180 = func_0x0040ab80(uStack_1e8,uStack_218);
    puStack_188 = &UNK_00c42c20;
    uStack_170 = func_0x0040ab00(uStack_1f8);
    puStack_178 = &UNK_00c42360;
    uStack_160 = func_0x0040aa80(uStack_23c);
    puStack_168 = &UNK_00c423e0;
    uStack_150 = func_0x0040ab00(uStack0000000000000028);
    puStack_158 = &UNK_00c42360;
    uStack_140 = func_0x0040ac20(uStack0000000000000020,uStack0000000000000028,
                                 uStack0000000000000030);
    puStack_148 = &UNK_00c40180;
    auVar3 = func_0x004cc9c0(&UNK_00d4ff88,0x91,&puStack_198,6,6);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_1e0,&UNK_00d01f07,0x24,
                    &UNK_00cff0d0,0x22);
    return;
  }
  if (DAT_01980fa9 == '\0') {
    uStack_1b0 = func_0x0040ab80(*(undefined8 *)(iStack_1e0 + 0x50),
                                 *(undefined8 *)(iStack_1e0 + 0x58));
    puStack_1b8 = &UNK_00c42c20;
    uStack_1a0 = func_0x0040ab80(uStack_1e8,uStack_218);
    puStack_1a8 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d39898,0x62,&puStack_1b8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  iStack_228 = iStack_220 * 0xe10;
  if (iStack_220 < 1) {
    iStack_228 = 0;
  }
  if (*(int *)(iStack_1e0 + 0x10) == 0) {
    uStack_230 = 0;
  }
  else {
    uStack_230 = *(undefined8 *)(*(int *)(iStack_1e0 + 0x10) + 0xd0);
  }
  uVar1 = func_0x00523200();
  iStack_208 = func_0x009d1480(_tx2_internal_server_dakBids,uStack_1f8,
                               *(undefined8 *)(iStack_1e0 + 0x50),*(undefined8 *)(iStack_1e0 + 0x58)
                               ,uStack_230,iStack_228,uStack_210,extraout_R10,extraout_R11,uVar1);
  if (0 < iStack_208) {
    cStack_240 = extraout_BL_01;
    auVar3 = func_0x00524180(uStack_210);
    uStack_1f8 = auVar3._8_8_;
    uStack_1d0 = auVar3._0_8_;
    func_0x0046562b();
    uStack_190 = func_0x0040ab80(*(undefined8 *)(iStack_1e0 + 0x50),
                                 *(undefined8 *)(iStack_1e0 + 0x58));
    puStack_198 = &UNK_00c42c20;
    uStack_180 = func_0x0040ab80(uStack_1e8,uStack_218);
    puStack_188 = &UNK_00c42c20;
    uStack_170 = func_0x0040ab80(uStack_1d0,uStack_1f8);
    puStack_178 = &UNK_00c42c20;
    uStack_160 = func_0x0040ab00(iStack_208);
    puStack_168 = &UNK_00c42360;
    uStack_150 = func_0x0040ab00(*(undefined8 *)(iStack_1e0 + 0x148));
    puStack_158 = &UNK_00c42360;
    uVar1 = 0x6f;
    if (cStack_240 != '\0') {
      uVar1 = 0x1b;
    }
    puVar2 = &UNK_00d4233a;
    if (cStack_240 != '\0') {
      puVar2 = &UNK_00cf4b0c;
    }
    uStack_140 = func_0x0040ab80(puVar2,uVar1);
    puStack_148 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d3d592,0x67,&puStack_198,6,6);
    func_0x009d17e0(puStack0000000000000008,iStack0000000000000010,iStack_1e0,iStack_208,
                    auVar3._0_8_,auVar3._8_8_);
    uStack_1c0 = func_0x0040ab00(iStack_208);
    puStack_1c8 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00cfaed9,0x1f,&puStack_1c8,1,1);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_1e0,auVar3._0_8_,
                    auVar3._8_8_,&UNK_00cff0d0,0x22);
    return;
  }
  auVar3 = func_0x004aaba0(0,iStack_228 + 0xe7791f700,_time_Local,&UNK_00cd71bb,0xb);
  uStack_1f8 = auVar3._8_8_;
  uStack_1d0 = auVar3._0_8_;
  uVar1 = 0x11;
  if (cStack_23d != '\0') {
    uVar1 = 0x12;
  }
  puVar2 = &UNK_00ce19ab;
  if (cStack_23d != '\0') {
    puVar2 = &UNK_00ce34a0;
  }
  if ((cStack_23f == '\0') && (cStack_23e == '\0')) {
    if (cStack_23d == '\0') {
      auVar3 = func_0x0044eaa0(0,puVar2,uVar1,&UNK_00cf7dad,0x1e);
    }
    else {
      auVar3 = func_0x0044eaa0(0,puVar2,uVar1,&UNK_00d09c23,0x2c);
    }
  }
  else {
    uStack_200 = uVar1;
    puStack_1d8 = puVar2;
    if (cStack_23f == '\0') {
      auVar4 = ZEXT816(0);
    }
    else {
      auVar4 = func_0x0044eaa0(0,0,0,&UNK_00cde293,0x10);
      auVar3._8_8_ = uStack_1f8;
      auVar3._0_8_ = uStack_1d0;
    }
    uStack_1f8 = auVar3._8_8_;
    uStack_1d0 = auVar3._0_8_;
    if (cStack_23e != '\0') {
      auVar4 = func_0x0044eaa0(0,auVar4._0_8_,auVar4._8_8_,&UNK_00cde2a3,0x10);
      auVar3._8_8_ = uStack_1f8;
      auVar3._0_8_ = uStack_1d0;
    }
    uStack_1f8 = auVar3._8_8_;
    uStack_1d0 = auVar3._0_8_;
    auVar3 = func_0x0044eaa0(0,puStack_1d8,uStack_200,auVar4._0_8_,auVar4._8_8_);
  }
  uStack_238 = auVar3._8_8_;
  uStack_1f0 = auVar3._0_8_;
  func_0x0046562b();
  uStack_190 = func_0x0040ab80(*(undefined8 *)(iStack_1e0 + 0x50),*(undefined8 *)(iStack_1e0 + 0x58)
                              );
  puStack_198 = &UNK_00c42c20;
  uStack_180 = func_0x0040ab80(uStack_1e8,uStack_218);
  puStack_188 = &UNK_00c42c20;
  uStack_170 = func_0x0040ab00(iStack_220);
  puStack_178 = &UNK_00c42420;
  uStack_160 = func_0x0040ab80(uStack_1d0,uStack_1f8);
  puStack_168 = &UNK_00c42c20;
  uStack_150 = func_0x0040ab00(uStack_210);
  puStack_158 = &UNK_00c42360;
  uStack_140 = func_0x0040ab80(uStack_1f0,uStack_238);
  puStack_148 = &UNK_00c42c20;
  auVar3 = func_0x004cc9c0(&UNK_00d532ed,0x9b,&puStack_198,6,6);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_1e0,&UNK_00d0be17,0x2d,
                  &UNK_00cff0d0,0x22);
  return;
}

