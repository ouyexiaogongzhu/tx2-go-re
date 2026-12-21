
/* WARNING: Removing unreachable block (ram,0x009509a5) */
/* WARNING: Removing unreachable block (ram,0x009509f0) */
/* WARNING: Removing unreachable block (ram,0x00950a3b) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9502c0(undefined8 *param_1,undefined8 param_2,int param_3,undefined8 param_4,
                undefined8 param_5)

{
  sdword *psVar1;
  sdword sVar2;
  byte bVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  dword *pdVar6;
  char *pcVar7;
  bool bVar8;
  char cVar9;
  undefined8 extraout_RAX;
  undefined2 *puVar10;
  int iVar11;
  int *piVar12;
  undefined8 uVar13;
  int extraout_RAX_00;
  undefined8 extraout_RCX;
  uint extraout_RCX_00;
  int iVar14;
  uint extraout_RCX_01;
  uint uVar15;
  undefined8 extraout_RBX;
  int extraout_RBX_00;
  char extraout_SIL;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RSI_02;
  undefined8 extraout_RSI_03;
  undefined8 extraout_RSI_04;
  undefined8 uVar16;
  uint extraout_RSI_05;
  undefined8 extraout_RSI_06;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 extraout_RDI_01;
  undefined8 extraout_RDI_02;
  undefined8 extraout_RDI_03;
  undefined8 extraout_RDI_04;
  undefined8 uVar17;
  undefined8 extraout_RDI_05;
  uint uVar18;
  dword dVar19;
  dword dVar20;
  int unaff_R14;
  bool bVar21;
  undefined1 auVar22 [16];
  undefined1 auVar23 [16];
  undefined1 auVar24 [16];
  undefined8 *puStack0000000000000008;
  undefined8 uStack0000000000000010;
  int iStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  uint uStack_2c8;
  uint uStack_2c0;
  int iStack_2b8;
  undefined8 uStack_2b0;
  uint uStack_2a8;
  undefined8 uStack_2a0;
  int iStack_298;
  undefined8 uStack_290;
  int iStack_288;
  undefined8 uStack_280;
  undefined8 uStack_278;
  undefined8 uStack_270;
  int iStack_268;
  undefined1 auStack_260 [24];
  undefined1 auStack_248 [32];
  undefined1 auStack_228 [32];
  undefined8 uStack_208;
  int *piStack_200;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  int iStack_1e8;
  int iStack_1e0;
  byte *pbStack_1d8;
  undefined8 uStack_1d0;
  int *piStack_1c8;
  undefined8 uStack_1c0;
  byte *pbStack_1b8;
  undefined8 uStack_1b0;
  undefined2 *puStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  int iStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
  undefined *puStack_178;
  undefined *puStack_170;
  undefined *puStack_168;
  undefined *puStack_160;
  undefined *puStack_158;
  undefined *puStack_150;
  undefined *puStack_148;
  undefined8 uStack_140;
  undefined *puStack_138;
  undefined8 uStack_130;
  undefined *puStack_128;
  undefined *puStack_120;
  undefined *puStack_118;
  undefined *puStack_110;
  undefined *puStack_108;
  undefined8 uStack_100;
  undefined *puStack_f8;
  undefined8 uStack_f0;
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined *puStack_c8;
  undefined8 uStack_c0;
  undefined1 auStack_b8 [16];
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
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
  undefined *puStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000018 = param_3;
  uStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&uStack_2c8 <= *(uint **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  auVar22 = func_0x00af5640(uStack0000000000000028);
  uVar13 = auVar22._8_8_;
  uStack_1f0 = auVar22._0_8_;
  piStack_200 = (int *)func_0x00802ce0(uStack0000000000000010,iStack0000000000000018,
                                       uStack0000000000000020,_tx2_internal_protocol_FixedLen);
  auVar22 = func_0x00953160(puStack0000000000000008,piStack_200);
  iVar14 = auVar22._8_8_;
  if (iVar14 != 0) {
    auVar22 = func_0x0044eb40(0,uStack_1f0,uVar13,&UNK_010100e0,1,auVar22._0_8_,iVar14);
    uStack_1f8 = auVar22._0_8_;
    piVar12 = (int *)func_0x00412b60(&UNK_00c5a800,puStack0000000000000008[0x7d],uStack_1f8,
                                     auVar22._8_8_);
    *piVar12 = *piVar12 + 1;
    piVar12 = (int *)func_0x00412360(&UNK_00c5a800,puStack0000000000000008[0x7d],uStack_1f8,
                                     auVar22._8_8_);
    iVar11 = *piVar12;
    if (iVar11 != 1) {
      bVar21 = iVar11 != ((SUB168(SEXT816(-0x5c28f5c28f5c28f5) * SEXT816(iVar11),8) + iVar11 >> 7) -
                         (iVar11 >> 0x3f)) * 200;
      goto LAB_00950444;
    }
  }
  bVar21 = false;
LAB_00950444:
  if (!bVar21) {
    iVar11 = piStack_200[0xd];
    if (iVar11 == 0) {
      uStack_2a0 = 9;
      auVar22._8_8_ = iVar14;
      auVar22._0_8_ = &UNK_00cd5b5e;
    }
    else {
      if (((*(int *)(iVar11 + 0x40) == 0) && (*(int *)(iVar11 + 0x48) == 0)) &&
         (*(int *)(iVar11 + 0x50) == 0)) {
        uVar18 = (uint)(*(int *)(iVar11 + 0x58) != 0);
      }
      else {
        uVar18 = 1;
      }
      puStack_178 = &UNK_00c42ea0;
      puStack_170 = &runtime_staticuint64s + (uint)*(byte *)piStack_200[0xd] * 8;
      puStack_168 = &UNK_00c40d60;
      puStack_160 = &runtime_staticuint64s + uVar18 * 8;
      auVar22 = func_0x004cc9c0(&UNK_00ce1846,0x11,&puStack_178,2,2);
      uStack_2a0 = auVar22._8_8_;
    }
    uStack_1c0 = auVar22._0_8_;
    func_0x00465626(uStack_2a0,auVar22._8_8_,uStack_1c0,&uStack_88);
    uStack_70 = func_0x0040ab80(uStack_1f0,uVar13);
    puStack_78 = &UNK_00c42c20;
    uStack_60 = func_0x0040ab00(iStack0000000000000018);
    puStack_68 = &UNK_00c42360;
    uStack_50 = func_0x0040ab80(*piStack_200,piStack_200[1]);
    puStack_58 = &UNK_00c42c20;
    puStack_48 = &UNK_00c42ea0;
    puStack_40 = &runtime_staticuint64s + (uint)*(byte *)(piStack_200 + 2) * 8;
    puStack_38 = &UNK_00c42ea0;
    puStack_30 = &runtime_staticuint64s + (uint)*(byte *)((int)piStack_200 + 0x11) * 8;
    uStack_20 = func_0x0040aa80(*(undefined4 *)((int)piStack_200 + 0x14));
    puStack_28 = &UNK_00c42e20;
    uStack_10 = func_0x0040ab80(uStack_1c0,uStack_2a0);
    puStack_18 = &UNK_00c42c20;
    auVar22 = func_0x004cc9c0(&UNK_00d1e36b,0x42,&puStack_78,7,7);
    func_0x00530e00(*puStack0000000000000008,auVar22._0_8_,auVar22._8_8_);
    if (iVar14 == 0) {
      func_0x00531180(*puStack0000000000000008,&UNK_00ce5d75,0x14,uStack0000000000000010,
                      iStack0000000000000018,uStack0000000000000020);
    }
  }
  if (((piStack_200[1] == 0) && (piStack_200[0xd] == 0)) && (piStack_200[10] == 0)) {
    cVar9 = func_0x009532c0(puStack0000000000000008,&UNK_00cdb940,0xe,&UNK_00cd3cac,7);
    if (cVar9 != '\0') {
      if (iStack0000000000000018 < 9) {
        iStack_298 = iStack0000000000000018;
      }
      else {
        iStack_298 = 8;
      }
      puStack_150 = (undefined *)func_0x0040ab80(uStack_1f0,uVar13);
      puStack_158 = &UNK_00c42c20;
      uStack_140 = func_0x0040ab00(iStack0000000000000018);
      puStack_148 = &UNK_00c42360;
      uStack_130 = func_0x0040ac20(uStack0000000000000010,iStack_298,uStack0000000000000020);
      puStack_138 = &UNK_00c40180;
      func_0x00af6e20(puStack0000000000000008,&UNK_00d10cd6,0x32,&puStack_158,3,3);
    }
    return;
  }
  if (((piStack_200[1] == 0xc) && (*(int *)*piStack_200 == 0x4c70704165736162)) &&
     ((sdword)((int *)*piStack_200)[1] == 0x6e69676f)) {
    func_0x0095fd60(puStack0000000000000008,piStack_200,uStack0000000000000028,uStack_1f0,uVar13);
    return;
  }
  iStack_1e8 = func_0x00af5c40(puStack0000000000000008,uStack_1f0,uVar13);
  if (iStack_1e8 == 0) {
    if (!bVar21) {
      uStack_198 = *puStack0000000000000008;
      auVar22 = func_0x0044eb40(auStack_228,&UNK_00cf4bc9,0x1b,uStack_1f0,uVar13,&UNK_00cd1090,3);
      func_0x00530e00(uStack_198,auVar22._0_8_,auVar22._8_8_);
    }
    return;
  }
  func_0x004b31a0();
  iVar11 = iStack_1e8;
  *(undefined8 *)(iStack_1e8 + 0x80) = extraout_RAX;
  *(undefined8 *)(iStack_1e8 + 0x88) = extraout_RBX;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iStack_1e8 + 0x90) = extraout_RCX;
    *(undefined8 *)(iStack_1e8 + 0x28) = uStack0000000000000028;
    uVar16 = extraout_RSI;
    uVar17 = extraout_RDI;
  }
  else {
    func_0x00464fa0();
    func_0x00465020();
    uVar16 = extraout_RSI_00;
    uVar17 = extraout_RDI_00;
  }
  if (*(char *)((int)piStack_200 + 0x12) != '\0') {
    *(uint *)(iVar11 + 0x60) = (uint)*(dword *)((int)piStack_200 + 0x14);
    LOCK();
    psVar1 = (sdword *)(iVar11 + 0x58);
    sVar2 = *psVar1;
    *psVar1 = *psVar1 + 1;
    UNLOCK();
    uVar4 = *(undefined4 *)((int)piStack_200 + 0x14);
    uVar5 = *(undefined4 *)(iVar11 + 0x34);
    puVar10 = (undefined2 *)func_0x0044af40(&UNK_00c42ea0,0,0xf);
    *puVar10 = 0x19c;
    *(undefined4 *)(puVar10 + 1) = uVar5;
    *(sdword *)(puVar10 + 3) = sVar2;
    *(undefined4 *)(puVar10 + 5) = uVar4;
    *(undefined1 *)(puVar10 + 7) = 1;
    if (iVar14 == 0) {
      uStack_280 = 0xf;
      uStack_278 = 0xf;
      puStack_1a8 = puVar10;
      uStack_180 = func_0x0040aa80(*(undefined4 *)((int)piStack_200 + 0x14));
      puStack_188 = &UNK_00c42e20;
      auVar22 = func_0x004cc9c0(&UNK_00cd6360,10,&puStack_188,1,1);
      func_0x0096a500(puStack0000000000000008,puStack_1a8,uStack_280,uStack_278,
                      *(undefined8 *)(iStack_1e8 + 0x28),auVar22._0_8_,auVar22._8_8_,0);
      uVar16 = extraout_RSI_02;
      uVar17 = extraout_RDI_02;
    }
    else {
      func_0x0096fee0(puStack0000000000000008,puVar10,0xf,0xf,*(undefined8 *)(iStack_1e8 + 0x28),
                      &UNK_00cd0b4a,3);
      uVar16 = extraout_RSI_01;
      uVar17 = extraout_RDI_01;
    }
    iVar11 = iStack_1e8;
  }
  psVar1 = (sdword *)*piStack_200;
  if ((((piStack_200[1] != 7) || (*psVar1 != 0x6e616863)) || ((short)psVar1[1] != 0x656e)) ||
     (*(char *)((int)psVar1 + 6) != 'l')) {
    if (((*(char *)((int)piStack_200 + 0x11) == '\x0f') && (DAT_01974660 != '\0')) &&
       (pbStack_1d8 = (byte *)func_0x00803780(uStack0000000000000010,iStack0000000000000018,
                                              uStack0000000000000020), pbStack_1d8 != (byte *)0x0))
    {
      if (pbStack_1d8[0x20] == 0) {
        if (pbStack_1d8 != (byte *)0x0) {
          piVar12 = (int *)func_0x0040e400(&UNK_00c5c720,puStack0000000000000008[0x83],pbStack_1d8);
          iStack_268 = *piVar12;
          piVar12 = (int *)func_0x0040ea80(&UNK_00c5c720,puStack0000000000000008[0x83],pbStack_1d8);
          iVar14 = iStack_268 + 1;
          *piVar12 = iVar14;
          if (iStack_268 == 0) {
            cVar9 = '\x01';
          }
          else {
            iStack_2b8 = iVar14;
            cVar9 = func_0x009532c0(puStack0000000000000008,&UNK_00cdf293,0x10,&UNK_00cd40fe,7);
            iVar14 = iStack_2b8;
          }
          if (cVar9 != '\0') {
            puStack_158 = &UNK_00c42ea0;
            puStack_150 = &runtime_staticuint64s + (uint)*pbStack_1d8 * 8;
            uStack_140 = func_0x0040ab00(iVar14);
            puStack_148 = &UNK_00c42360;
            uStack_130 = func_0x0040ab00(iStack0000000000000018);
            puStack_138 = &UNK_00c42360;
            auVar22 = func_0x004cc9c0(&UNK_00d47b04,0x7a,&puStack_158,3,3);
            func_0x00530e00(*puStack0000000000000008,auVar22._0_8_,auVar22._8_8_);
            if (iStack_268 == 0) {
              func_0x00531180(*puStack0000000000000008,&UNK_00cde163,0x10,uStack0000000000000010,
                              iStack0000000000000018,uStack0000000000000020);
            }
          }
        }
      }
      else {
        func_0x00465cc0(auStack_260,pbStack_1d8 + 8,0x18);
        func_0x0097ea40(puStack0000000000000008,iStack_1e8,0,0);
      }
    }
    return;
  }
  if (*(char *)(iVar11 + 0xd8) != '\0') {
    if (((char *)piStack_200[0xd] == (char *)0x0) || (*(char *)piStack_200[0xd] != -0x40)) {
      iVar14 = 0;
      while( true ) {
        if (piStack_200[0xb] <= iVar14) {
          cVar9 = func_0x009532c0(puStack0000000000000008,&UNK_00cd4d06,8,&UNK_00cd40fe,7);
          if (cVar9 != '\0') {
            puStack_170 = (undefined *)
                          func_0x0040ab80(*(undefined8 *)(iStack_1e8 + 0xc0),
                                          *(undefined8 *)(iStack_1e8 + 200));
            puStack_178 = &UNK_00c42c20;
            puStack_160 = (undefined *)
                          func_0x0040ab80(*(undefined8 *)(iStack_1e8 + 0x38),
                                          *(undefined8 *)(iStack_1e8 + 0x40));
            puStack_168 = &UNK_00c42c20;
            auVar22 = func_0x004cc9c0(&UNK_00d33b54,0x5a,&puStack_178,2,2);
            func_0x00530e00(*puStack0000000000000008,auVar22._0_8_,auVar22._8_8_);
          }
          return;
        }
        pcVar7 = *(char **)(piStack_200[10] + iVar14 * 8);
        if ((pcVar7 != (char *)0x0) && (*pcVar7 == -0x40)) break;
        iVar14 = iVar14 + 1;
      }
    }
    puStack_170 = (undefined *)func_0x0040ab80(uStack_1f0,uVar13);
    puStack_178 = &UNK_00c42c20;
    puStack_160 = (undefined *)
                  func_0x0040ab80(*(undefined8 *)(iStack_1e8 + 0x38),
                                  *(undefined8 *)(iStack_1e8 + 0x40));
    puStack_168 = &UNK_00c42c20;
    auVar22 = func_0x004cc9c0(&UNK_00d4c4e5,0x84,&puStack_178,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar22._0_8_,auVar22._8_8_);
    *(undefined1 *)(iStack_1e8 + 0xd8) = 0;
    iVar11 = iStack_1e8;
    uVar16 = extraout_RSI_06;
    uVar17 = extraout_RDI_05;
  }
  if ((*(char *)((int)piStack_200 + 0x12) != '\0') && (*(char *)(iVar11 + 0x100) == '\0')) {
    func_0x009628c0(puStack0000000000000008,iVar11);
    iVar11 = iStack_1e8;
    uVar16 = extraout_RSI_03;
    uVar17 = extraout_RDI_03;
  }
  uStack_2a8 = piStack_200[0xb];
  piStack_1c8 = (int *)piStack_200[10];
  if ((uStack_2a8 == 0) && (piStack_200[0xd] != 0)) {
    iStack_190 = piStack_200[0xd];
    uStack_2a8 = 1;
    piStack_1c8 = &iStack_190;
  }
  if (uStack_2a8 == 0) {
    return;
  }
  if (1 < (int)uStack_2a8) {
    iVar14 = *(int *)(iVar11 + 0x130);
    *(int *)(iVar11 + 0x130) = iVar14 + 1;
    if (iVar14 == 0) {
      cVar9 = '\x01';
    }
    else {
      cVar9 = func_0x009532c0(puStack0000000000000008,&UNK_00cd27a7,6,&UNK_00cd27a7,6);
      iVar11 = iStack_1e8;
      uVar16 = extraout_RSI_04;
      uVar17 = extraout_RDI_04;
    }
    if (cVar9 != '\0') {
      iVar11 = func_0x0044af40(&UNK_00c42c20,0,uStack_2a8,uVar17,uVar16,piStack_200);
      uVar18 = 0;
      iVar14 = 0;
      uVar15 = uStack_2a8;
      while (uStack_2c8 = uVar18, uStack_2c0 = uVar15, iStack_1e0 = iVar11, iVar14 < (int)uStack_2a8
            ) {
        puStack_178 = &UNK_00c42ea0;
        puStack_170 = &runtime_staticuint64s + (uint)*(byte *)piStack_1c8[iVar14] * 8;
        iStack_268 = iVar14;
        puStack_160 = (undefined *)
                      func_0x0040ab00(*(undefined8 *)((byte *)piStack_1c8[iVar14] + 0x18));
        puStack_168 = &UNK_00c42360;
        auVar23 = func_0x004cc9c0(&UNK_00cd5111,9,&puStack_178,2,2);
        uVar18 = uStack_2c8 + 1;
        if (uStack_2c0 < uVar18) {
          uStack_270 = auVar23._8_8_;
          uStack_1a0 = auVar23._0_8_;
          func_0x0044b020(&UNK_00c42c20,iStack_1e0);
          auVar23._8_8_ = uStack_270;
          auVar23._0_8_ = uStack_1a0;
          uVar18 = extraout_RBX_00 + 1;
          iVar11 = extraout_RAX_00;
          uVar15 = extraout_RCX_00;
        }
        else {
          iVar11 = iStack_1e0;
          uVar15 = uStack_2c0;
        }
        iVar14 = uStack_2c8 * 0x10;
        *(int *)(iVar11 + 8 + iVar14) = auVar23._8_8_;
        if (_runtime_writeBarrier == 0) {
          *(int *)(iVar11 + iVar14) = auVar23._0_8_;
        }
        else {
          func_0x00464ea0(auVar23._0_8_,auVar23._8_8_,uVar15,iVar11 + iVar14);
          uVar18 = extraout_RSI_05;
          uVar15 = extraout_RCX_01;
        }
        iVar14 = iStack_268 + 1;
      }
      if ((piStack_200[0xd] == 0) || (*(int *)(piStack_200[0xd] + 0x60) < 1)) {
        auVar24 = ZEXT816(0);
      }
      else {
        uStack_180 = func_0x0040ab00(*(undefined8 *)(piStack_200[0xd] + 0x60));
        puStack_188 = &UNK_00c42360;
        auVar24 = func_0x004cc9c0(&UNK_00d25b3a,0x4b,&puStack_188,1,1);
      }
      uStack_290 = auVar24._8_8_;
      uStack_1b0 = auVar24._0_8_;
      if (*(int *)(iStack_1e8 + 0x130) < 2) {
        auVar22 = ZEXT816(0);
      }
      else {
        uStack_180 = func_0x0040ab00(*(undefined8 *)(iStack_1e8 + 0x130),uStack_2c8,piStack_200);
        puStack_188 = &UNK_00c42360;
        auVar22 = func_0x004cc9c0(&UNK_00d067f4,0x28,&puStack_188,1,1);
        auVar24._8_8_ = uStack_290;
        auVar24._0_8_ = uStack_1b0;
      }
      uStack_2b0 = auVar22._8_8_;
      uStack_1d0 = auVar22._0_8_;
      uStack_290 = auVar24._8_8_;
      uStack_1b0 = auVar24._0_8_;
      auVar22 = func_0x00477c60(uStack_2a8,10);
      uStack_208 = auVar22._0_8_;
      func_0x004dd340(iStack_1e0,uStack_2c8,uStack_2c0,&UNK_00cd0758,2);
      auStack_b8 = func_0x00465626();
      puStack_e8 = &UNK_00ce57bd;
      uStack_e0 = 0x13;
      uStack_d8 = uStack_208;
      puStack_c8 = &UNK_00cd70a8;
      uStack_c0 = 0xb;
      puStack_a8 = &UNK_0100ee8c;
      uStack_a0 = 1;
      uStack_98 = uStack_1b0;
      uStack_90 = uStack_290;
      uStack_88 = uStack_1d0;
      uStack_80 = uStack_2b0;
      uStack_198 = *puStack0000000000000008;
      uStack_d0 = auVar22._8_8_;
      auVar22 = func_0x0044e800(auStack_248,&puStack_e8,7);
      func_0x00530e00(uStack_198,auVar22._0_8_,auVar22._8_8_);
      iVar11 = iStack_1e8;
    }
  }
  bVar21 = false;
  for (iVar14 = 0; iVar14 < (int)uStack_2a8; iVar14 = iVar14 + 1) {
    bVar21 = (bool)(bVar21 | *(char *)piStack_1c8[iVar14] == -0x43);
  }
  iStack_268 = 0;
  do {
    if ((int)uStack_2a8 <= iStack_268) {
      return;
    }
    pbStack_1b8 = (byte *)piStack_1c8[iStack_268];
    func_0x00a23d80(puStack0000000000000008,iVar11);
    func_0x009e3dc0(puStack0000000000000008,iStack_1e8);
    func_0x00b05860(puStack0000000000000008,iStack_1e8);
    func_0x00a7e7c0(puStack0000000000000008,iStack_1e8);
    func_0x00b4da40(puStack0000000000000008,iStack_1e8);
    piVar12 = (int *)func_0x0040e400(&UNK_00c5c720,puStack0000000000000008[0x79]);
    if (*piVar12 == 0) {
      puStack_128 = &UNK_00c42ea0;
      puStack_120 = &runtime_staticuint64s + (uint)*pbStack_1b8 * 8;
      puStack_118 = &UNK_00c42ea0;
      puStack_110 = &runtime_staticuint64s + (uint)*pbStack_1b8 * 8;
      uStack_100 = func_0x0040ab00(*(undefined8 *)(pbStack_1b8 + 0x18));
      puStack_108 = &UNK_00c42360;
      uStack_f0 = func_0x0040ab00(iStack0000000000000018);
      puStack_f8 = &UNK_00c42360;
      auVar22 = func_0x004cc9c0(&UNK_00d4f4dc,0x8f,&puStack_128,4,4);
      func_0x00530e00(*puStack0000000000000008,auVar22._0_8_,auVar22._8_8_);
      if (iStack0000000000000018 < 0x31) {
        iVar14 = iStack0000000000000018;
      }
      else {
        iVar14 = 0x30;
      }
      func_0x00531180(*puStack0000000000000008,&UNK_00cf67ae,0x1d,uStack0000000000000010,iVar14,
                      uStack0000000000000020);
    }
    piVar12 = (int *)func_0x0040ea80(&UNK_00c5c720,puStack0000000000000008[0x79],pbStack_1b8);
    *piVar12 = *piVar12 + 1;
    if ((bVar21) && (*pbStack_1b8 == 3)) {
      pbStack_1b8[0x3c] = 1;
    }
    bVar3 = *pbStack_1b8;
    if (bVar3 == 8) {
      func_0x0095fa80(puStack0000000000000008,iStack_1e8);
    }
    else if (bVar3 == 0xc0) {
      cVar9 = func_0x00af7780(puStack0000000000000008,*(undefined8 *)(iStack_1e8 + 0xc0),
                              *(undefined8 *)(iStack_1e8 + 200));
      if (cVar9 == '\0') {
        func_0x00a7cd20(*(undefined8 *)(pbStack_1b8 + 0x10),*(undefined8 *)(pbStack_1b8 + 0x18),
                        *(undefined8 *)(pbStack_1b8 + 0x20));
        if (extraout_SIL != '\0') {
          func_0x00a7d480(puStack0000000000000008,iStack_1e8,*(undefined8 *)(pbStack_1b8 + 0x10),
                          *(undefined8 *)(pbStack_1b8 + 0x18),*(undefined8 *)(pbStack_1b8 + 0x20));
        }
      }
      else {
        func_0x00a7d480(puStack0000000000000008,iStack_1e8,*(undefined8 *)(pbStack_1b8 + 0x10),
                        *(undefined8 *)(pbStack_1b8 + 0x18),*(undefined8 *)(pbStack_1b8 + 0x20));
      }
      func_0x009604c0(puStack0000000000000008,iStack_1e8,pbStack_1b8);
    }
    else if (bVar3 == 0xc2) {
      func_0x00963fc0(puStack0000000000000008,iStack_1e8);
    }
    else if (bVar3 == 0xc3) {
      func_0x009661e0(puStack0000000000000008,iStack_1e8,pbStack_1b8,0xffffffffffffffff);
    }
    else if (bVar3 == 0xc4) {
      func_0x0096a3a0(puStack0000000000000008,iStack_1e8);
    }
    else if (bVar3 == 2) {
      func_0x00958580(puStack0000000000000008,iStack_1e8,*(undefined8 *)(pbStack_1b8 + 0x10),
                      *(undefined8 *)(pbStack_1b8 + 0x18),*(undefined8 *)(pbStack_1b8 + 0x20));
    }
    else if (bVar3 == 9) {
      func_0x009888c0(puStack0000000000000008,iStack_1e8);
    }
    else if (bVar3 == 3) {
      func_0x009578e0(puStack0000000000000008,iStack_1e8,pbStack_1b8,piStack_200);
    }
    else if (bVar3 == 0x8c) {
      func_0x00956000(puStack0000000000000008,iStack_1e8);
    }
    else if (bVar3 == 0x8e) {
      func_0x0096db40(puStack0000000000000008,iStack_1e8);
    }
    else if (bVar3 == 0xc6) {
      func_0x0096a820(puStack0000000000000008,iStack_1e8,pbStack_1b8,&UNK_00cd2fc3,6,&UNK_00cd1c7f,5
                     );
    }
    else if (bVar3 == 0x8b) {
      func_0x0096a820(puStack0000000000000008,iStack_1e8,pbStack_1b8,&UNK_00cd33bf,6,&UNK_00cd25d3,6
                     );
    }
    else if ((bVar3 == 0x89) || (bVar3 == 0xc5)) {
      func_0x0096f320(puStack0000000000000008,iStack_1e8);
    }
    else if (bVar3 == 0x80) {
      if (*(int *)(pbStack_1b8 + 0x18) < 4) {
        dVar20 = 0xffffffff;
      }
      else {
        dVar20 = **(dword **)(pbStack_1b8 + 0x10);
      }
      if ((sdword)dVar20 < 0) {
LAB_009515f0:
        func_0x0096ba40(puStack0000000000000008,iStack_1e8);
      }
      else {
        uVar18 = (uint)(dVar20 & 0xffffff);
        if (uVar18 - 0x200000 < 0x1000) {
          func_0x00b426a0(puStack0000000000000008,iStack_1e8,uVar18 - 0x200000,dVar20);
        }
        else if (uVar18 - 0x300000 < 0x10000) {
          func_0x009bee00(puStack0000000000000008,iStack_1e8,uVar18 - 0x300000,dVar20);
        }
        else if (uVar18 - 0x400000 < 0x10000) {
          func_0x0098e120(puStack0000000000000008,iStack_1e8,uVar18 - 0x400000,dVar20);
        }
        else if (uVar18 - 0x210000 < 0x1000) {
          func_0x00afa1e0(puStack0000000000000008,iStack_1e8,uVar18 - 0x210000,dVar20);
        }
        else if ((dword)(dVar20 - 0x500000) < 0x100000) {
          uVar13 = func_0x009a2280();
          func_0x009b5080(puStack0000000000000008,iStack_1e8,uVar13,dVar20);
        }
        else {
          if (0xfffe < (dword)(dVar20 - 0x700000)) goto LAB_009515f0;
          iStack_288 = *(int *)(pbStack_1b8 + 0x18);
          puStack_150 = (undefined *)func_0x0040aa80();
          puStack_158 = &UNK_00c423e0;
          uStack_140 = func_0x0040ab00(iStack_288);
          puStack_148 = &UNK_00c42360;
          uStack_130 = func_0x0040ab80(*(undefined8 *)(iStack_1e8 + 0xc0),
                                       *(undefined8 *)(iStack_1e8 + 200));
          puStack_138 = &UNK_00c42c20;
          auVar22 = func_0x004cc9c0(&UNK_00d5234f,0x99,&puStack_158,3,3);
          func_0x00530e00(*puStack0000000000000008,auVar22._0_8_,auVar22._8_8_);
        }
      }
    }
    else if (bVar3 == 0x81) {
      if (*(int *)(pbStack_1b8 + 0x18) < 4) {
        dVar20 = 0xffffffff;
      }
      else {
        dVar20 = **(dword **)(pbStack_1b8 + 0x10);
      }
      if ((sdword)dVar20 < 0) {
LAB_009517a5:
        func_0x0096c7a0(puStack0000000000000008,iStack_1e8);
      }
      else {
        uVar18 = (uint)(dVar20 & 0xffffff);
        if (uVar18 - 0x200000 < 0x1000) {
          func_0x00b42cc0(puStack0000000000000008,iStack_1e8,uVar18 - 0x200000,dVar20);
        }
        else if (uVar18 - 0x300000 < 0x10000) {
          func_0x009bfea0(puStack0000000000000008,iStack_1e8,uVar18 - 0x300000,
                          *(dword **)(pbStack_1b8 + 0x10),*(int *)(pbStack_1b8 + 0x18),
                          *(undefined8 *)(pbStack_1b8 + 0x20),dVar20);
        }
        else if (uVar18 - 0x210000 < 0x1000) {
          func_0x00afab80(puStack0000000000000008,iStack_1e8,uVar18 - 0x210000,dVar20);
        }
        else {
          if (((int)uVar18 < _tx2_internal_config_PortProxyEIDBase) ||
             (_tx2_internal_config_PortProxyEIDBase + 0xfff < (int)uVar18)) {
            bVar8 = false;
            iVar14 = 0;
          }
          else {
            iVar14 = uVar18 - _tx2_internal_config_PortProxyEIDBase;
            bVar8 = true;
          }
          if (bVar8) {
            func_0x00a55dc0(puStack0000000000000008,iStack_1e8,iVar14,dVar20);
          }
          else {
            if (0xfffff < (dword)(dVar20 - 0x500000)) goto LAB_009517a5;
            uVar13 = func_0x009a2280();
            func_0x009b5c80(puStack0000000000000008,iStack_1e8,uVar13,dVar20);
          }
        }
      }
    }
    else if (bVar3 == 0x82) {
      pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
      iVar14 = *(int *)(pbStack_1b8 + 0x18);
      if (iVar14 < 4) {
        dVar20 = 0xffffffff;
      }
      else {
        dVar20 = *pdVar6;
      }
      if ((sdword)dVar20 < 0) {
LAB_00951920:
        if ((iVar14 < 10) ||
           (((sdword)*pdVar6 < 0 || (uVar18 = (*pdVar6 & 0xffffff) - 0x300000, 0xffff < uVar18)))) {
          func_0x009a6b80(puStack0000000000000008,iStack_1e8);
        }
        else {
          func_0x009c0900(puStack0000000000000008,iStack_1e8,uVar18);
        }
      }
      else {
        dVar19 = dVar20 & 0xffffff;
        uVar18 = dVar19 - 0x400000;
        if (uVar18 < 0x10000) {
          func_0x0098fee0(puStack0000000000000008,iStack_1e8,uVar18);
        }
        else {
          uVar18 = dVar19 - 0x210000;
          if (uVar18 < 0x1000) {
            func_0x00afb9e0(puStack0000000000000008,iStack_1e8,uVar18,dVar20,pdVar6,iVar14,
                            *(undefined8 *)(pbStack_1b8 + 0x20));
          }
          else if ((dword)(dVar20 - 0x500000) < 0x100000) {
            uVar13 = func_0x009a2280();
            func_0x009b5e00(puStack0000000000000008,iStack_1e8,uVar13,dVar20,
                            *(undefined8 *)(pbStack_1b8 + 0x10),*(undefined8 *)(pbStack_1b8 + 0x18),
                            *(undefined8 *)(pbStack_1b8 + 0x20));
          }
          else {
            if ((0xfffff < (dword)(dVar19 - 0x100000)) || (iVar14 != 4)) goto LAB_00951920;
            func_0x00a54200(puStack0000000000000008,iStack_1e8);
          }
        }
      }
    }
    else {
      if (bVar3 == 0x83) {
        cVar9 = func_0x009bb720(*(undefined8 *)(pbStack_1b8 + 0x10),
                                *(undefined8 *)(pbStack_1b8 + 0x18),
                                *(undefined8 *)(pbStack_1b8 + 0x20));
      }
      else {
        cVar9 = '\0';
      }
      if (cVar9 == '\0') {
        if (*pbStack_1b8 == 0x83) {
          cVar9 = func_0x00a18920(*(undefined8 *)(pbStack_1b8 + 0x10),
                                  *(undefined8 *)(pbStack_1b8 + 0x18),
                                  *(undefined8 *)(pbStack_1b8 + 0x20));
        }
        else {
          cVar9 = '\0';
        }
        if (cVar9 == '\0') {
          if (*pbStack_1b8 == 0x84) {
            cVar9 = func_0x009bb720(*(undefined8 *)(pbStack_1b8 + 0x10),
                                    *(undefined8 *)(pbStack_1b8 + 0x18),
                                    *(undefined8 *)(pbStack_1b8 + 0x20));
          }
          else {
            cVar9 = '\0';
          }
          if (cVar9 == '\0') {
            if (*pbStack_1b8 == 0x84) {
              cVar9 = func_0x00a18920(*(undefined8 *)(pbStack_1b8 + 0x10),
                                      *(undefined8 *)(pbStack_1b8 + 0x18),
                                      *(undefined8 *)(pbStack_1b8 + 0x20));
            }
            else {
              cVar9 = '\0';
            }
            if (cVar9 == '\0') {
              if (*pbStack_1b8 == 0x85) {
                cVar9 = func_0x009bb720(*(undefined8 *)(pbStack_1b8 + 0x10),
                                        *(undefined8 *)(pbStack_1b8 + 0x18),
                                        *(undefined8 *)(pbStack_1b8 + 0x20));
              }
              else {
                cVar9 = '\0';
              }
              if (cVar9 == '\0') {
                bVar3 = *pbStack_1b8;
                if (bVar3 == 0x85) {
                  func_0x00b1b440(puStack0000000000000008,iStack_1e8,
                                  *(undefined8 *)(pbStack_1b8 + 0x10),
                                  *(undefined8 *)(pbStack_1b8 + 0x18),
                                  *(undefined8 *)(pbStack_1b8 + 0x20));
                }
                else if (bVar3 == 0x83) {
                  func_0x00b16fa0(puStack0000000000000008,iStack_1e8,
                                  *(undefined8 *)(pbStack_1b8 + 0x10),
                                  *(undefined8 *)(pbStack_1b8 + 0x18),
                                  *(undefined8 *)(pbStack_1b8 + 0x20));
                }
                else if (bVar3 == 0x99) {
                  func_0x009e2560(puStack0000000000000008,iStack_1e8,
                                  *(undefined8 *)(pbStack_1b8 + 0x10),
                                  *(undefined8 *)(pbStack_1b8 + 0x18),
                                  *(undefined8 *)(pbStack_1b8 + 0x20));
                }
                else {
                  if (bVar3 == 0x86) {
                    cVar9 = func_0x00a18920(*(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                  }
                  else {
                    cVar9 = '\0';
                  }
                  if (cVar9 == '\0') {
                    if (*pbStack_1b8 == 0x87) {
                      cVar9 = func_0x00a18920(*(undefined8 *)(pbStack_1b8 + 0x10),
                                              *(undefined8 *)(pbStack_1b8 + 0x18),
                                              *(undefined8 *)(pbStack_1b8 + 0x20));
                    }
                    else {
                      cVar9 = '\0';
                    }
                    if (cVar9 == '\0') {
                      if (*pbStack_1b8 == 0x88) {
                        cVar9 = func_0x00a18920(*(undefined8 *)(pbStack_1b8 + 0x10),
                                                *(undefined8 *)(pbStack_1b8 + 0x18),
                                                *(undefined8 *)(pbStack_1b8 + 0x20));
                      }
                      else {
                        cVar9 = '\0';
                      }
                      if (cVar9 == '\0') {
                        if (*pbStack_1b8 == 0x89) {
                          cVar9 = func_0x00a18920(*(undefined8 *)(pbStack_1b8 + 0x10),
                                                  *(undefined8 *)(pbStack_1b8 + 0x18),
                                                  *(undefined8 *)(pbStack_1b8 + 0x20));
                        }
                        else {
                          cVar9 = '\0';
                        }
                        if (cVar9 == '\0') {
                          bVar3 = *pbStack_1b8;
                          if (bVar3 == 0x86) {
                            if (*(int *)(pbStack_1b8 + 0x18) < 4) {
                              dVar20 = 0xffffffff;
                            }
                            else {
                              dVar20 = **(dword **)(pbStack_1b8 + 0x10);
                            }
                            uVar18 = (dVar20 & 0xffffff) - 0x300000;
                            if (uVar18 < 0x10000) {
                              func_0x009cf200(puStack0000000000000008,iStack_1e8,uVar18);
                            }
                            else {
                              func_0x00afeee0(puStack0000000000000008,iStack_1e8,
                                              *(dword **)(pbStack_1b8 + 0x10),
                                              *(int *)(pbStack_1b8 + 0x18),
                                              *(undefined8 *)(pbStack_1b8 + 0x20));
                            }
                          }
                          else if (bVar3 == 0x95) {
                            func_0x00b01a60(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0x93) {
                            func_0x009d64e0(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0x94) {
                            func_0x009d7080(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (((bVar3 == 0xb1) || (bVar3 == 0xb3)) || (bVar3 == 0xba)) {
                            if (bVar3 == 0xb3) {
                              uVar13 = 2;
                            }
                            else if (bVar3 == 0xba) {
                              uVar13 = 3;
                            }
                            else {
                              uVar13 = 1;
                            }
                            func_0x009ec400(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20),uVar13);
                          }
                          else if (((bVar3 == 0xb2) || (bVar3 == 0xb4)) || (bVar3 == 0xbb)) {
                            if (bVar3 == 0xb4) {
                              uVar13 = 2;
                            }
                            else if (bVar3 == 0xbb) {
                              uVar13 = 3;
                            }
                            else {
                              uVar13 = 1;
                            }
                            func_0x009edd00(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20),uVar13);
                          }
                          else if (bVar3 == 0xb5) {
                            func_0x009efd20(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20),2);
                          }
                          else if (bVar3 == 0xcc) {
                            func_0x009efd20(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20),1);
                          }
                          else if (bVar3 == 0xd0) {
                            func_0x009efd20(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20),3);
                          }
                          else if (bVar3 == 0xd4) {
                            func_0x009f03e0(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0xd7) {
                            func_0x009f16a0(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20),0);
                          }
                          else if (bVar3 == 0xd8) {
                            func_0x009f16a0(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20),1);
                          }
                          else if (bVar3 == 0xb9) {
                            func_0x009f3ac0(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0xbc) {
                            func_0x00b4bb40(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0x87) {
                            if (*(int *)(pbStack_1b8 + 0x18) < 4) {
                              dVar20 = 0xffffffff;
                            }
                            else {
                              dVar20 = **(dword **)(pbStack_1b8 + 0x10);
                            }
                            uVar18 = (dVar20 & 0xffffff) - 0x300000;
                            if (uVar18 < 0x10000) {
                              func_0x009cfea0(puStack0000000000000008,iStack_1e8,uVar18);
                            }
                            else {
                              func_94ebe0(puStack0000000000000008,iStack_1e8,
                                          *(dword **)(pbStack_1b8 + 0x10),
                                          *(int *)(pbStack_1b8 + 0x18),
                                          *(undefined8 *)(pbStack_1b8 + 0x20));
                            }
                          }
                          else if (bVar3 == 0x9a) {
                            func_0x00a7a6e0(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0x9e) {
                            func_0x009ae740(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0x9f) {
                            func_0x009b0a60(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0xda) {
                            func_0x009b2000(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0xa0) {
                            func_0x009b2f20(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0xd9) {
                            func_0x009b0720(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0xdf) {
                            func_0x009b4560(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else if (bVar3 == 0xbd) {
                            func_0x00a7b3e0(puStack0000000000000008,iStack_1e8,
                                            *(undefined8 *)(pbStack_1b8 + 0x10),
                                            *(undefined8 *)(pbStack_1b8 + 0x18),
                                            *(undefined8 *)(pbStack_1b8 + 0x20));
                          }
                          else {
                            puStack0000000000000008[0x7a] = puStack0000000000000008[0x7a] + 1;
                            *(byte *)(puStack0000000000000008 + 0x7b) = *pbStack_1b8;
                            cVar9 = func_0x00a18920(*(undefined8 *)(pbStack_1b8 + 0x10),
                                                    *(undefined8 *)(pbStack_1b8 + 0x18),
                                                    *(undefined8 *)(pbStack_1b8 + 0x20));
                            if (cVar9 != '\0') {
                              puStack_128 = &UNK_00c42ea0;
                              puStack_120 = &runtime_staticuint64s + (uint)*pbStack_1b8 * 8;
                              puStack_110 = (undefined *)
                                            func_0x0040ab00(*(undefined8 *)(pbStack_1b8 + 0x18));
                              puStack_118 = &UNK_00c42360;
                              uStack_100 = func_0x0040ac20(*(undefined8 *)(pbStack_1b8 + 0x10),
                                                           *(undefined8 *)(pbStack_1b8 + 0x18),
                                                           *(undefined8 *)(pbStack_1b8 + 0x20));
                              puStack_108 = &UNK_00c40180;
                              uStack_f0 = func_0x0040ab80(*(undefined8 *)(iStack_1e8 + 0xc0),
                                                          *(undefined8 *)(iStack_1e8 + 200));
                              puStack_f8 = &UNK_00c42c20;
                              auVar22 = func_0x004cc9c0(&UNK_00d4e20a,0x8b,&puStack_128,4,4);
                              func_0x00530e00(*puStack0000000000000008,auVar22._0_8_,auVar22._8_8_);
                            }
                            func_0x00945d60(puStack0000000000000008,iStack_1e8,pbStack_1b8,
                                            uStack0000000000000010,iStack0000000000000018,
                                            uStack0000000000000020,piStack_200);
                            func_0x009535a0(puStack0000000000000008,iStack_1e8,pbStack_1b8,
                                            piStack_200,uStack0000000000000010,
                                            iStack0000000000000018,uStack0000000000000020);
                          }
                        }
                        else {
                          pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
                          iVar14 = *(int *)(pbStack_1b8 + 0x18);
                          if (iVar14 < 4) {
                            dVar20 = 0xffffffff;
                          }
                          else {
                            dVar20 = *pdVar6;
                          }
                          uVar18 = (dVar20 & 0xffffff) - 0x210000;
                          if (0xfff < uVar18) {
                            uVar18 = 0;
                          }
                          if (iVar14 < 4) {
                            dVar20 = 0xffffffff;
                          }
                          else {
                            dVar20 = *pdVar6;
                          }
                          func_0x00ae1380(puStack0000000000000008,iStack_1e8,uVar18,dVar20,pdVar6,
                                          iVar14,*(undefined8 *)(pbStack_1b8 + 0x20),1,1);
                        }
                      }
                      else {
                        pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
                        iVar14 = *(int *)(pbStack_1b8 + 0x18);
                        if (iVar14 < 4) {
                          dVar20 = 0xffffffff;
                        }
                        else {
                          dVar20 = *pdVar6;
                        }
                        uVar18 = (dVar20 & 0xffffff) - 0x210000;
                        if (0xfff < uVar18) {
                          uVar18 = 0;
                        }
                        if (iVar14 < 4) {
                          dVar20 = 0xffffffff;
                        }
                        else {
                          dVar20 = *pdVar6;
                        }
                        func_0x00ae1380(puStack0000000000000008,iStack_1e8,uVar18,dVar20,pdVar6,
                                        iVar14,*(undefined8 *)(pbStack_1b8 + 0x20),1,0);
                      }
                    }
                    else {
                      pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
                      iVar14 = *(int *)(pbStack_1b8 + 0x18);
                      if (iVar14 < 4) {
                        dVar20 = 0xffffffff;
                      }
                      else {
                        dVar20 = *pdVar6;
                      }
                      uVar18 = (dVar20 & 0xffffff) - 0x210000;
                      if (0xfff < uVar18) {
                        uVar18 = 0;
                      }
                      if (iVar14 < 4) {
                        dVar20 = 0xffffffff;
                      }
                      else {
                        dVar20 = *pdVar6;
                      }
                      func_0x00ae1380(puStack0000000000000008,iStack_1e8,uVar18,dVar20,pdVar6,iVar14
                                      ,*(undefined8 *)(pbStack_1b8 + 0x20),0,1);
                    }
                  }
                  else {
                    pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
                    iVar14 = *(int *)(pbStack_1b8 + 0x18);
                    if (iVar14 < 4) {
                      dVar20 = 0xffffffff;
                    }
                    else {
                      dVar20 = *pdVar6;
                    }
                    uVar18 = (dVar20 & 0xffffff) - 0x210000;
                    if (0xfff < uVar18) {
                      uVar18 = 0;
                    }
                    if (iVar14 < 4) {
                      dVar20 = 0xffffffff;
                    }
                    else {
                      dVar20 = *pdVar6;
                    }
                    func_0x00ae1380(puStack0000000000000008,iStack_1e8,uVar18,dVar20,pdVar6,iVar14,
                                    *(undefined8 *)(pbStack_1b8 + 0x20),0,0);
                  }
                }
              }
              else {
                pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
                iVar14 = *(int *)(pbStack_1b8 + 0x18);
                if (iVar14 < 4) {
                  dVar20 = 0xffffffff;
                }
                else {
                  dVar20 = *pdVar6;
                }
                uVar18 = (dVar20 & 0xffffff) - 0x300000;
                if (0xffff < uVar18) {
                  uVar18 = 0;
                }
                if (iVar14 < 4) {
                  dVar20 = 0xffffffff;
                }
                else {
                  dVar20 = *pdVar6;
                }
                func_0x009ce900(puStack0000000000000008,iStack_1e8,uVar18,pdVar6,iVar14,
                                *(undefined8 *)(pbStack_1b8 + 0x20),dVar20);
              }
            }
            else {
              pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
              iVar14 = *(int *)(pbStack_1b8 + 0x18);
              if (iVar14 < 4) {
                dVar20 = 0xffffffff;
              }
              else {
                dVar20 = *pdVar6;
              }
              uVar18 = (dVar20 & 0xffffff) - 0x210000;
              if (0xfff < uVar18) {
                uVar18 = 0;
              }
              if (iVar14 < 4) {
                dVar20 = 0xffffffff;
              }
              else {
                dVar20 = *pdVar6;
              }
              func_0x00afd2c0(puStack0000000000000008,iStack_1e8,uVar18,dVar20,pdVar6,iVar14,
                              *(undefined8 *)(pbStack_1b8 + 0x20));
            }
          }
          else {
            pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
            iVar14 = *(int *)(pbStack_1b8 + 0x18);
            if (iVar14 < 4) {
              dVar20 = 0xffffffff;
            }
            else {
              dVar20 = *pdVar6;
            }
            uVar18 = (dVar20 & 0xffffff) - 0x300000;
            if (0xffff < uVar18) {
              uVar18 = 0;
            }
            if (iVar14 < 4) {
              dVar20 = 0xffffffff;
            }
            else {
              dVar20 = *pdVar6;
            }
            func_0x009cdd40(puStack0000000000000008,iStack_1e8,uVar18,pdVar6,iVar14,
                            *(undefined8 *)(pbStack_1b8 + 0x20),dVar20);
          }
        }
        else {
          pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
          iVar14 = *(int *)(pbStack_1b8 + 0x18);
          if (iVar14 < 4) {
            dVar20 = 0xffffffff;
          }
          else {
            dVar20 = *pdVar6;
          }
          uVar18 = (dVar20 & 0xffffff) - 0x210000;
          if (0xfff < uVar18) {
            uVar18 = 0;
          }
          if (iVar14 < 4) {
            dVar20 = 0xffffffff;
          }
          else {
            dVar20 = *pdVar6;
          }
          func_0x00afc540(puStack0000000000000008,iStack_1e8,uVar18,dVar20,pdVar6,iVar14,
                          *(undefined8 *)(pbStack_1b8 + 0x20));
        }
      }
      else {
        pdVar6 = *(dword **)(pbStack_1b8 + 0x10);
        iVar14 = *(int *)(pbStack_1b8 + 0x18);
        if (iVar14 < 4) {
          dVar20 = 0xffffffff;
        }
        else {
          dVar20 = *pdVar6;
        }
        uVar18 = (dVar20 & 0xffffff) - 0x300000;
        if (0xffff < uVar18) {
          uVar18 = 0;
        }
        if (iVar14 < 4) {
          dVar20 = 0xffffffff;
        }
        else {
          dVar20 = *pdVar6;
        }
        func_0x009cc0a0(puStack0000000000000008,iStack_1e8,uVar18,pdVar6,iVar14,
                        *(undefined8 *)(pbStack_1b8 + 0x20),dVar20);
      }
    }
    iStack_268 = iStack_268 + 1;
    iVar11 = iStack_1e8;
  } while( true );
}

