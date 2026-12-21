
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_958580(undefined8 param_1,int param_2,float *param_3,int param_4,undefined8 param_5)

{
  byte bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  undefined8 uVar5;
  char cVar6;
  int iVar7;
  undefined8 *puVar8;
  undefined *extraout_RAX;
  int iVar9;
  undefined8 uVar10;
  undefined8 extraout_RAX_00;
  int iVar11;
  uint extraout_RCX;
  uint extraout_RCX_00;
  float *extraout_RCX_01;
  undefined1 uVar12;
  uint uVar13;
  char extraout_BL;
  int extraout_RBX;
  int iVar14;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  undefined1 *unaff_RBP;
  undefined1 uVar15;
  uint extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined *puVar16;
  uint uVar17;
  uint extraout_RDI;
  int extraout_RDI_00;
  int unaff_R14;
  double dVar18;
  double dVar19;
  double dVar20;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar21 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x138)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(float **)((int)register0x00000020 + 0x18) = param_3;
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(int *)(param_2 + 0x140) = *(int *)(param_2 + 0x140) + 1;
      if (param_4 < 0xc) goto LAB_009587ca;
      uVar13 = param_4 - 4;
      fVar2 = *param_3;
      if (3 < uVar13) {
        uVar13 = param_4 - 8;
        fVar3 = param_3[1];
        if (3 < uVar13) {
          fVar4 = param_3[2];
          *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x128) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x128) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x120) = in_XMM15_Qb;
          dVar18 = (double)fVar2;
          *(double *)((int)register0x00000020 + -0x130) = dVar18;
          dVar19 = (double)fVar3;
          *(double *)((int)register0x00000020 + -0x128) = dVar19;
          dVar20 = (double)fVar4;
          *(double *)((int)register0x00000020 + -0x120) = dVar20;
          if (((((dVar18 <= 1.79769313486232e+308) && (-1.79769313486232e+308 <= dVar18)) &&
               (dVar19 <= 1.79769313486232e+308)) &&
              ((-1.79769313486232e+308 <= dVar19 && (dVar20 <= 1.79769313486232e+308)))) &&
             (-1.79769313486232e+308 <= dVar20)) {
            if ((DAT_019743f8 == '\0') || (param_4 < 0xe)) {
              uVar12 = 0;
              uVar15 = 0;
            }
            else {
              uVar12 = *(undefined1 *)(param_3 + 3);
              uVar15 = 1;
            }
            *(undefined1 *)((int)register0x00000020 + -0x171) = uVar15;
            *(undefined1 *)((int)register0x00000020 + -0x173) = uVar12;
            *(undefined8 *)(param_2 + 0x98) = *(undefined8 *)((int)register0x00000020 + -0x130);
            uVar10 = *(undefined8 *)((int)register0x00000020 + -0x120);
            *(undefined8 *)(param_2 + 0xa0) = *(undefined8 *)((int)register0x00000020 + -0x128);
            *(undefined8 *)(param_2 + 0xa8) = uVar10;
            *(undefined1 *)(param_2 + 0xb0) = 1;
            iVar9 = _DAT_019743c0;
            if ((-1 < _DAT_019743c0) && (_DAT_019743c0 < param_4)) {
              bVar1 = *(byte *)((int)param_3 + _DAT_019743c0);
              if (*(char *)(param_2 + 0x1aa1) != '\0') {
                if (bVar1 == (byte)(*(char *)(param_2 + 0x1aa0) + 1U)) {
                  *(int *)(param_2 + 0x1aa8) = *(int *)(param_2 + 0x1aa8) + 1;
                }
                else {
                  *(int *)(param_2 + 0x1ab0) = *(int *)(param_2 + 0x1ab0) + 1;
                }
              }
              *(byte *)((int)register0x00000020 + -0x172) = bVar1;
              if (*(int *)(param_2 + 0x140) < 4) {
                *(int *)((int)register0x00000020 + 0x20) = param_4;
                *(int *)((int)register0x00000020 + -0x158) = iVar9;
                *(float **)((int)register0x00000020 + 0x18) = param_3;
                *(int *)((int)register0x00000020 + -0x138) = param_4 << 1;
                *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x9587a8;
                iVar7 = func_0x0044af40(&UNK_00c42ea0,param_4 << 1);
                iVar9 = *(int *)((int)register0x00000020 + 0x20);
                uVar13 = *(uint *)((int)register0x00000020 + -0x138);
                iVar11 = *(int *)((int)register0x00000020 + 0x18);
                iVar14 = 0;
                uVar17 = 0;
                while( true ) {
                  if (iVar9 <= iVar14) {
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958d77;
                    auVar21 = func_0x0044ee40(0,iVar7,uVar13);
                    *(int *)((int)register0x00000020 + -0xf8) = auVar21._0_8_;
                    *(int *)((int)register0x00000020 + -0x168) = auVar21._8_8_;
                    *(undefined1 **)((int)register0x00000020 + -0x1c8) = unaff_RBP;
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958daf;
                    func_0x00465614();
                    uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x140);
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958dca;
                    uVar10 = func_0x0040ab00(uVar10);
                    *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
                    *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar10;
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958df3;
                    uVar10 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf8),
                                             *(undefined8 *)((int)register0x00000020 + -0x168));
                    *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42c20;
                    *(undefined8 *)((int)register0x00000020 + -0x90) = uVar10;
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958e14;
                    uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x158));
                    *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
                    *(undefined8 *)((int)register0x00000020 + -0x80) = uVar10;
                    *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42ea0;
                    *(undefined **)((int)register0x00000020 + -0x70) =
                         &runtime_staticuint64s +
                         (uint)*(byte *)((int)register0x00000020 + -0x172) * 8;
                    bVar1 = *(byte *)(*(int *)((int)register0x00000020 + 0x10) + 0x1aa0);
                    *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42ea0;
                    *(undefined **)((int)register0x00000020 + -0x60) =
                         &runtime_staticuint64s + (uint)bVar1 * 8;
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958e89;
                    uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x130));
                    *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c415a0;
                    *(undefined8 *)((int)register0x00000020 + -0x50) = uVar10;
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958eb3;
                    uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x128));
                    *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c415a0;
                    *(undefined8 *)((int)register0x00000020 + -0x40) = uVar10;
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958edd;
                    uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x120));
                    *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c415a0;
                    *(undefined8 *)((int)register0x00000020 + -0x30) = uVar10;
                    uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x1aa8);
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958f08;
                    uVar10 = func_0x0040ab00(uVar10);
                    *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
                    *(undefined8 *)((int)register0x00000020 + -0x20) = uVar10;
                    uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x1ab0);
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958f33;
                    uVar10 = func_0x0040ab00(uVar10);
                    *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
                    *(undefined8 *)((int)register0x00000020 + -0x10) = uVar10;
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958f6b;
                    auVar21 = func_0x004cc9c0(&UNK_00d481b5,0x7b,
                                              (undefined1 *)((int)register0x00000020 + -0xa8),10,10)
                    ;
                    uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
                    *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958f85;
                    func_0x00530e00(uVar10,auVar21._0_8_,auVar21._8_8_);
                    param_2 = *(int *)((int)register0x00000020 + 0x10);
                    bVar1 = *(byte *)((int)register0x00000020 + -0x172);
                    goto LAB_00958f93;
                  }
                  bVar1 = *(byte *)(iVar11 + iVar14);
                  if (uVar13 <= uVar17) goto LAB_00958ff0;
                  *(undefined *)(iVar7 + uVar17) = (&UNK_00cde343)[bVar1 >> 4];
                  if (uVar13 <= uVar17 + 1) break;
                  *(undefined *)(uVar17 + 1 + iVar7) = (&UNK_00cde343)[bVar1 & 0xf];
                  iVar14 = iVar14 + 1;
                  uVar17 = uVar17 + 2;
                }
                *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958ff0;
                func_0x00465340(uVar17 + 1,iVar14,uVar13);
                iVar14 = extraout_RBX_00;
                uVar17 = extraout_RDI;
LAB_00958ff0:
                *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958ffb;
                func_0x00465340(uVar17,iVar14,uVar13);
                param_2 = extraout_RBX_01;
                goto LAB_00958ffb;
              }
LAB_00958f93:
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958fb4;
              func_0x00465cc0(param_2 + (uint)bVar1 * 0x18 + 0x1a0,
                              (undefined1 *)((int)register0x00000020 + -0x130),0x18);
              bVar1 = *(byte *)((int)register0x00000020 + -0x172);
              param_2 = *(int *)((int)register0x00000020 + 0x10);
              *(undefined1 *)(param_2 + 0x19a0 + (uint)bVar1) = 1;
              *(byte *)(param_2 + 0x1aa0) = bVar1;
              *(undefined1 *)(param_2 + 0x1aa1) = 1;
              param_1 = *(undefined8 *)((int)register0x00000020 + 8);
            }
            uVar10 = *(undefined8 *)(param_2 + 0xc0);
            uVar5 = *(undefined8 *)(param_2 + 200);
            *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958c5e;
            cVar6 = func_0x00af7780(param_1,uVar10,uVar5);
            if (cVar6 != '\0') {
              uVar10 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
              uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958c8b;
              iVar9 = func_0x00af7480(*(undefined8 *)((int)register0x00000020 + 8),uVar10,uVar5);
              if ((extraout_BL != '\0') && (iVar9 != 0)) {
                *(undefined8 *)((int)register0x00000020 + -0x1b8) =
                     *(undefined8 *)((int)register0x00000020 + -0x130);
                *(undefined8 *)((int)register0x00000020 + -0x1b0) =
                     *(undefined8 *)((int)register0x00000020 + -0x128);
                *(undefined8 *)((int)register0x00000020 + -0x1a8) =
                     *(undefined8 *)((int)register0x00000020 + -0x120);
                *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958cc5;
                func_0x00a75360(*(undefined8 *)((int)register0x00000020 + 8),
                                *(undefined8 *)((int)register0x00000020 + 0x10),iVar9);
              }
              *(undefined8 *)((int)register0x00000020 + -0x1b8) =
                   *(undefined8 *)((int)register0x00000020 + -0x130);
              *(undefined8 *)((int)register0x00000020 + -0x1b0) =
                   *(undefined8 *)((int)register0x00000020 + -0x128);
              *(undefined8 *)((int)register0x00000020 + -0x1a8) =
                   *(undefined8 *)((int)register0x00000020 + -0x120);
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958cfd;
              func_0x0097ea40(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),
                              *(undefined1 *)((int)register0x00000020 + -0x173),
                              *(undefined1 *)((int)register0x00000020 + -0x171));
            }
            param_1 = *(undefined8 *)((int)register0x00000020 + 8);
            param_2 = *(int *)((int)register0x00000020 + 0x10);
          }
LAB_009587ca:
          *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x9587db;
          func_0x0096f680(param_1,param_2,&UNK_00d00262,0x23);
          *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x9587fc;
          func_0x00a2c660(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),&UNK_00d00262,0x23);
          iVar9 = *(int *)((int)register0x00000020 + 0x10);
          if ((*(int *)(iVar9 + 0x140) == 1) ||
             ((*(int *)(iVar9 + 0x50) != 0 && (*(char *)(iVar9 + 0x104) == '\0')))) {
            *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958837;
            auVar21 = func_0x004c3000(&UNK_00cd773b,0xb);
            if ((auVar21._8_8_ == 1) && (*auVar21._0_8_ == '0')) {
              uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x9588c5;
              func_0x00530e00(uVar10,&UNK_00d362c3,0x5d);
            }
            else {
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x95885f;
              auVar21 = func_0x00afa0c0(&UNK_00ce04e2,0x11,&UNK_00d29275,0x4f);
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958879;
              auVar21 = func_0x004dcb20(auVar21._0_8_,auVar21._8_8_,&UNK_0100fed0,1,0,
                                        0xffffffffffffffff);
              puVar8 = auVar21._0_8_;
              if (auVar21._8_8_ == 0) {
                puVar16 = &runtime_zerobase;
                uVar17 = 0;
                uVar13 = 0;
              }
              else {
                *(int *)((int)register0x00000020 + -0x170) = auVar21._8_8_;
                iVar9 = 0;
                uVar13 = 0;
                uVar17 = 0;
                puVar16 = &runtime_zerobase;
                while( true ) {
                  *(uint *)((int)register0x00000020 + -0x150) = uVar13;
                  *(uint *)((int)register0x00000020 + -0x148) = uVar17;
                  *(undefined **)((int)register0x00000020 + -0xe8) = puVar16;
                  *(int *)((int)register0x00000020 + -0x138) = iVar9;
                  *(undefined8 **)((int)register0x00000020 + -0xe0) = puVar8;
                  uVar10 = *puVar8;
                  uVar5 = puVar8[1];
                  *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958b78;
                  auVar21 = func_0x004df1c0(uVar10,uVar5);
                  if (auVar21._8_8_ == 0) {
                    uVar17 = *(uint *)((int)register0x00000020 + -0x148);
                    uVar13 = *(uint *)((int)register0x00000020 + -0x150);
                    puVar16 = *(undefined **)((int)register0x00000020 + -0xe8);
                  }
                  else {
                    iVar9 = *(int *)((int)register0x00000020 + -0x150);
                    uVar13 = iVar9 + 1;
                    uVar17 = *(uint *)((int)register0x00000020 + -0x148);
                    if (uVar17 < uVar13) {
                      *(int *)((int)register0x00000020 + -0xf0) = auVar21._0_8_;
                      *(int *)((int)register0x00000020 + -0x160) = auVar21._8_8_;
                      *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958bc7;
                      func_0x0044b020(&UNK_00c42c20,*(undefined8 *)((int)register0x00000020 + -0xe8)
                                     );
                      uVar13 = extraout_RBX + 1;
                      auVar21._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x160);
                      auVar21._0_8_ = *(undefined8 *)((int)register0x00000020 + -0xf0);
                      iVar9 = *(int *)((int)register0x00000020 + -0x150);
                      puVar16 = extraout_RAX;
                      uVar17 = extraout_RCX;
                    }
                    else {
                      puVar16 = *(undefined **)((int)register0x00000020 + -0xe8);
                    }
                    iVar9 = iVar9 * 0x10;
                    *(int *)(puVar16 + iVar9 + 8) = auVar21._8_8_;
                    if (_runtime_writeBarrier == 0) {
                      *(int *)(puVar16 + iVar9) = auVar21._0_8_;
                    }
                    else {
                      *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958c0a;
                      func_0x00464ea0(auVar21._0_8_,auVar21._8_8_,uVar17,puVar16 + iVar9);
                      uVar13 = extraout_RSI;
                      uVar17 = extraout_RCX_00;
                    }
                  }
                  iVar9 = *(int *)((int)register0x00000020 + -0x138) + 1;
                  if (*(int *)((int)register0x00000020 + -0x170) <= iVar9) break;
                  puVar8 = (undefined8 *)(*(int *)((int)register0x00000020 + -0xe0) + 0x10);
                }
              }
              *(uint *)((int)register0x00000020 + -0x148) = uVar17;
              *(uint *)((int)register0x00000020 + -0x150) = uVar13;
              *(undefined **)((int)register0x00000020 + -0xe8) = puVar16;
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x9589a5;
              uVar10 = func_0x00afa020(&UNK_00ce0504,0x11,0x4b0);
              *(undefined8 *)((int)register0x00000020 + -0x140) = uVar10;
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x9589cd;
              auVar21 = func_0x004dd340(*(undefined8 *)((int)register0x00000020 + -0xe8),
                                        *(undefined8 *)((int)register0x00000020 + -0x150),
                                        *(undefined8 *)((int)register0x00000020 + -0x148),
                                        &UNK_00cd0758,2);
              *(int *)((int)register0x00000020 + -0xd8) = auVar21._0_8_;
              *(int *)((int)register0x00000020 + -0x138) = auVar21._8_8_;
              *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x9589f9;
              uVar10 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x140));
              *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar10;
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958a25;
              uVar10 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xd8),
                                       *(undefined8 *)((int)register0x00000020 + -0x138));
              *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar10;
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958a5d;
              auVar21 = func_0x004cc9c0(&UNK_00d378de,0x5f,
                                        (undefined1 *)((int)register0x00000020 + -200),2,2);
              uVar10 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958a76;
              func_0x00530e00(uVar10,auVar21._0_8_,auVar21._8_8_);
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958a85;
              puVar8 = (undefined8 *)func_0x0040d440(&UNK_00c92aa0);
              *puVar8 = &tx2_internal_server___Server__onAvatarUpdate_func1;
              if (_runtime_writeBarrier == 0) {
                uVar10 = *(undefined8 *)((int)register0x00000020 + 8);
                puVar8[1] = uVar10;
                puVar8[2] = *(undefined8 *)((int)register0x00000020 + 0x10);
              }
              else {
                uVar10 = *(undefined8 *)((int)register0x00000020 + 8);
                *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958ac5;
                func_0x00464fc0();
                *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958ad6;
                puVar8 = (undefined8 *)func_0x00465000();
              }
              puVar8[4] = *(undefined8 *)((int)register0x00000020 + -0x150);
              puVar8[5] = *(undefined8 *)((int)register0x00000020 + -0x148);
              if (_runtime_writeBarrier == 0) {
                puVar8[3] = *(undefined8 *)((int)register0x00000020 + -0xe8);
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958b10;
                puVar8 = (undefined8 *)func_0x00465020();
              }
              *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958b27;
              func_0x0094fde0(uVar10,*(int *)((int)register0x00000020 + -0x140) * 1000000,puVar8);
            }
            iVar9 = *(int *)((int)register0x00000020 + 0x10);
          }
          iVar9 = *(int *)(iVar9 + 0x140);
          iVar11 = iVar9 * -0x70a3d70a3d70a3d7;
          if ((iVar11 << 0x3d | iVar11 + 0x51eb851eb851eb8U >> 3) < 0x147ae147ae147af) {
            *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958909;
            auVar21 = func_0x00477c60(iVar9,10);
            *(undefined8 *)((int)register0x00000020 + -0xd0) =
                 **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x958948;
            auVar21 = func_0x0044eb40((undefined1 *)((int)register0x00000020 + -0x118),&UNK_00cd6f9a
                                      ,10,auVar21._0_8_,auVar21._8_8_,&UNK_00cde1e3,0x10);
            *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x95895b;
            func_0x00530e00(*(undefined8 *)((int)register0x00000020 + -0xd0),auVar21._0_8_,
                            auVar21._8_8_);
          }
          return;
        }
LAB_00958ffb:
        *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x959008;
        func_0x00465340(3,param_2,uVar13);
        param_2 = extraout_RBX_02;
      }
      *(undefined8 *)((int)register0x00000020 + -0x1c0) = 0x959015;
      func_0x00465340(3,param_2,uVar13);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x1b8);
      param_1 = extraout_RAX_00;
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_03;
      param_5 = extraout_RSI_00;
      param_4 = extraout_RDI_00;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(float **)((int)register0x00000020 + 0x18) = param_3;
    *(int *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x959034;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(float **)((int)register0x00000020 + 0x18);
    param_4 = *(int *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
  } while( true );
}

