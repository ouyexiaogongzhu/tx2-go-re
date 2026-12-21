
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9c0900(undefined8 *param_1,int param_2,undefined8 param_3,int param_4,int param_5)

{
  undefined8 extraout_RAX;
  int extraout_RAX_00;
  int extraout_RAX_01;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  undefined8 uVar1;
  char extraout_BL;
  char extraout_BL_00;
  char extraout_BL_01;
  char extraout_BL_02;
  char cVar2;
  char extraout_BL_03;
  undefined8 extraout_RBX;
  int iVar3;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 *extraout_RSI;
  undefined8 *extraout_RSI_00;
  undefined8 *puVar4;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 extraout_RDI_01;
  undefined8 extraout_RDI_02;
  undefined8 uVar5;
  int unaff_R14;
  uint in_XMM15_Qa;
  uint in_XMM15_Qb;
  undefined1 auVar6 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000020;
  int iStack0000000000000028;
  undefined8 uStack_400;
  undefined1 auStack_380 [34];
  char cStack_35e;
  char cStack_35d;
  dword dStack_35c;
  dword dStack_358;
  dword dStack_354;
  int iStack_350;
  uint uStack_348;
  uint uStack_340;
  undefined8 uStack_338;
  undefined8 uStack_330;
  uint uStack_328;
  uint uStack_320;
  undefined8 uStack_318;
  int iStack_2f8;
  undefined8 uStack_2f0;
  int iStack_2e8;
  undefined8 uStack_2e0;
  undefined8 *puStack_2d8;
  undefined *puStack_2d0;
  undefined8 uStack_2c8;
  undefined *puStack_2c0;
  undefined8 uStack_2b8;
  undefined *puStack_2b0;
  undefined8 uStack_2a8;
  undefined *puStack_2a0;
  undefined8 uStack_298;
  undefined *puStack_290;
  undefined8 uStack_288;
  undefined *puStack_280;
  undefined8 uStack_278;
  undefined *puStack_270;
  undefined8 uStack_268;
  undefined *puStack_260;
  undefined8 uStack_258;
  undefined *puStack_250;
  undefined8 uStack_248;
  undefined *puStack_240;
  undefined *puStack_238;
  uint uStack_230;
  uint uStack_228;
  uint uStack_220;
  uint uStack_218;
  uint uStack_210;
  uint uStack_208;
  uint uStack_200;
  uint uStack_1f8;
  uint uStack_1f0;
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
  int iStack_198;
  uint *puStack_190;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 auStack_a0 [19];
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  iStack0000000000000028 = param_5;
  iStack0000000000000020 = param_4;
  while (auStack_380 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  uStack_318 = param_3;
  iStack_2e8 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_2e8 == 0)) {
    uStack_2c8 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_2d0 = &UNK_00c42c20;
    auVar6 = func_0x004cc9c0(&UNK_00d49493,0x7d,&puStack_2d0,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    return;
  }
  if (iStack0000000000000028 < 10) {
    uStack_2b8 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_2c0 = &UNK_00c42c20;
    uStack_2a8 = func_0x0040ab00(iStack0000000000000028);
    puStack_2b0 = &UNK_00c42360;
    auVar6 = func_0x004cc9c0(&UNK_00d420a0,0x6f,&puStack_2c0,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    return;
  }
  uStack_320 = (uint)*(ushort *)(iStack0000000000000020 + 4);
  dStack_354 = *(dword *)(iStack0000000000000020 + 6);
  func_0x00465619();
  dStack_358 = func_0x007ddc00(uStack_318);
  auStack_a0[0] = uStack_400;
  cStack_35e = extraout_BL_00;
  func_0x00465962();
  uStack_138 = auStack_a0[0];
  func_0x00465962();
  puStack_2d8 = (undefined8 *)func_0x0040d440(&UNK_00cb5a80);
  func_0x00465619();
  dStack_35c = func_0x007ddc00(uStack_320);
  auStack_a0[0] = uStack_400;
  func_0x00465962();
  if (_runtime_writeBarrier == 0) {
    *puStack_2d8 = auStack_a0[0];
    func_0x00465962();
    cVar2 = extraout_BL_02;
  }
  else {
    cStack_35d = extraout_BL_01;
    func_0x004137a0(&UNK_00cb5a80,puStack_2d8,auStack_a0);
    cVar2 = cStack_35d;
  }
  if ((cStack_35e == '\0') || (cVar2 == '\0')) {
    uStack_298 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_2a0 = &UNK_00c42c20;
    uStack_288 = func_0x0040ab00(uStack_318);
    puStack_290 = &UNK_00c42360;
    uStack_278 = func_0x0040ab00(uStack_320);
    puStack_280 = &UNK_00c42360;
    auVar6 = func_0x004cc9c0(&UNK_00d34983,0x5b,&puStack_2a0,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    return;
  }
  if (DAT_01980f02 == '\0') {
    uStack_268 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                 *(undefined8 *)(iStack_2e8 + 0x58));
    puStack_270 = &UNK_00c42c20;
    uStack_258 = func_0x0040ab80(uStack_130,uStack_128);
    puStack_260 = &UNK_00c42c20;
    uStack_248 = func_0x0040ab80(puStack_2d8[1],puStack_2d8[2]);
    puStack_250 = &UNK_00c42c20;
    puStack_238 = (undefined *)func_0x0040ab00(dStack_354);
    puStack_240 = &UNK_00c42360;
    auVar6 = func_0x004cc9c0(&UNK_00d4f958,0x90,&puStack_270,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    return;
  }
  uStack_340 = func_0x007de4c0(uStack_318,uStack_320);
  if (extraout_BL_03 == '\0') {
    uStack_298 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                 *(undefined8 *)(iStack_2e8 + 0x58));
    puStack_2a0 = &UNK_00c42c20;
    uStack_288 = func_0x0040ab80(uStack_130,uStack_128);
    puStack_290 = &UNK_00c42c20;
    uStack_278 = func_0x0040ab80(puStack_2d8[1],puStack_2d8[2]);
    puStack_280 = &UNK_00c42c20;
    auVar6 = func_0x004cc9c0(&UNK_00d4ddb3,0x8a,&puStack_2a0,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_2e8,&UNK_00cf99cd,0x1e,
                    &UNK_00cf1762,0x19);
    return;
  }
  uStack_328 = (uint)*(dword *)(iStack_2e8 + 0x94);
  uStack_230 = in_XMM15_Qa;
  uStack_228 = in_XMM15_Qa;
  uStack_220 = in_XMM15_Qb;
  uStack_218 = in_XMM15_Qa;
  uStack_210 = in_XMM15_Qb;
  uStack_208 = in_XMM15_Qa;
  uStack_200 = in_XMM15_Qb;
  uStack_1f8 = in_XMM15_Qa;
  uStack_1f0 = in_XMM15_Qb;
  func_0x0046562b(uStack_340,_tx2_internal_looks_Birthplaces,extraout_RCX,&puStack_1b8);
  func_0x0040f3a0(&UNK_00c590c0,extraout_RBX,&iStack_198);
  do {
    if (iStack_198 == 0) {
      uStack_348 = 0;
LAB_009c1155:
      if (dStack_35c != dStack_358) {
        func_0x00465630();
        uStack_1e0 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                     *(undefined8 *)(iStack_2e8 + 0x58));
        puStack_1e8 = &UNK_00c42c20;
        uStack_1d0 = func_0x0040ab80(uStack_130,uStack_128);
        puStack_1d8 = &UNK_00c42c20;
        uStack_1c0 = func_0x0040aa80(dStack_358);
        puStack_1c8 = &UNK_00c42e20;
        uStack_1b0 = func_0x0040ab80(puStack_2d8[1],puStack_2d8[2]);
        puStack_1b8 = &UNK_00c42c20;
        uStack_1a0 = func_0x0040aa80(dStack_35c);
        puStack_1a8 = &UNK_00c42e20;
        auVar6 = func_0x004cc9c0(&UNK_00d638d9,0x104,&puStack_1e8,5,5);
        uStack_328 = auVar6._8_8_;
        uStack_2e0 = auVar6._0_8_;
        uStack_2b8 = func_0x0040ab00(uStack_318);
        puStack_2c0 = &UNK_00c42360;
        uStack_2a8 = func_0x0040ab00(uStack_320);
        puStack_2b0 = &UNK_00c42360;
        auVar6 = func_0x004c9b40(&UNK_00d035ff,0x26,&puStack_2c0,2,2);
        func_0x00530f60(*puStack0000000000000008,uStack_2e0,uStack_328,auVar6._0_8_,auVar6._8_8_);
        func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_2e8,&UNK_00d08aac,0x2a
                        ,&UNK_00cebf48,0x16);
        return;
      }
      if (uStack_348 == 0) {
        uStack_2b8 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                     *(undefined8 *)(iStack_2e8 + 0x58));
        puStack_2c0 = &UNK_00c42c20;
        uStack_2a8 = func_0x0040aa80(*(undefined4 *)(iStack_2e8 + 0x94));
        puStack_2b0 = &UNK_00c42e20;
        auVar6 = func_0x004cc9c0(&UNK_00d4c671,0x85,&puStack_2c0,2,2);
        func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
      }
      else if (uStack_348 != dStack_35c) {
        func_0x00465630();
        uStack_1e0 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                     *(undefined8 *)(iStack_2e8 + 0x58));
        puStack_1e8 = &UNK_00c42c20;
        uStack_1d0 = func_0x0040ab00(uStack_348);
        puStack_1d8 = &UNK_00c42360;
        uStack_1c0 = func_0x0040ab80(uStack_130,uStack_128);
        puStack_1c8 = &UNK_00c42c20;
        uStack_1b0 = func_0x0040aa80(dStack_35c);
        puStack_1b8 = &UNK_00c42e20;
        uStack_1a0 = func_0x0040ab80(puStack_2d8[1],puStack_2d8[2]);
        puStack_1a8 = &UNK_00c42c20;
        auVar6 = func_0x004cc9c0(&UNK_00d63ae1,0x105,&puStack_1e8,5,5);
        uStack_318 = auVar6._8_8_;
        uStack_2e0 = auVar6._0_8_;
        uStack_2b8 = func_0x0040ab00(uStack_348);
        puStack_2c0 = &UNK_00c42360;
        uStack_2a8 = func_0x0040aa80(dStack_35c);
        puStack_2b0 = &UNK_00c42e20;
        auVar6 = func_0x004c9b40(&UNK_00d0a9e3,0x2c,&puStack_2c0,2,2);
        func_0x00530f60(*puStack0000000000000008,uStack_2e0,uStack_318,auVar6._0_8_,auVar6._8_8_);
        func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_2e8,&UNK_00d08a2e,0x2a
                        ,&UNK_00cebf48,0x16);
        return;
      }
      if (uStack_340 != dStack_354) {
        uStack_298 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                     *(undefined8 *)(iStack_2e8 + 0x58));
        puStack_2a0 = &UNK_00c42c20;
        uStack_288 = func_0x0040ab00(dStack_354);
        puStack_290 = &UNK_00c42360;
        uStack_278 = func_0x0040ab00(uStack_340);
        puStack_280 = &UNK_00c42360;
        auVar6 = func_0x004cc9c0(&UNK_00d4f718,0x90,&puStack_2a0,3,3);
        func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
      }
      if (*(int *)(iStack_2e8 + 0x148) < (int)uStack_340) {
        uStack_298 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                     *(undefined8 *)(iStack_2e8 + 0x58));
        puStack_2a0 = &UNK_00c42c20;
        uStack_288 = func_0x0040ab00(*(undefined8 *)(iStack_2e8 + 0x148));
        puStack_290 = &UNK_00c42360;
        uStack_278 = func_0x0040ab00(uStack_340);
        puStack_280 = &UNK_00c42360;
        auVar6 = func_0x004cc9c0(&UNK_00d1f6a3,0x44,&puStack_2a0,3,3);
        func_0x00530e00(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_);
        uStack_2c8 = func_0x0040ab00(uStack_340);
        puStack_2d0 = &UNK_00c42360;
        auVar6 = func_0x004cc9c0(&UNK_00d09a45,0x2b,&puStack_2d0,1,1);
        func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_2e8,auVar6._0_8_,
                        auVar6._8_8_,&UNK_00cf177b,0x19);
        return;
      }
      func_0x009bb9e0(puStack_2d8);
      iVar3 = *(int *)(iStack_2e8 + 0x148) - uStack_340;
      *(int *)(iStack_2e8 + 0x148) = iVar3;
      func_0x00811320(*(undefined8 *)(iStack_2e8 + 0x18),iVar3,0);
      func_0x00978500(puStack0000000000000008,extraout_RAX,extraout_RBX_00,extraout_RCX_00,
                      iStack0000000000000010);
      uVar1 = extraout_RCX_01;
      uVar5 = extraout_RDI;
      if (extraout_RAX_00 != 0) {
        uStack_338 = extraout_RBX_01;
        uStack_330 = extraout_RCX_01;
        iStack_2f8 = extraout_RAX_00;
        uStack_268 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                     *(undefined8 *)(iStack_2e8 + 0x58));
        puStack_270 = &UNK_00c42c20;
        uStack_258 = func_0x0040ab00(uStack_340);
        puStack_260 = &UNK_00c42360;
        uStack_248 = func_0x0040ab00(*(undefined8 *)(iStack_2e8 + 0x148));
        puStack_250 = &UNK_00c42360;
        puStack_240 = &UNK_00c42360;
        puStack_238 = &UNK_01010100;
        auVar6 = func_0x004cc9c0(&UNK_00d18aa9,0x3b,&puStack_270,4,4);
        func_0x0096a500(puStack0000000000000008,iStack_2f8,uStack_338,uStack_330,
                        *(undefined8 *)(iStack0000000000000010 + 0x28),auVar6._0_8_,auVar6._8_8_,0);
        uVar1 = extraout_RCX_02;
        uVar5 = extraout_RDI_00;
      }
      puVar4 = puStack0000000000000008;
      if (0 < *(int *)(iStack0000000000000010 + 0xd0)) {
        uVar5 = 0;
        if (puStack0000000000000008[1] != 0) {
          func_0x00778960(*(undefined8 *)(puStack0000000000000008[1] + 0x10),
                          *(int *)(iStack0000000000000010 + 0xd0),
                          *(undefined8 *)(iStack_2e8 + 0x148));
          uVar1 = extraout_RCX_03;
          puVar4 = extraout_RSI;
          uVar5 = extraout_RDI_01;
          if (extraout_RAX_01 != 0) {
            iStack_350 = extraout_RAX_01;
            uStack_2f0 = extraout_RBX_02;
            uStack_2c8 = func_0x0040ab80(*(undefined8 *)(iStack_2e8 + 0x50),
                                         *(undefined8 *)(iStack_2e8 + 0x58));
            puStack_2d0 = &UNK_00c42c20;
            auVar6 = func_0x004cc9c0(&UNK_00d2f411,0x55,&puStack_2d0,1,1);
            func_0x00530f60(*puStack0000000000000008,auVar6._0_8_,auVar6._8_8_,iStack_350,uStack_2f0
                           );
            uVar1 = extraout_RCX_04;
            puVar4 = extraout_RSI_00;
            uVar5 = extraout_RDI_02;
          }
        }
      }
      uStack_298 = func_0x0040ab80(uStack_130,uStack_128,uVar1,uVar5,puVar4);
      puStack_2a0 = &UNK_00c42c20;
      uStack_288 = func_0x0040ab80(puStack_2d8[1],puStack_2d8[2]);
      puStack_290 = &UNK_00c42c20;
      uStack_278 = func_0x0040ab00(uStack_340);
      puStack_280 = &UNK_00c42360;
      auVar6 = func_0x004cc9c0(&UNK_00cfbef5,0x20,&puStack_2a0,3,3);
      func_0x009c1cc0(puStack0000000000000008,iStack_2e8,iStack0000000000000010,puStack_2d8,
                      auVar6._0_8_,auVar6._8_8_);
      return;
    }
    uStack_230 = *puStack_190;
    uStack_228 = puStack_190[1];
    uStack_220 = puStack_190[2];
    uStack_218 = puStack_190[3];
    uStack_210 = puStack_190[4];
    uStack_208 = puStack_190[5];
    uStack_200 = puStack_190[6];
    uStack_1f8 = puStack_190[7];
    uStack_1f0 = puStack_190[8];
    if (uStack_1f8 == uStack_328) {
      uStack_348 = (uint)(dword)puStack_190[8];
      goto LAB_009c1155;
    }
    func_0x0040f620(&iStack_198);
  } while( true );
}

