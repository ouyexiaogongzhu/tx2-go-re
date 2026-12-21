
float * func_77f400(undefined1 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                   undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  byte bVar1;
  int *piVar2;
  short *psVar3;
  sdword *psVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  float fVar7;
  float *pfVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  float *extraout_RAX_01;
  int iVar11;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 uVar12;
  int extraout_RCX_01;
  int iVar13;
  undefined8 extraout_RCX_02;
  undefined *puVar14;
  uint uVar15;
  uint uVar16;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int iVar17;
  int extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 unaff_RBP;
  uint extraout_RSI;
  uint uVar18;
  uint extraout_RSI_00;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RDI;
  undefined1 *puVar19;
  int extraout_R8;
  undefined8 extraout_R8_00;
  uint extraout_R9;
  undefined8 extraout_R9_00;
  undefined8 extraout_R10;
  int unaff_R14;
  bool bVar20;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Db;
  double dVar21;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar22 [16];
  
  do {
    puVar19 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x438)) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + 0x50) = param_8;
      *(undefined8 *)((int)register0x00000020 + -0x2d8) = param_8;
      *(undefined8 *)((int)register0x00000020 + 0x48) = param_7;
      *(undefined1 *)((int)register0x00000020 + 0x18) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_3;
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x38) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x40) = param_6;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f485;
      func_0x0077c8e0(*(undefined1 *)((int)register0x00000020 + 0x18),
                      *(undefined8 *)((int)register0x00000020 + 0x20));
      *(undefined8 *)((int)register0x00000020 + -0x110) =
           *(undefined8 *)((int)register0x00000020 + -0x4b8);
      *(undefined1 **)((int)register0x00000020 + -0x4c8) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f4af;
      func_0x00465900();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x4c8);
      piVar2 = *(int **)((int)register0x00000020 + -0x110);
      if ((*(int *)((int)register0x00000020 + -0x108) == 8) && (*piVar2 == 0x65636e6575716573)) {
        iVar11 = *(int *)((int)register0x00000020 + -0x40);
        if ((*(char *)((int)register0x00000020 + -0x46) == '\0') || (iVar11 < 1)) {
          iVar11 = 0;
        }
        *(undefined1 *)((int)register0x00000020 + -0x4b8) =
             *(undefined1 *)((int)register0x00000020 + 8);
        *(undefined1 *)((int)register0x00000020 + -0x4b7) =
             *(undefined1 *)((int)register0x00000020 + 9);
        *(undefined8 *)((int)register0x00000020 + -0x4b0) =
             *(undefined8 *)((int)register0x00000020 + 0x10);
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f577;
        pfVar8 = (float *)func_0x00780440(*(undefined1 *)((int)register0x00000020 + -0xa8),
                                          *(undefined8 *)((int)register0x00000020 + -0xa0),
                                          *(undefined8 *)((int)register0x00000020 + -0x98),
                                          *(undefined8 *)((int)register0x00000020 + -0x90),
                                          *(undefined8 *)((int)register0x00000020 + -0x88),
                                          *(undefined8 *)((int)register0x00000020 + -0x80),
                                          *(undefined8 *)((int)register0x00000020 + 0x48),
                                          *(undefined8 *)((int)register0x00000020 + -0x2d8),iVar11);
        return pfVar8;
      }
      if (*(int *)((int)register0x00000020 + -0x108) == 6) {
        if ((sdword)*piVar2 == 0x75727473) {
          if (*(short *)((int)piVar2 + 4) == 0x7463) {
            *(undefined8 *)((int)register0x00000020 + -0x270) =
                 *(undefined8 *)((int)register0x00000020 + -0xa8);
            *(undefined8 *)((int)register0x00000020 + -0x268) =
                 *(undefined8 *)((int)register0x00000020 + -0xa0);
            *(undefined8 *)((int)register0x00000020 + -0x260) =
                 *(undefined8 *)((int)register0x00000020 + -0x98);
            *(undefined8 *)((int)register0x00000020 + -600) =
                 *(undefined8 *)((int)register0x00000020 + -0x90);
            *(undefined4 *)((int)register0x00000020 + -0x250) =
                 *(undefined4 *)((int)register0x00000020 + -0x88);
            *(undefined4 *)((int)register0x00000020 + -0x24c) =
                 *(undefined4 *)((int)register0x00000020 + -0x84);
            *(undefined4 *)((int)register0x00000020 + -0x248) =
                 *(undefined4 *)((int)register0x00000020 + -0x80);
            *(undefined4 *)((int)register0x00000020 + -0x244) =
                 *(undefined4 *)((int)register0x00000020 + -0x7c);
            bVar20 = *(char *)((int)register0x00000020 + -0x270) != '\0';
          }
          else {
            bVar20 = false;
          }
        }
        else {
          bVar20 = false;
        }
      }
      else {
        bVar20 = false;
      }
      if (bVar20) {
        iVar11 = *(int *)((int)register0x00000020 + -0x40);
        if ((*(char *)((int)register0x00000020 + -0x46) == '\0') || (iVar11 < 1)) {
          iVar11 = 0;
        }
        *(undefined1 *)((int)register0x00000020 + -0x4b8) =
             *(undefined1 *)((int)register0x00000020 + 8);
        *(undefined1 *)((int)register0x00000020 + -0x4b7) =
             *(undefined1 *)((int)register0x00000020 + 9);
        *(undefined8 *)((int)register0x00000020 + -0x4b0) =
             *(undefined8 *)((int)register0x00000020 + 0x10);
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x7802f7;
        pfVar8 = (float *)func_0x00780440(*(undefined1 *)((int)register0x00000020 + -0xa8),
                                          *(undefined8 *)((int)register0x00000020 + -0xa0),
                                          *(undefined8 *)((int)register0x00000020 + -0x98),
                                          *(undefined8 *)((int)register0x00000020 + -0x90),
                                          *(undefined8 *)((int)register0x00000020 + -0x88),
                                          *(undefined8 *)((int)register0x00000020 + -0x80),
                                          *(undefined8 *)((int)register0x00000020 + 0x48),
                                          *(undefined8 *)((int)register0x00000020 + -0x2d8),iVar11);
        return pfVar8;
      }
      if (((*(int *)((int)register0x00000020 + -0x108) == 6) &&
          (**(sdword **)((int)register0x00000020 + -0x110) == 0x75727473)) &&
         ((short)(*(sdword **)((int)register0x00000020 + -0x110))[1] == 0x7463)) {
        if (0 < *(int *)((int)register0x00000020 + -0xd0)) {
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f71e;
          pfVar8 = (float *)func_0x00780900(*(int *)((int)register0x00000020 + -0xd0),
                                            *(undefined8 *)((int)register0x00000020 + 0x48),
                                            *(undefined8 *)((int)register0x00000020 + -0x2d8));
          return pfVar8;
        }
        iVar11 = *(int *)((int)register0x00000020 + -0x30);
        puVar14 = *(undefined **)((int)register0x00000020 + -0x38);
        if (iVar11 == 0) {
          iVar11 = 1;
          puVar14 = &UNK_00cd071f;
        }
        *(int *)((int)register0x00000020 + -0x380) = iVar11;
        *(undefined **)((int)register0x00000020 + -0x308) = puVar14;
        *(undefined8 *)((int)register0x00000020 + -0x2c0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x2b8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x2a8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f688;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf0),
                                *(undefined8 *)((int)register0x00000020 + -0xe8));
        *(undefined **)((int)register0x00000020 + -0x2c0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x2b8) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f6b4;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x308),
                                *(undefined8 *)((int)register0x00000020 + -0x380));
        *(undefined **)((int)register0x00000020 + -0x2b0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x2a8) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f6ec;
        func_0x004c9b40(&UNK_00d3ce54,0x67,(undefined1 *)((int)register0x00000020 + -0x2c0),2,2);
        return (float *)0x0;
      }
      psVar3 = *(short **)((int)register0x00000020 + -0xe0);
      iVar11 = *(int *)((int)register0x00000020 + -0xd8);
      if (iVar11 == 0) {
        if (*(int *)((int)register0x00000020 + -0x60) == 0) {
          auVar22 = ZEXT816(0);
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x780090;
          auVar22 = func_0x0044eaa0(0,&UNK_00cdfd63,0x10,
                                    *(undefined8 *)((int)register0x00000020 + -0x68));
        }
        *(int *)((int)register0x00000020 + -0x300) = auVar22._0_8_;
        *(int *)((int)register0x00000020 + -0x378) = auVar22._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0x2a0) =
             *(undefined8 *)((int)register0x00000020 + 0x18);
        *(undefined8 *)((int)register0x00000020 + -0x298) =
             *(undefined8 *)((int)register0x00000020 + 0x20);
        *(undefined8 *)((int)register0x00000020 + -0x290) =
             *(undefined8 *)((int)register0x00000020 + 0x28);
        *(undefined8 *)((int)register0x00000020 + -0x288) =
             *(undefined8 *)((int)register0x00000020 + 0x30);
        *(undefined4 *)((int)register0x00000020 + -0x280) =
             *(undefined4 *)((int)register0x00000020 + 0x38);
        *(undefined4 *)((int)register0x00000020 + -0x27c) =
             *(undefined4 *)((int)register0x00000020 + 0x3c);
        *(undefined4 *)((int)register0x00000020 + -0x278) =
             *(undefined4 *)((int)register0x00000020 + 0x40);
        *(undefined4 *)((int)register0x00000020 + -0x274) =
             *(undefined4 *)((int)register0x00000020 + 0x44);
        bVar1 = *(byte *)((int)register0x00000020 + -0x2a0);
        if (bVar1 < 0x69) {
          if (bVar1 == 0x4f) {
            *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x78013b;
            auVar22 = func_0x0044eaa0(0,&UNK_00cd1d60,5,
                                      *(undefined8 *)((int)register0x00000020 + -0x288),
                                      *(undefined8 *)((int)register0x00000020 + -0x280));
            goto LAB_00780196;
          }
          if (bVar1 == 0x68) {
            *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x78010d;
            auVar22 = func_0x0044eaa0(0,&UNK_00cd1d60,5,
                                      *(undefined8 *)((int)register0x00000020 + -0x288),
                                      *(undefined8 *)((int)register0x00000020 + -0x280));
            goto LAB_00780196;
          }
        }
        else {
          if (bVar1 == 0x6f) {
            *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x780190;
            auVar22 = func_0x0044eaa0(0,&UNK_00cd517d,9,
                                      *(undefined8 *)((int)register0x00000020 + -0x298),
                                      *(undefined8 *)((int)register0x00000020 + -0x290));
            goto LAB_00780196;
          }
          if (bVar1 == 0x73) {
            auVar22 = *(undefined1 (*) [16])((int)register0x00000020 + -0x298);
            goto LAB_00780196;
          }
        }
        auVar22._8_8_ = 8;
        auVar22._0_8_ = &UNK_00cd42a6;
LAB_00780196:
        *(undefined8 *)((int)register0x00000020 + -0x240) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x238) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x230) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x228) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x220) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x218) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x7801bc;
        uVar9 = func_0x0040ab80(auVar22._0_8_,auVar22._8_8_);
        *(undefined **)((int)register0x00000020 + -0x240) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x238) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x7801e8;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x78),
                                *(undefined8 *)((int)register0x00000020 + -0x70));
        *(undefined **)((int)register0x00000020 + -0x230) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x228) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x780214;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x300),
                                *(undefined8 *)((int)register0x00000020 + -0x378));
        *(undefined **)((int)register0x00000020 + -0x220) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x218) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x78024c;
        func_0x004c9b40(&UNK_00d261c1,0x4c,(undefined1 *)((int)register0x00000020 + -0x240),3,3);
        return (float *)0x0;
      }
      if (iVar11 == 2) {
        if (*psVar3 == 0x3869) {
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x780028;
          uVar9 = func_0x0077f0a0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                  *(undefined8 *)((int)register0x00000020 + -0x2d8));
          *(undefined8 *)((int)register0x00000020 + -0x338) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x78003c;
          pfVar8 = (float *)func_0x0040d440(&UNK_00c45360);
          *(char *)pfVar8 = (char)*(undefined8 *)((int)register0x00000020 + -0x338);
          return pfVar8;
        }
        if (*psVar3 == 0x3875) {
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77ffd9;
          uVar9 = func_0x0077f0a0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                  *(undefined8 *)((int)register0x00000020 + -0x2d8));
          *(undefined8 *)((int)register0x00000020 + -0x338) = uVar9;
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77ffed;
          pfVar8 = (float *)func_0x0040d440(&UNK_00c45360);
          *(char *)pfVar8 = (char)*(undefined8 *)((int)register0x00000020 + -0x338);
          return pfVar8;
        }
LAB_0077ff51:
        *(undefined8 *)((int)register0x00000020 + -0x2d0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x2c8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77ff6f;
        uVar9 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xe0),
                                *(undefined8 *)((int)register0x00000020 + -0xd8));
        *(undefined **)((int)register0x00000020 + -0x2d0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x2c8) = uVar9;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77ffa7;
        func_0x004c9b40(&UNK_00d07e0a,0x2a,(undefined1 *)((int)register0x00000020 + -0x2d0),1,1);
        return (float *)0x0;
      }
      *(short **)((int)register0x00000020 + -0x2e0) = psVar3;
      if (iVar11 == 3) {
        *(undefined8 *)((int)register0x00000020 + -0x330) = 3;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fa25;
        iVar11 = func_0x00402660(psVar3,3,&UNK_00cd0d0f,3);
        if (iVar11 < 1) {
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fa4f;
          iVar11 = func_0x00402660(*(undefined8 *)((int)register0x00000020 + -0x2e0),
                                   *(undefined8 *)((int)register0x00000020 + -0x330),&UNK_00cd0cee,3
                                  );
          if (iVar11 < 1) {
            psVar3 = *(short **)((int)register0x00000020 + -0x2e0);
            if ((*psVar3 == 0x3366) && ((char)psVar3[1] == '2')) {
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fa85;
              uVar9 = func_0x0044af40(&UNK_00c42ea0,4,4);
              *(undefined8 *)((int)register0x00000020 + -0x2e8) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77faa5;
              dVar21 = (double)func_0x0077ecc0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                               *(undefined8 *)((int)register0x00000020 + -0x2d8));
              pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
              *pfVar8 = (float)dVar21;
              return pfVar8;
            }
            if ((*psVar3 == 0x3666) && ((char)psVar3[1] == '4')) {
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fafa;
              uVar9 = func_0x0044af40(&UNK_00c42ea0,8,8);
              *(undefined8 *)((int)register0x00000020 + -0x2e8) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fb17;
              uVar9 = func_0x0077ecc0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                      *(undefined8 *)((int)register0x00000020 + -0x2d8));
              pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
              *(undefined8 *)pfVar8 = uVar9;
              return pfVar8;
            }
          }
          else {
            psVar3 = *(short **)((int)register0x00000020 + -0x2e0);
            if ((*psVar3 == 0x3169) && ((char)psVar3[1] == '6')) {
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fb68;
              uVar9 = func_0x0044af40(&UNK_00c42ea0,2,2);
              *(undefined8 *)((int)register0x00000020 + -0x2e8) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fb85;
              uVar5 = func_0x0077f0a0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                      *(undefined8 *)((int)register0x00000020 + -0x2d8));
              pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
              *(undefined2 *)pfVar8 = uVar5;
              return pfVar8;
            }
            if ((*psVar3 == 0x3369) && ((char)psVar3[1] == '2')) {
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fbda;
              uVar9 = func_0x0044af40(&UNK_00c42ea0,4,4);
              *(undefined8 *)((int)register0x00000020 + -0x2e8) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fbf7;
              fVar7 = (float)func_0x0077f0a0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                             *(undefined8 *)((int)register0x00000020 + -0x2d8));
              pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
              *pfVar8 = fVar7;
              return pfVar8;
            }
          }
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fc45;
          iVar11 = func_0x00402660(*(undefined8 *)((int)register0x00000020 + -0x2e0),
                                   *(undefined8 *)((int)register0x00000020 + -0x330),&UNK_00cd0dba,3
                                  );
          if (iVar11 < 1) {
            psVar3 = *(short **)((int)register0x00000020 + -0x2e0);
            if ((*psVar3 == 0x3669) && ((char)psVar3[1] == '4')) {
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fc77;
              uVar9 = func_0x0044af40(&UNK_00c42ea0,8,8);
              *(undefined8 *)((int)register0x00000020 + -0x2e8) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fc94;
              uVar9 = func_0x0077f0a0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                      *(undefined8 *)((int)register0x00000020 + -0x2d8));
              pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
              *(undefined8 *)pfVar8 = uVar9;
              return pfVar8;
            }
            if ((*psVar3 == 0x7473) && ((char)psVar3[1] == 'r')) {
              if (*(int *)((int)register0x00000020 + 0x48) == 0) {
                auVar22 = ZEXT816(0);
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fcf9;
                auVar22 = func_0x0077c420(*(int *)((int)register0x00000020 + 0x48),
                                          *(undefined8 *)((int)register0x00000020 + -0x2d8));
              }
              if (*(char *)((int)register0x00000020 + 8) == '\0') {
                *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fd1f;
                func_766620();
                uVar9 = extraout_RAX_00;
                uVar12 = extraout_RCX_00;
                iVar11 = extraout_RBX_00;
              }
              else {
                *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fd18;
                func_0x0044efe0((undefined1 *)((int)register0x00000020 + -0x328),auVar22._0_8_,
                                auVar22._8_8_);
                uVar9 = extraout_RAX;
                uVar12 = extraout_RCX;
                iVar11 = extraout_RBX;
              }
              *(undefined8 *)((int)register0x00000020 + -0x370) = uVar12;
              *(undefined8 *)((int)register0x00000020 + -0x2f8) = uVar9;
              if (0xff < iVar11) {
                iVar11 = 0xff;
              }
              *(int *)((int)register0x00000020 + -0x358) = iVar11;
              iVar11 = iVar11 + 1;
              *(int *)((int)register0x00000020 + -0x368) = iVar11;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fd65;
              auVar22 = func_0x0044af40(&UNK_00c42ea0,iVar11,iVar11);
              pfVar8 = auVar22._0_8_;
              if (*(int *)((int)register0x00000020 + -0x368) != 0) {
                uVar15 = *(uint *)((int)register0x00000020 + -0x358);
                *(char *)pfVar8 = (char)uVar15;
                puVar19 = (undefined1 *)((uint)((dword)((int)-uVar15 >> 0x3f) & 1) + (int)pfVar8);
                if (uVar15 <= *(uint *)((int)register0x00000020 + -0x370)) {
                  if (*(undefined1 **)((int)register0x00000020 + -0x2f8) != puVar19) {
                    *(float **)((int)register0x00000020 + -0x2e8) = pfVar8;
                    *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fdc9;
                    func_0x00465cc0(puVar19,*(undefined1 **)((int)register0x00000020 + -0x2f8),
                                    uVar15);
                    pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
                  }
                  return pfVar8;
                }
                *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x78030f;
                func_0x004653c0(pfVar8,auVar22._8_8_,uVar15);
              }
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x780316;
              func_0x00465340(0);
              dVar21 = (double)CONCAT44(extraout_XMM0_Db,extraout_XMM0_Da);
              pfVar8 = extraout_RAX_01;
              iVar13 = extraout_RCX_01;
              iVar17 = extraout_RBX_01;
              uVar18 = extraout_RSI;
              iVar11 = extraout_R8;
              uVar15 = extraout_R9;
              goto LAB_00780316;
            }
          }
          else {
            psVar3 = *(short **)((int)register0x00000020 + -0x2e0);
            if ((*psVar3 == 0x3175) && ((char)psVar3[1] == '6')) {
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fe19;
              uVar9 = func_0x0044af40(&UNK_00c42ea0,2,2);
              *(undefined8 *)((int)register0x00000020 + -0x2e8) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fe36;
              uVar5 = func_0x0077f0a0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                      *(undefined8 *)((int)register0x00000020 + -0x2d8));
              pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
              *(undefined2 *)pfVar8 = uVar5;
              return pfVar8;
            }
            if ((*psVar3 == 0x3375) && ((char)psVar3[1] == '2')) {
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fe85;
              uVar9 = func_0x0044af40(&UNK_00c42ea0,4,4);
              *(undefined8 *)((int)register0x00000020 + -0x2e8) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fea5;
              fVar7 = (float)func_0x0077f0a0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                             *(undefined8 *)((int)register0x00000020 + -0x2d8));
              pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
              *pfVar8 = fVar7;
              return pfVar8;
            }
            if ((*psVar3 == 0x3675) && ((char)psVar3[1] == '4')) {
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77fef0;
              uVar9 = func_0x0077f0a0(*(undefined8 *)((int)register0x00000020 + 0x48),
                                      *(undefined8 *)((int)register0x00000020 + -0x2d8));
              *(undefined8 *)((int)register0x00000020 + -0x350) = uVar9;
              *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77ff0c;
              pfVar8 = (float *)func_0x0044af40(&UNK_00c42ea0,8,8);
              iVar11 = *(int *)((int)register0x00000020 + -0x350);
              if (iVar11 < 0) {
                iVar11 = 0;
              }
              *(int *)pfVar8 = iVar11;
              return pfVar8;
            }
          }
        }
        goto LAB_0077ff51;
      }
      if (iVar11 != 4) goto LAB_0077ff51;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f785;
      iVar11 = func_0x00402660(psVar3,4,&UNK_00cd162e,4);
      if (iVar11 < 1) {
        if (**(sdword **)((int)register0x00000020 + -0x2e0) == 0x626f6c62) {
          if (*(undefined **)((int)register0x00000020 + 0x48) == &UNK_00c40180) {
            return (float *)**(undefined8 **)((int)register0x00000020 + -0x2d8);
          }
          if (*(undefined **)((int)register0x00000020 + 0x48) == &UNK_00c42c20) {
            uVar9 = **(undefined8 **)((int)register0x00000020 + -0x2d8);
            uVar12 = (*(undefined8 **)((int)register0x00000020 + -0x2d8))[1];
            *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f80e;
            pfVar8 = (float *)func_0x0044efe0(0,uVar9,uVar12);
            return pfVar8;
          }
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f83a;
          func_0x004c9b40(&UNK_00d1072c,0x32,0,0,0);
          return (float *)0x0;
        }
        if (**(sdword **)((int)register0x00000020 + -0x2e0) != 0x3474616d) goto LAB_0077ff51;
      }
      else {
        psVar4 = *(sdword **)((int)register0x00000020 + -0x2e0);
        if (((*psVar4 != 0x32636576) && (*psVar4 != 0x33636576)) && (*psVar4 != 0x34636576))
        goto LAB_0077ff51;
      }
      *(undefined8 *)((int)register0x00000020 + -0x210) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x208) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x200) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x1f0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x1e8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x4c8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f8b1;
      func_0x00465602();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x4c8);
      *(undefined1 **)((int)register0x00000020 + -0x200) =
           (undefined1 *)((int)register0x00000020 + -0x1e0);
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f8ca;
      uVar6 = func_0x0044fd20();
      *(undefined4 *)((int)register0x00000020 + -0x204) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f8f1;
      puVar10 = (undefined8 *)
                func_0x00412b60(&UNK_00c5a800,(undefined1 *)((int)register0x00000020 + -0x210),
                                &UNK_00cd17ce,4);
      *puVar10 = 2;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f918;
      puVar10 = (undefined8 *)
                func_0x00412b60(&UNK_00c5a800,(undefined1 *)((int)register0x00000020 + -0x210),
                                &UNK_00cd17d2,4);
      *puVar10 = 3;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f93f;
      puVar10 = (undefined8 *)
                func_0x00412b60(&UNK_00c5a800,(undefined1 *)((int)register0x00000020 + -0x210),
                                &UNK_00cd17d6,4);
      *puVar10 = 4;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f966;
      puVar10 = (undefined8 *)
                func_0x00412b60(&UNK_00c5a800,(undefined1 *)((int)register0x00000020 + -0x210),
                                &UNK_00cd162e,4);
      *puVar10 = 0x10;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f991;
      puVar10 = (undefined8 *)
                func_0x00412360(&UNK_00c5a800,(undefined1 *)((int)register0x00000020 + -0x210),
                                *(undefined8 *)((int)register0x00000020 + -0xe0),
                                *(undefined8 *)((int)register0x00000020 + -0xd8));
      *(undefined8 *)((int)register0x00000020 + -0x360) = *puVar10;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f9b1;
      auVar22 = func_0x0077f200(*(undefined8 *)((int)register0x00000020 + 0x48),
                                *(undefined8 *)((int)register0x00000020 + -0x2d8));
      *(int *)((int)register0x00000020 + -0x2f0) = auVar22._0_8_;
      *(int *)((int)register0x00000020 + -0x340) = auVar22._8_8_;
      *(int *)((int)register0x00000020 + -0x330) = *(int *)((int)register0x00000020 + -0x360) << 2;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x77f9e5;
      pfVar8 = (float *)func_0x0044af40(&UNK_00c42ea0,
                                        *(int *)((int)register0x00000020 + -0x360) << 2);
      *(float **)((int)register0x00000020 + -0x2e8) = pfVar8;
      iVar13 = *(int *)((int)register0x00000020 + -0x360);
      uVar15 = *(uint *)((int)register0x00000020 + -0x330);
      iVar17 = *(int *)((int)register0x00000020 + -0x340);
      iVar11 = 0;
      while( true ) {
        puVar19 = (undefined1 *)((int)register0x00000020 + -0x4b8);
        if (iVar13 <= iVar11) {
          return pfVar8;
        }
        if (iVar11 < iVar17) {
          *(int *)((int)register0x00000020 + -0x348) = iVar11;
          uVar9 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2f0) + iVar11 * 0x10);
          uVar12 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x2f0) + 8 + iVar11 * 0x10);
          *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x78035b;
          dVar21 = (double)func_0x0077ecc0(uVar9,uVar12);
          pfVar8 = *(float **)((int)register0x00000020 + -0x2e8);
          iVar13 = *(int *)((int)register0x00000020 + -0x360);
          uVar15 = *(uint *)((int)register0x00000020 + -0x330);
          iVar17 = *(int *)((int)register0x00000020 + -0x340);
          iVar11 = *(int *)((int)register0x00000020 + -0x348);
        }
        else {
          dVar21 = 0.0;
        }
        uVar18 = iVar11 * 4;
        uVar16 = uVar15;
        if (uVar15 < uVar18) goto LAB_007803d5;
        uVar16 = uVar15 + iVar11 * -4;
        uVar18 = (int)(uVar18 - uVar15) >> 0x3f & uVar18;
        if (uVar16 < 4) break;
LAB_00780316:
        *(float *)((int)pfVar8 + uVar18) = (float)dVar21;
        iVar11 = iVar11 + 1;
      }
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x7803d5;
      func_0x00465340(3,iVar17,uVar16);
      iVar17 = extraout_RBX_02;
      uVar18 = extraout_RSI_00;
LAB_007803d5:
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = 0x7803e5;
      param_1 = func_0x00465400(uVar18,iVar17,uVar16);
      param_3 = extraout_RCX_02;
      param_2 = extraout_RBX_03;
      param_5 = extraout_RSI_01;
      param_4 = extraout_RDI;
      param_6 = extraout_R8_00;
      param_7 = extraout_R9_00;
      param_8 = extraout_R10;
    }
    puVar19[0x18] = param_1;
    *(undefined8 *)(puVar19 + 0x20) = param_2;
    *(undefined8 *)(puVar19 + 0x28) = param_3;
    *(undefined8 *)(puVar19 + 0x30) = param_4;
    *(undefined8 *)(puVar19 + 0x38) = param_5;
    *(undefined8 *)(puVar19 + 0x40) = param_6;
    *(undefined8 *)(puVar19 + 0x48) = param_7;
    *(undefined8 *)(puVar19 + 0x50) = param_8;
    *(undefined8 *)(puVar19 + -8) = 0x780412;
    func_0x00462c60();
    param_1 = puVar19[0x18];
    param_2 = *(undefined8 *)(puVar19 + 0x20);
    param_3 = *(undefined8 *)(puVar19 + 0x28);
    param_4 = *(undefined8 *)(puVar19 + 0x30);
    param_5 = *(undefined8 *)(puVar19 + 0x38);
    param_6 = *(undefined8 *)(puVar19 + 0x40);
    param_7 = *(undefined8 *)(puVar19 + 0x48);
    param_8 = *(undefined8 *)(puVar19 + 0x50);
    register0x00000020 = (BADSPACEBASE *)puVar19;
  } while( true );
}

