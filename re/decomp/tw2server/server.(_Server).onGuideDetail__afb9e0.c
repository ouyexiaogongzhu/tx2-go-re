
void func_afb9e0(undefined8 *param_1,int param_2,undefined8 param_3,undefined4 param_4,int param_5,
                int param_6,undefined8 param_7)

{
  int *piVar1;
  sdword *psVar2;
  int iVar3;
  undefined2 *extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  int iVar4;
  int unaff_R14;
  undefined1 auVar5 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000028;
  int iStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined1 auStack_2e0 [112];
  byte bStack_270;
  byte bStack_26f;
  undefined2 uStack_26e;
  undefined4 uStack_26c;
  uint uStack_268;
  uint uStack_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  int iStack_248;
  uint uStack_240;
  int iStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined8 uStack_220;
  undefined2 *puStack_218;
  undefined8 uStack_210;
  undefined8 *puStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined *puStack_1f0;
  undefined8 uStack_1e8;
  undefined *puStack_1e0;
  undefined8 uStack_1d8;
  undefined *puStack_1d0;
  undefined8 uStack_1c8;
  undefined *puStack_1c0;
  undefined8 uStack_1b8;
  undefined *puStack_1b0;
  undefined8 uStack_1a8;
  undefined *puStack_1a0;
  undefined8 uStack_198;
  undefined *puStack_190;
  undefined *puStack_188;
  undefined *puStack_180;
  undefined8 uStack_178;
  undefined *puStack_170;
  undefined8 uStack_168;
  undefined *puStack_160;
  undefined8 uStack_158;
  undefined *puStack_150;
  undefined8 uStack_148;
  undefined *puStack_140;
  undefined8 uStack_138;
  undefined *puStack_130;
  undefined8 uStack_128;
  undefined *puStack_120;
  undefined8 uStack_118;
  undefined *puStack_110;
  undefined8 uStack_108;
  undefined *puStack_100;
  undefined8 uStack_f8;
  undefined *puStack_f0;
  undefined8 uStack_e8;
  undefined *puStack_e0;
  undefined8 uStack_d8;
  undefined *puStack_d0;
  undefined8 uStack_c8;
  undefined *puStack_c0;
  undefined8 uStack_b8;
  undefined *puStack_b0;
  undefined8 uStack_a8;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  iStack0000000000000028 = param_5;
  iStack0000000000000030 = param_6;
  uStack0000000000000038 = param_7;
  while (auStack_2e0 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_26c = param_4;
  uStack_220 = param_3;
  auVar5 = func_0x00afa140(param_3);
  iVar3 = auVar5._8_8_;
  puStack_208 = auVar5._0_8_;
  if (puStack_208 == (undefined8 *)0x0) {
    return;
  }
  piVar1 = (int *)puStack_208[0x12];
  if ((((puStack_208[0x13] == 0xb) && (*piVar1 == 0x73614d6c6c696b53)) &&
      ((short)piVar1[1] == 0x6574)) && (*(char *)((int)piVar1 + 10) == 'r')) {
    func_0x00b14f80(puStack0000000000000008,iStack0000000000000010,puStack_208,uStack_26c,
                    iStack0000000000000028,iStack0000000000000030,uStack0000000000000038);
    return;
  }
  if (((iStack0000000000000030 == 4) && (puStack_208[2] == 9)) &&
     ((*(int *)puStack_208[1] == -0x441b7e7f165f431c && ((char)((int *)puStack_208[1])[1] == -0x67))
     )) {
    psVar2 = (sdword *)puStack_208[8];
    if (((puStack_208[9] == 6) &&
        (((*psVar2 == -0x1968731b && ((short)psVar2[1] == -0x686a)) ||
         ((*psVar2 == -0x1968721b && ((short)psVar2[1] == -0x686a)))))) ||
       (((puStack_208[9] == 6 && (*psVar2 == -0x19555b1b)) && ((short)psVar2[1] == -0x686a)))) {
      uStack_1c8 = func_0x0040ab80(puStack_208[8],puStack_208[9]);
      puStack_1d0 = &UNK_00c42c20;
      uStack_1b8 = func_0x0040ab00(*puStack_208);
      puStack_1c0 = &UNK_00c42360;
      uStack_1a8 = func_0x0040aa80(uStack_26c);
      puStack_1b0 = &UNK_00c423e0;
      auVar5 = func_0x004cc9c0(&UNK_00d54107,0x9f,&puStack_1d0,3,3);
      func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
      func_a55320(puStack0000000000000008,iStack0000000000000010,puStack_208,uStack_26c);
      return;
    }
    uStack_1e8 = func_0x0040ab80(puStack_208[8],puStack_208[9]);
    puStack_1f0 = &UNK_00c42c20;
    uStack_1d8 = func_0x0040ab00(*puStack_208);
    puStack_1e0 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00d412d4,0x6e,&puStack_1f0,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  if (iVar3 == 0) {
    return;
  }
  if (iStack0000000000000030 != 6) {
    uStack_198 = func_0x0040ab00(iStack0000000000000030);
    puStack_1a0 = &UNK_00c42360;
    puStack_190 = &UNK_00c42360;
    puStack_188 = &UNK_0100fe00;
    uStack_178 = func_0x0040ac20(iStack0000000000000028,iStack0000000000000030,
                                 uStack0000000000000038);
    puStack_180 = &UNK_00c40180;
    uStack_168 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_170 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d2d670,0x53,&puStack_1a0,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  bStack_270 = *(byte *)(iStack0000000000000028 + 4);
  bStack_26f = *(byte *)(iStack0000000000000028 + 5);
  iVar4 = (uint)bStack_270 * 0x30 + (uint)bStack_26f;
  if (*(int *)(iVar3 + 0x58) <= iVar4) {
    uStack_228 = *(undefined8 *)(iVar3 + 0x58);
    func_0x00465630();
    uStack_158 = func_0x0040ab00((uint)bStack_270);
    puStack_160 = &UNK_00c42360;
    uStack_148 = func_0x0040ab00(bStack_26f);
    puStack_150 = &UNK_00c42360;
    uStack_138 = func_0x0040ab00(uStack_228);
    puStack_140 = &UNK_00c42360;
    uStack_128 = func_0x0040ab00(uStack_220);
    puStack_130 = &UNK_00c42360;
    uStack_118 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_120 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d36dc1,0x5e,&puStack_160,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  uStack_230 = *(undefined8 *)(*(int *)(iVar3 + 0x50) + iVar4 * 8);
  iVar3 = func_0x007e8160();
  if (iVar3 == 0) {
    uStack_1c8 = func_0x0040ab00(uStack_230);
    puStack_1d0 = &UNK_00c42360;
    uStack_1b8 = func_0x0040ab00(uStack_220);
    puStack_1c0 = &UNK_00c42360;
    uStack_1a8 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1b0 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d303d3,0x56,&puStack_1d0,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  func_0x00465630();
  func_0x00a22660();
  func_0x00465962();
  func_0x00465962();
  auVar5 = func_0x0080d540();
  iStack_238 = auVar5._8_8_;
  uStack_200 = auVar5._0_8_;
  uStack_220 = *puStack_208;
  uStack_240 = iStack_238 + 4;
  puStack_218 = (undefined2 *)func_0x0044af40(&UNK_00c42ea0,0,uStack_240);
  uStack_26e = (undefined2)uStack_220;
  uStack_260 = uStack_240;
  if (uStack_240 < 2) {
    puStack_218 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puStack_218,0,uStack_240,2);
    uStack_260 = extraout_RCX;
  }
  *puStack_218 = uStack_26e;
  if (uStack_260 < 4) {
    func_0x0044b020(&UNK_00c42ea0,puStack_218,2,uStack_260,4);
    iVar3 = extraout_RBX + 2;
    puStack_218 = extraout_RAX;
    uStack_260 = extraout_RCX_00;
  }
  else {
    iVar3 = 4;
  }
  *(byte *)(puStack_218 + 1) = bStack_270;
  *(byte *)((int)puStack_218 + 3) = bStack_26f;
  uStack_268 = iVar3 + iStack_238;
  if (uStack_260 < uStack_268) {
    iStack_248 = iVar3;
    puStack_218 = (undefined2 *)func_0x0044b020(&UNK_00c42ea0,puStack_218,iVar3);
    iVar3 = iStack_248;
    uStack_260 = extraout_RCX_01;
  }
  func_0x00465cc0(iVar3 + (int)puStack_218,uStack_200,iStack_238);
  func_0x00803a60(0xffffff83,uStack_26c,puStack_218,uStack_268,uStack_260,0,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX_00,extraout_RBX_00,extraout_RCX_02,
                  iStack0000000000000010);
  uStack_258 = extraout_RBX_01;
  uStack_250 = extraout_RCX_03;
  uStack_210 = extraout_RAX_01;
  auVar5 = func_0x007e6680(uStack_230);
  uStack_220 = auVar5._8_8_;
  uStack_1f8 = auVar5._0_8_;
  func_0x00465626();
  uStack_108 = func_0x0040ab00(*puStack_208);
  puStack_110 = &UNK_00c42360;
  uStack_f8 = func_0x0040ab00(bStack_270);
  puStack_100 = &UNK_00c42360;
  uStack_e8 = func_0x0040ab00(bStack_26f);
  puStack_f0 = &UNK_00c42360;
  uStack_d8 = func_0x0040ab00(uStack_230);
  puStack_e0 = &UNK_00c42360;
  uStack_c8 = func_0x0040ab80(uStack_1f8,uStack_220);
  puStack_d0 = &UNK_00c42c20;
  uStack_b8 = func_0x0040ab00(uStack_258);
  puStack_c0 = &UNK_00c42360;
  uStack_a8 = func_0x0040aa80(uStack_26c);
  puStack_b0 = &UNK_00c423e0;
  auVar5 = func_0x004cc9c0(&UNK_00d27836,0x4d,&puStack_110,7,7);
  func_0x0096a500(puStack0000000000000008,uStack_210,uStack_258,uStack_250,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar5._0_8_,auVar5._8_8_,0);
  return;
}

