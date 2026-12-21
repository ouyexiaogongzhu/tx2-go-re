
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9578e0(undefined8 *param_1,int param_2,int param_3,int param_4)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  undefined8 extraout_RAX;
  undefined *puVar4;
  int extraout_RAX_00;
  undefined8 extraout_RCX;
  undefined8 uVar5;
  uint extraout_RCX_00;
  int iVar6;
  uint extraout_RCX_01;
  undefined8 extraout_RBX;
  undefined8 uVar7;
  uint uVar8;
  undefined8 uVar9;
  int extraout_RBX_00;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 uVar10;
  uint uVar11;
  uint extraout_RSI_01;
  undefined8 extraout_R8;
  undefined8 extraout_R8_00;
  uint uVar12;
  int extraout_R9;
  undefined8 extraout_R10;
  undefined8 extraout_R10_00;
  undefined8 extraout_R11;
  undefined8 extraout_R11_00;
  int unaff_R14;
  bool bVar13;
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  int iStack0000000000000018;
  int iStack0000000000000020;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  int iStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  int iStack_1b0;
  undefined8 uStack_1a8;
  undefined4 uStack_1a0;
  undefined4 uStack_198;
  undefined8 uStack_190;
  int iStack_188;
  int iStack_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  byte *pbStack_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  int iStack_130;
  undefined *puStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined *puStack_110;
  undefined *puStack_108;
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
  iStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (&uStack_1d8 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  *(int *)(iStack0000000000000010 + 0x138) = *(int *)(iStack0000000000000010 + 0x138) + 1;
  func_0x0096f680(puStack0000000000000008,iStack0000000000000010,&UNK_00cdc21c,0xe);
  func_0x00a2c660(puStack0000000000000008,iStack0000000000000010,&UNK_00cdc21c,0xe);
  iStack_180 = *(int *)(iStack0000000000000018 + 0x58);
  if (iStack_180 == 0) {
    cVar2 = func_0x009532c0(puStack0000000000000008,&UNK_00cda810,0xd,&UNK_00cd40fe,7);
    if (cVar2 != '\0') {
      if ((iStack0000000000000020 == 0) ||
         (uVar8 = *(uint *)(iStack0000000000000020 + 0x58), uVar8 == 0)) {
        auVar14._8_8_ = 5;
        auVar14._0_8_ = &UNK_00cd18d8;
      }
      else {
        iVar3 = func_0x0044af40(&UNK_00c42c20,0);
        iStack_130 = *(int *)(iStack0000000000000020 + 0x50);
        iStack_1b0 = *(int *)(iStack0000000000000020 + 0x58);
        iVar6 = 0;
        uVar12 = 0;
        while (iVar6 < iStack_1b0) {
          pbStack_160 = *(byte **)(iStack_130 + iVar6 * 8);
          iStack_1c8 = iVar6;
          iStack_188 = iVar3;
          auVar14 = func_0x00477c60(*(undefined8 *)(pbStack_160 + 8),10);
          auVar15 = func_0x0044eaa0(0,&UNK_00cd377a,7,auVar14._0_8_,auVar14._8_8_);
          bVar1 = pbStack_160[0x3a];
          uStack_1d0 = *(undefined8 *)(pbStack_160 + 0x18);
          puStack_d8 = &UNK_00c42ea0;
          puStack_d0 = &runtime_staticuint64s + (uint)*pbStack_160 * 8;
          if (pbStack_160[1] != 0) {
            auVar15._8_8_ = 7;
            auVar15._0_8_ = &UNK_00cd3781;
          }
          uStack_c0 = func_0x0040ab80(auVar15._0_8_,auVar15._8_8_);
          puStack_c8 = &UNK_00c42c20;
          uStack_b0 = func_0x0040ab00(uStack_1d0);
          puStack_b8 = &UNK_00c42360;
          uVar9 = 0;
          if (bVar1 != 0) {
            uVar9 = 9;
          }
          puVar4 = (undefined *)0x0;
          if (bVar1 != 0) {
            puVar4 = &UNK_00cd5c24;
          }
          uStack_a0 = func_0x0040ab80(puVar4,uVar9);
          puStack_a8 = &UNK_00c42c20;
          auVar16 = func_0x004cc9c0(&UNK_00cd8323,0xc,&puStack_d8,4,4);
          uVar11 = uVar12 + 1;
          if (uVar8 < uVar11) {
            uStack_1d0 = auVar16._8_8_;
            uStack_140 = auVar16._0_8_;
            func_0x0044b020(&UNK_00c42c20,iStack_188);
            auVar16._8_8_ = uStack_1d0;
            auVar16._0_8_ = uStack_140;
            uVar11 = extraout_RBX_00 + 1;
            iVar3 = extraout_RAX_00;
            uVar8 = extraout_RCX_00;
          }
          else {
            iVar3 = iStack_188;
          }
          iVar6 = uVar12 * 0x10;
          *(int *)(iVar3 + 8 + iVar6) = auVar16._8_8_;
          if (_runtime_writeBarrier == 0) {
            *(int *)(iVar3 + iVar6) = auVar16._0_8_;
          }
          else {
            func_0x00464ea0(auVar16._0_8_,auVar16._8_8_,uVar8,iVar3 + iVar6);
            uVar11 = extraout_RSI_01;
            uVar8 = extraout_RCX_01;
          }
          uVar12 = uVar11;
          iVar6 = iStack_1c8 + 1;
        }
        auVar14 = func_0x004dd340(iVar3,uVar12,uVar8,&UNK_00cd0758,2);
      }
      uStack_178 = auVar14._0_8_;
      if ((iStack0000000000000020 == 0) || (*(int *)(iStack0000000000000020 + 0x68) == 0)) {
        auVar15 = ZEXT816(0);
      }
      else {
        auVar15 = func_0x00477c60(*(undefined8 *)(*(int *)(iStack0000000000000020 + 0x68) + 0x60),10
                                 );
        auVar15 = func_0x0044eb40(0,&UNK_00cdfd73,0x10,auVar15._0_8_,auVar15._8_8_,&runtime_egcdata,
                                  1);
      }
      uStack_168 = auVar15._0_8_;
      puStack_d0 = (undefined *)func_0x0040ab00(*(undefined8 *)(iStack0000000000000018 + 0x18));
      puStack_d8 = &UNK_00c42360;
      uStack_c0 = func_0x0040ab00(*(undefined8 *)(iStack0000000000000010 + 0x138));
      puStack_c8 = &UNK_00c42360;
      uStack_b0 = func_0x0040ab80(uStack_178,auVar14._8_8_);
      puStack_b8 = &UNK_00c42c20;
      uStack_a0 = func_0x0040ab80(uStack_168,auVar15._8_8_);
      puStack_a8 = &UNK_00c42c20;
      auVar14 = func_0x004cc9c0(&UNK_00d62733,0xf6,&puStack_d8,4,4);
      func_0x00530f60(*puStack0000000000000008,auVar14._0_8_,auVar14._8_8_,0,0);
    }
    return;
  }
  func_0x00465cc0(&uStack_1a8,iStack_180 + 0x18,0x18);
  func_0x0097ea40(puStack0000000000000008,iStack0000000000000010,*(undefined1 *)(iStack_180 + 0x48),
                  1);
  iVar6 = iStack0000000000000018;
  uVar9 = extraout_R10;
  uVar5 = extraout_R11;
  if (*(int *)(iStack0000000000000010 + 0x138) == 1) {
    uVar7 = *(undefined8 *)(iStack0000000000000018 + 0x20);
    uVar10 = 0;
    if (*(int *)(iStack0000000000000018 + 0x18) != 0) {
      func_0x00531180(*puStack0000000000000008,&UNK_00d1804a,0x3b,
                      *(undefined8 *)(iStack0000000000000018 + 0x10),
                      *(int *)(iStack0000000000000018 + 0x18),uVar7);
      uVar10 = extraout_RSI_00;
      uVar7 = extraout_R8_00;
      iVar6 = extraout_R9;
      uVar9 = extraout_R10_00;
      uVar5 = extraout_R11_00;
    }
  }
  else {
    uVar10 = extraout_RSI;
    uVar7 = extraout_R8;
  }
  iVar6 = func_0x0051cfc0(&UNK_00cdccff,0xf,0,0,uVar10,uVar7,iVar6,uVar9,uVar5,uStack_1a8,uStack_1a0
                          ,uStack_198);
  if (iVar6 == 0) {
    return;
  }
  func_0x004b31a0();
  iVar3 = *(int *)(iStack0000000000000010 + 0x170);
  uVar8 = *(uint *)(iStack0000000000000010 + 0x168);
  if ((int)uVar8 < 0) {
    iVar3 = ((uVar8 & 0x7fffffffffffffff) >> 0x1e) + 0xdd7b17f80;
  }
  if (iVar3 == 0) {
    uVar9 = extraout_RAX;
    uVar5 = extraout_RCX;
    uVar7 = extraout_RBX;
    if ((uVar8 & 0x3fffffff) == 0) goto LAB_00957ba9;
  }
  uStack_1c0 = extraout_RBX;
  uStack_1b8 = extraout_RAX;
  uStack_138 = extraout_RCX;
  iVar3 = func_0x004b2a40();
  if (iVar3 < iVar6 * 1000000) {
    return;
  }
  uVar9 = uStack_1b8;
  uVar5 = uStack_138;
  uVar7 = uStack_1c0;
LAB_00957ba9:
  *(undefined8 *)(iStack0000000000000010 + 0x168) = uVar9;
  *(undefined8 *)(iStack0000000000000010 + 0x170) = uVar7;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iStack0000000000000010 + 0x178) = uVar5;
  }
  else {
    func_0x00464fa0();
  }
  if ((((*(sdword *)(iStack_180 + 0x14) != 0) || (*(double *)(iStack_180 + 0x30) != 0.0)) ||
      (NAN(*(double *)(iStack_180 + 0x30)))) ||
     ((*(double *)(iStack_180 + 0x38) != 0.0 || (NAN(*(double *)(iStack_180 + 0x38)))))) {
    auVar14 = func_0x00af9ae0((sdword)*(undefined8 *)(iStack_180 + 0x30));
    iStack_1b0 = auVar14._8_8_;
    uStack_140 = auVar14._0_8_;
    auVar14 = func_0x00af9ae0((sdword)*(undefined8 *)(iStack_180 + 0x38));
    iStack_1c8 = auVar14._8_8_;
    uStack_148 = auVar14._0_8_;
    uStack_100 = func_0x0040aa80(*(undefined4 *)(iStack_180 + 0x14));
    puStack_108 = &UNK_00c423e0;
    uStack_f0 = func_0x0040ab80(uStack_140,iStack_1b0);
    puStack_f8 = &UNK_00c42c20;
    uStack_e0 = func_0x0040ab80(uStack_148,iStack_1c8);
    puStack_e8 = &UNK_00c42c20;
    auVar14 = func_0x004cc9c0(&UNK_00ce5aa5,0x14,&puStack_108,3,3);
  }
  else {
    auVar14 = ZEXT816(0);
  }
  uStack_170 = auVar14._0_8_;
  if ((*(sdword *)(iStack_180 + 0x40) == 0) && (*(sdword *)(iStack_180 + 0x44) == 0)) {
    auVar15 = ZEXT816(0);
  }
  else {
    uStack_120 = func_0x0040aa80(*(undefined4 *)(iStack_180 + 0x40));
    puStack_128 = &UNK_00c42e20;
    puStack_110 = (undefined *)func_0x0040aa80(*(undefined4 *)(iStack_180 + 0x44));
    puStack_118 = &UNK_00c42e20;
    auVar15 = func_0x004cc9c0(&UNK_00ce7ce2,0x15,&puStack_128,2,2);
  }
  uStack_190 = auVar15._0_8_;
  cVar2 = *(char *)(iStack0000000000000018 + 0x3c);
  uStack_120 = func_0x0040ab00(((double)(sdword)*(char *)(iStack_180 + 0x48) * 0.0078125 *
                                3.141592653589793 * 180.0) / 3.141592653589793);
  puStack_128 = &UNK_00c415a0;
  puStack_118 = &UNK_00c42460;
  puStack_110 = &runtime_staticuint64s + (uint)*(byte *)(iStack_180 + 0x48) * 8;
  auVar16 = func_0x004cc9c0(&UNK_00cf51b2,0x1c,&puStack_128,2,2);
  uStack_1d8 = auVar16._8_8_;
  uStack_158 = auVar16._0_8_;
  auVar16 = func_0x00af9ae0((sdword)*(undefined8 *)(iStack_180 + 0x18));
  iStack_1b0 = auVar16._8_8_;
  uStack_140 = auVar16._0_8_;
  auVar16 = func_0x00af9ae0((sdword)*(undefined8 *)(iStack_180 + 0x20));
  iStack_1c8 = auVar16._8_8_;
  uStack_148 = auVar16._0_8_;
  auVar16 = func_0x00af9ae0((sdword)*(undefined8 *)(iStack_180 + 0x28));
  uStack_1d0 = auVar16._8_8_;
  uStack_150 = auVar16._0_8_;
  func_0x00465619();
  uStack_90 = func_0x0040ab00(*(undefined8 *)(iStack0000000000000010 + 0x138));
  puStack_98 = &UNK_00c42360;
  uStack_80 = func_0x0040aa80(*(undefined4 *)(iStack_180 + 0x10));
  puStack_88 = &UNK_00c423e0;
  bVar13 = cVar2 != '\0';
  uVar9 = 0;
  if (bVar13) {
    uVar9 = 0xe;
  }
  puVar4 = (undefined *)0x0;
  if (bVar13) {
    puVar4 = &UNK_00cdadfc;
  }
  uStack_70 = func_0x0040ab80(puVar4,uVar9);
  puStack_78 = &UNK_00c42c20;
  uStack_60 = func_0x0040ab80(uStack_140,iStack_1b0);
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040ab80(uStack_148,iStack_1c8);
  puStack_58 = &UNK_00c42c20;
  uStack_40 = func_0x0040ab80(uStack_150,uStack_1d0);
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040ab80(uStack_158,uStack_1d8);
  puStack_38 = &UNK_00c42c20;
  uStack_20 = func_0x0040ab80(uStack_170,auVar14._8_8_);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab80(uStack_190,auVar15._8_8_);
  puStack_18 = &UNK_00c42c20;
  auVar14 = func_0x004cc9c0(&UNK_00d0b84a,0x2d,&puStack_98,9,9);
  func_0x00530e00(*puStack0000000000000008,auVar14._0_8_,auVar14._8_8_);
  return;
}

