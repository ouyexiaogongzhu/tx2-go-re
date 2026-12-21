
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a31d80(undefined8 *param_1,int param_2,undefined8 *param_3,undefined4 param_4)

{
  bool bVar1;
  int iVar2;
  char cVar3;
  undefined4 uVar4;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined1 (*pauVar5) [16];
  undefined8 *puVar6;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  int iVar7;
  undefined8 uVar8;
  char extraout_BL;
  char extraout_BL_00;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  int extraout_RDI;
  int iVar9;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar10 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 *puStack0000000000000018;
  int iStack_290;
  undefined8 uStack_288;
  undefined8 uStack_280;
  undefined8 uStack_278;
  undefined8 uStack_270;
  undefined8 uStack_268;
  int iStack_260;
  undefined *puStack_258;
  undefined8 uStack_250;
  undefined *puStack_248;
  undefined8 uStack_240;
  undefined *puStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined *puStack_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined *puStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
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
  undefined8 uStack_158;
  undefined *puStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_128;
  undefined *puStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined4 uStack_108;
  undefined4 uStack_104;
  undefined4 uStack_100;
  undefined4 uStack_fc;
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
  undefined *puStack_80;
  undefined *puStack_78;
  undefined *puStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined *puStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  puStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  while (&iStack_290 <= *(int **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  if (tx2_internal_config_MentorDialogEnabled == '\0') {
    uStack_1c0 = func_0x0040ab00(*puStack0000000000000018);
    puStack_1c8 = &UNK_00c42360;
    uStack_1b0 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
    puStack_1b8 = &UNK_00c42c20;
    uStack_1a0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_1a8 = &UNK_00c42c20;
    auVar10 = func_0x004cc9c0(&UNK_00d238fb,0x49,&puStack_1c8,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar10._0_8_,auVar10._8_8_);
    return;
  }
  iStack_260 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_260 == 0)) {
    uStack_240 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_248 = &UNK_00c42c20;
    uStack_230 = func_0x0040ab00(*puStack0000000000000018);
    puStack_238 = &UNK_00c42360;
    auVar10 = func_0x004cc9c0(&UNK_00d1bcb5,0x3f,&puStack_248,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar10._0_8_,auVar10._8_8_);
    return;
  }
  if (puStack0000000000000018 == (undefined8 *)0x0) {
    bVar1 = false;
  }
  else {
    uStack_268 = puStack0000000000000018[3];
    iStack_290 = puStack0000000000000018[4];
    iVar2 = 1;
    iVar9 = extraout_RDI;
    while (iVar7 = iVar2, iVar7 < 9) {
      puVar6 = (undefined8 *)
               func_0x004111e0(&UNK_00c58b20,_tx2_internal_config_SchoolNames,iVar7,iVar9,iStack_290
                              );
      if ((puVar6[1] == iStack_290) && (cVar3 = func_0x004029c0(*puVar6,uStack_268), cVar3 != '\0'))
      break;
      iVar9 = iVar7;
      iVar2 = iVar7 + 1;
    }
    bVar1 = iVar7 < 9;
  }
  if (!bVar1) {
    uStack_190 = func_0x0040ab00(*puStack0000000000000018);
    puStack_198 = &UNK_00c42360;
    uStack_180 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
    puStack_188 = &UNK_00c42c20;
    uStack_170 = func_0x0040ab80(puStack0000000000000018[3],puStack0000000000000018[4]);
    puStack_178 = &UNK_00c42c20;
    uStack_160 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_168 = &UNK_00c42c20;
    auVar10 = func_0x004cc9c0(&UNK_00d26719,0x4c,&puStack_198,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar10._0_8_,auVar10._8_8_);
    uStack_250 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
    puStack_258 = &UNK_00c42c20;
    auVar10 = func_0x004cc9c0(&UNK_00d1371c,0x35,&puStack_258,1,1);
    func_0x00987160(puStack0000000000000008,iStack0000000000000010,iStack_260,0,0,&UNK_00cd2f81,6,
                    auVar10._0_8_,auVar10._8_8_);
    return;
  }
  uVar4 = func_0x00a31880(iStack_260);
  uStack_278 = extraout_RBX;
  auVar10 = func_0x00a31b40(iStack_260,puStack0000000000000018,uVar4,extraout_RBX,extraout_RCX);
  uStack_228 = 2;
  puStack_220 = &UNK_00cd33b9;
  uStack_218 = 6;
  uStack_210 = 3;
  if ((byte)uVar4 == 0) {
    uStack_1f8 = 2;
    puStack_1f0 = &UNK_00cd33b9;
    uStack_1e8 = 6;
    uStack_1e0 = 3;
    uVar8 = 1;
    puVar6 = &uStack_1f8;
  }
  else {
    uStack_208 = in_XMM15_Qa;
    uStack_200 = in_XMM15_Qb;
    auVar10 = func_0x0046562b();
    uStack_158 = 1;
    puStack_150 = &UNK_00cd96eb;
    uStack_148 = 0xc;
    uStack_140 = 2;
    uStack_128 = uStack_228;
    puStack_120 = puStack_220;
    uStack_118 = uStack_218;
    uStack_110 = uStack_210;
    uStack_108 = (undefined4)uStack_208;
    uStack_104 = uStack_208._4_4_;
    uStack_100 = (undefined4)uStack_200;
    uStack_fc = uStack_200._4_4_;
    uVar8 = 2;
    puVar6 = &uStack_158;
  }
  func_0x0080b4e0(*(undefined8 *)(iStack_260 + 0x18),param_4,auVar10._0_8_,auVar10._8_8_,2,puVar6,
                  uVar8,uVar8,0,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX,extraout_RBX_00,extraout_RCX_00,
                  iStack0000000000000010);
  uStack_288 = *(undefined8 *)(iStack_260 + 0x2c8);
  uStack_270 = extraout_RAX_00;
  pauVar5 = (undefined1 (*) [16])
            func_0x00411380(&UNK_00c58b20,_tx2_internal_config_SchoolNames,uStack_288);
  auVar10 = *pauVar5;
  if (extraout_BL_00 == '\0') {
    uStack_250 = func_0x0040ab00(uStack_288);
    puStack_258 = &UNK_00c42360;
    auVar10 = func_0x004cc9c0(&UNK_00cd6fa4,10,&puStack_258,1,1);
  }
  uStack_280 = auVar10._0_8_;
  func_0x004655f8();
  uStack_f0 = func_0x0040ab80(*(undefined8 *)(iStack_260 + 0x50),*(undefined8 *)(iStack_260 + 0x58))
  ;
  puStack_f8 = &UNK_00c42c20;
  uStack_e0 = func_0x0040ab00(*(undefined8 *)(iStack_260 + 0x2d0));
  puStack_e8 = &UNK_00c42360;
  uStack_d0 = func_0x0040ab00(*(undefined8 *)(iStack_260 + 0x2c8));
  puStack_d8 = &UNK_00c42360;
  uStack_c0 = func_0x0040ab80(uStack_280,auVar10._8_8_);
  puStack_c8 = &UNK_00c42c20;
  uStack_b0 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
  puStack_b8 = &UNK_00c42c20;
  uStack_a0 = func_0x0040ab00(*puStack0000000000000018);
  puStack_a8 = &UNK_00c42360;
  uStack_90 = func_0x0040ab80(puStack0000000000000018[3],puStack0000000000000018[4]);
  puStack_98 = &UNK_00c42c20;
  puStack_88 = &UNK_00c42ea0;
  puStack_80 = &runtime_staticuint64s + (uint)tx2_internal_config_AvatarCMNpcDialogMsgID * 8;
  puStack_78 = &UNK_00c42360;
  puStack_70 = &UNK_0100fbe0;
  uStack_60 = func_0x0040ab00(uVar8);
  puStack_68 = &UNK_00c42360;
  puStack_58 = &UNK_00c40d60;
  puStack_50 = &runtime_staticuint64s + (uint)(byte)uVar4 * 8;
  uStack_40 = func_0x0040ab80(uStack_278,extraout_RCX);
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab00(extraout_RBX_01);
  puStack_38 = &UNK_00c42360;
  uStack_20 = func_0x0040aa80(param_4);
  puStack_28 = &UNK_00c423e0;
  uStack_10 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                              *(undefined8 *)(iStack0000000000000010 + 200));
  puStack_18 = &UNK_00c42c20;
  auVar10 = func_0x004cc9c0(&UNK_00d5491f,0xa0,&puStack_f8,0xf,0xf);
  func_0x0096a500(puStack0000000000000008,uStack_270,extraout_RBX_01,extraout_RCX_01,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar10._0_8_,auVar10._8_8_,0);
  return;
}

