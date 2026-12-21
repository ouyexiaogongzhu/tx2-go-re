
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9ce900(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined4 param_7)

{
  undefined8 extraout_RAX;
  char extraout_CL;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 uVar1;
  char extraout_BL;
  char extraout_BL_00;
  undefined8 extraout_RBX;
  undefined *puVar2;
  char extraout_DIL;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined8 uStack_318;
  undefined1 auStack_298 [33];
  char cStack_277;
  char cStack_276;
  char cStack_275;
  undefined4 uStack_274;
  undefined8 uStack_270;
  undefined8 uStack_268;
  int iStack_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  int iStack_228;
  undefined *puStack_220;
  undefined *puStack_218;
  undefined8 uStack_210;
  undefined *puStack_208;
  undefined8 uStack_200;
  undefined *puStack_1f8;
  undefined8 uStack_1f0;
  undefined *puStack_1e8;
  undefined8 uStack_1e0;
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
  while (auStack_298 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  uStack_274 = param_7;
  uStack_240 = param_3;
  iStack_228 = func_0x009cbd40();
  cStack_277 = extraout_DIL;
  cStack_276 = extraout_CL;
  cStack_275 = extraout_BL;
  uStack_210 = func_0x0040ab00(uStack_240);
  puStack_218 = &UNK_00c42360;
  auVar3 = func_0x004cc9c0(&UNK_00cd0a6f,3,&puStack_218,1,1);
  uStack_258 = auVar3._8_8_;
  uStack_230 = auVar3._0_8_;
  func_0x00465619();
  func_0x007ddc00(uStack_240);
  uStack_a0 = uStack_318;
  func_0x00465962();
  uStack_138 = uStack_a0;
  func_0x00465962();
  if (extraout_BL_00 == '\0') {
    uStack_130 = uStack_230;
    uStack_128 = uStack_258;
  }
  uStack_258 = uStack_128;
  uStack_230 = uStack_130;
  if (iStack_228 == 0) {
    uStack_200 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_208 = &UNK_00c42c20;
    uStack_1f0 = func_0x0040ab80(uStack_230,uStack_258);
    puStack_1f8 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d36f39,0x5e,&puStack_208,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  if (DAT_01980fa9 == '\0') {
    uStack_200 = func_0x0040ab80(*(undefined8 *)(iStack_228 + 0x50),
                                 *(undefined8 *)(iStack_228 + 0x58));
    puStack_208 = &UNK_00c42c20;
    uStack_1f0 = func_0x0040ab80(uStack_230,uStack_258);
    puStack_1f8 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d33c08,0x5a,&puStack_208,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  if (*(int *)(iStack_228 + 0x10) == 0) {
    uStack_268 = 0;
  }
  else {
    uStack_268 = *(undefined8 *)(*(int *)(iStack_228 + 0x10) + 0xd0);
  }
  func_0x00523200();
  iStack_260 = func_0x009d1140(_tx2_internal_server_dakBids,uStack_240,
                               *(undefined8 *)(iStack_228 + 0x50),*(undefined8 *)(iStack_228 + 0x58)
                               ,uStack_268,extraout_RAX,extraout_RBX,extraout_RCX);
  if (0 < iStack_260) {
    uStack_250 = extraout_RCX_00;
    func_0x00465630();
    uStack_1e0 = func_0x0040ab80(*(undefined8 *)(iStack_228 + 0x50),
                                 *(undefined8 *)(iStack_228 + 0x58));
    puStack_1e8 = &UNK_00c42c20;
    uStack_1d0 = func_0x0040ab80(uStack_230,uStack_258);
    puStack_1d8 = &UNK_00c42c20;
    uStack_1c0 = func_0x0040ab00(iStack_260);
    puStack_1c8 = &UNK_00c42360;
    uStack_1b0 = func_0x0040ab00(uStack_250);
    puStack_1b8 = &UNK_00c42360;
    uStack_1a0 = func_0x0040ab00(*(undefined8 *)(iStack_228 + 0x148));
    puStack_1a8 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00d3105d,0x57,&puStack_1e8,5,5);
    func_0x009d17e0(puStack0000000000000008,iStack0000000000000010,iStack_228,iStack_260,
                    auVar3._0_8_,auVar3._8_8_);
    uStack_210 = func_0x0040ab00(iStack_260);
    puStack_218 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00cfaed9,0x1f,&puStack_218,1,1);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_228,auVar3._0_8_,
                    auVar3._8_8_,&UNK_00cf6562,0x1c);
    return;
  }
  uVar1 = 0x11;
  if (cStack_275 != '\0') {
    uVar1 = 0x12;
  }
  puVar2 = &UNK_00ce19ab;
  if (cStack_275 != '\0') {
    puVar2 = &UNK_00ce34a0;
  }
  if ((cStack_276 == '\0') && (cStack_277 == '\0')) {
    if (cStack_275 == '\0') {
      auVar3 = func_0x0044eaa0(0,puVar2,uVar1,&UNK_00cf7dad,0x1e);
    }
    else {
      auVar3 = func_0x0044eaa0(0,puVar2,uVar1,&UNK_00d09c23,0x2c);
    }
  }
  else {
    uStack_248 = uVar1;
    puStack_220 = puVar2;
    if (cStack_276 == '\0') {
      auVar3 = ZEXT816(0);
    }
    else {
      auVar3 = func_0x0044eaa0(0,0,0,&UNK_00cde293,0x10);
    }
    if (cStack_277 != '\0') {
      auVar3 = func_0x0044eaa0(0,auVar3._0_8_,auVar3._8_8_,&UNK_00cde2a3,0x10);
    }
    auVar3 = func_0x0044eaa0(0,puStack_220,uStack_248,auVar3._0_8_,auVar3._8_8_);
  }
  uStack_270 = auVar3._8_8_;
  uStack_238 = auVar3._0_8_;
  func_0x0046562b();
  uStack_190 = func_0x0040ab80(*(undefined8 *)(iStack_228 + 0x50),*(undefined8 *)(iStack_228 + 0x58)
                              );
  puStack_198 = &UNK_00c42c20;
  uStack_180 = func_0x0040ab80(uStack_230,uStack_258);
  puStack_188 = &UNK_00c42c20;
  uStack_170 = func_0x0040ab00(uStack_240);
  puStack_178 = &UNK_00c42360;
  uStack_160 = func_0x0040aa80(uStack_274);
  puStack_168 = &UNK_00c423e0;
  uStack_150 = func_0x0040ab00(uStack0000000000000028);
  puStack_158 = &UNK_00c42360;
  uStack_140 = func_0x0040ab80(uStack_238,uStack_270);
  puStack_148 = &UNK_00c42c20;
  auVar3 = func_0x004cc9c0(&UNK_00d4beb5,0x84,&puStack_198,6,6);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_228,&UNK_00d08a82,0x2a,
                  &UNK_00cf6562,0x1c);
  return;
}

