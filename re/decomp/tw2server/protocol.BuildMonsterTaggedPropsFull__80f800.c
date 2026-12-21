
void func_80f800(undefined2 param_1,undefined2 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined4 param_8,
                undefined4 param_9)

{
  sdword sVar1;
  undefined8 uVar2;
  undefined1 *puVar3;
  undefined1 *extraout_RAX;
  undefined1 *extraout_RAX_00;
  undefined1 *extraout_RAX_01;
  undefined1 *extraout_RAX_02;
  undefined1 *extraout_RAX_03;
  undefined1 *extraout_RAX_04;
  undefined1 *extraout_RAX_05;
  undefined1 *extraout_RAX_06;
  undefined1 *extraout_RAX_07;
  undefined1 *extraout_RAX_08;
  undefined1 *extraout_RAX_09;
  undefined1 *extraout_RAX_10;
  int extraout_RAX_11;
  int extraout_RAX_12;
  int extraout_RAX_13;
  sdword sVar4;
  undefined8 extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  uint extraout_RCX_02;
  uint extraout_RCX_03;
  uint extraout_RCX_04;
  uint extraout_RCX_05;
  uint extraout_RCX_06;
  uint extraout_RCX_07;
  uint extraout_RCX_08;
  uint extraout_RCX_09;
  uint extraout_RCX_10;
  uint extraout_RCX_11;
  uint extraout_RCX_12;
  uint uVar5;
  uint extraout_RCX_13;
  uint extraout_RCX_14;
  uint extraout_RCX_15;
  uint extraout_RCX_16;
  uint extraout_RCX_17;
  uint extraout_RCX_18;
  uint uVar6;
  uint extraout_RCX_19;
  uint extraout_RCX_20;
  uint extraout_RCX_21;
  undefined8 extraout_RCX_22;
  int iVar7;
  uint uVar8;
  undefined2 extraout_BX;
  int iVar9;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  int extraout_RBX_04;
  int extraout_RBX_05;
  int extraout_RBX_06;
  int extraout_RBX_07;
  int extraout_RBX_08;
  int extraout_RBX_09;
  int extraout_RBX_10;
  int extraout_RBX_11;
  int extraout_RBX_12;
  int extraout_RBX_13;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  sdword sVar10;
  int iVar11;
  undefined8 extraout_R8;
  uint uVar12;
  undefined8 extraout_R9;
  undefined4 extraout_R10D;
  undefined4 extraout_R11D;
  int unaff_R14;
  undefined1 auVar13 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x70)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 0x30) = param_3;
      *(undefined2 *)((int)register0x00000020 + 0x28) = param_1;
      *(undefined2 *)((int)register0x00000020 + 0x2a) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x50) = param_7;
      *(undefined4 *)((int)register0x00000020 + 0x58) = param_8;
      *(undefined4 *)((int)register0x00000020 + 0x5c) = param_9;
      *(undefined8 *)((int)register0x00000020 + 0x48) = param_6;
      *(undefined8 *)((int)register0x00000020 + 0x40) = param_5;
      *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80f879;
      uVar2 = func_0x0044efe0((undefined1 *)((int)register0x00000020 + -0x40),param_3,param_4);
      *(undefined8 *)((int)register0x00000020 + -0x10) = uVar2;
      *(undefined8 *)((int)register0x00000020 + -0x78) = extraout_RCX;
      *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80f894;
      auVar13 = func_0x00531d80();
      uVar8 = auVar13._0_8_;
      if (uVar8 <= *(uint *)((int)register0x00000020 + -0x78)) {
        if ((auVar13._8_8_ == 0) && (uVar8 != 0)) {
          auVar13._8_8_ = uVar8;
          auVar13._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x10);
        }
        else if (*(int *)((int)register0x00000020 + 0x48) == 0) {
          auVar13._8_8_ = 0;
          auVar13._0_8_ = (undefined1 *)((int)register0x00000020 + -0xb0);
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80f8e5;
          auVar13 = func_766620(*(undefined8 *)((int)register0x00000020 + 0x40));
        }
        *(int *)((int)register0x00000020 + -0x10) = auVar13._0_8_;
        *(int *)((int)register0x00000020 + -0x80) = auVar13._8_8_;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80f907;
        auVar13 = func_766620(*(undefined8 *)((int)register0x00000020 + 0x18),
                              *(undefined8 *)((int)register0x00000020 + 0x20));
        *(int *)((int)register0x00000020 + -0x20) = auVar13._0_8_;
        *(int *)((int)register0x00000020 + -0x98) = auVar13._8_8_;
        iVar7 = *(int *)((int)register0x00000020 + -0x80) + auVar13._8_8_ + 0x1b;
        *(int *)((int)register0x00000020 + -0x88) = iVar7;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80f937;
        puVar3 = (undefined1 *)func_0x0044af40(&UNK_00c42ea0,0,iVar7);
        sVar4 = *(sdword *)((int)register0x00000020 + 0xc);
        iVar7 = 9;
        if (sVar4 != 0) {
          iVar7 = 10;
        }
        if (*(sdword *)((int)register0x00000020 + 0x10) != 0) {
          iVar7 = iVar7 + 1;
        }
        sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
        if (sVar10 != 0) {
          iVar7 = iVar7 + 1;
        }
        uVar8 = *(uint *)((int)register0x00000020 + -0x88);
        if (uVar8 == 0) {
          *(int *)((int)register0x00000020 + -0x70) = iVar7;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80f9a5;
          func_0x0044b020(&UNK_00c42ea0,puVar3,0,0,1);
          iVar9 = extraout_RBX + 1;
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          sVar4 = *(sdword *)((int)register0x00000020 + 0xc);
          iVar7 = *(int *)((int)register0x00000020 + -0x70);
          puVar3 = extraout_RAX;
          uVar8 = extraout_RCX_00;
        }
        else {
          iVar9 = 1;
        }
        *puVar3 = (char)iVar7;
        uVar6 = iVar9 + 2;
        if (uVar8 < uVar6) {
          *(int *)((int)register0x00000020 + -0x90) = iVar9;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80f9f5;
          func_0x0044b020(&UNK_00c42ea0,puVar3,iVar9,uVar8,uVar6,sVar10);
          uVar6 = extraout_RBX_00 + 2;
          iVar9 = *(int *)((int)register0x00000020 + -0x90);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          sVar4 = *(sdword *)((int)register0x00000020 + 0xc);
          puVar3 = extraout_RAX_00;
          uVar8 = extraout_RCX_01;
        }
        puVar3[iVar9] = 1;
        puVar3[iVar9 + 1] = (char)*(undefined8 *)((int)register0x00000020 + 0x50);
        uVar5 = uVar6 + 1;
        if (uVar8 < uVar5) {
          *(uint *)((int)register0x00000020 + -0x90) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fa4e;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar6,uVar8,uVar5,sVar10);
          uVar5 = extraout_RBX_01 + 1;
          uVar6 = *(uint *)((int)register0x00000020 + -0x90);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          sVar4 = *(sdword *)((int)register0x00000020 + 0xc);
          puVar3 = extraout_RAX_01;
          uVar8 = extraout_RCX_02;
        }
        *(uint *)((int)register0x00000020 + -0x90) = uVar5;
        puVar3[uVar6] = 3;
        *(undefined4 *)((int)register0x00000020 + -0xa0) = 0;
        *(undefined4 *)((int)register0x00000020 + -0xa0) =
             *(undefined4 *)((int)register0x00000020 + 0x5c);
        uVar6 = uVar5 + 4;
        if (uVar8 < uVar6) {
          *(uint *)((int)register0x00000020 + -0x48) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80faba;
          puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,uVar5,uVar8,uVar6,sVar10);
          sVar1 = *(sdword *)((int)register0x00000020 + 0xc);
          uVar6 = *(uint *)((int)register0x00000020 + -0x48);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          uVar5 = *(uint *)((int)register0x00000020 + -0x90);
          sVar4 = *(sdword *)((int)register0x00000020 + 0xc);
          uVar8 = extraout_RCX_03;
        }
        else {
          sVar1 = sVar4;
        }
        *(undefined4 *)(puVar3 + uVar5) = *(undefined4 *)((int)register0x00000020 + -0xa0);
        if (sVar1 != 0) {
          uVar12 = uVar5 + 5;
          if (uVar8 < uVar12) {
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fb1d;
            func_0x0044b020(&UNK_00c42ea0,puVar3,uVar6,uVar8,uVar12,sVar10);
            uVar12 = extraout_RBX_02 + 1;
            sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
            uVar5 = *(uint *)((int)register0x00000020 + -0x90);
            sVar4 = *(sdword *)((int)register0x00000020 + 0xc);
            puVar3 = extraout_RAX_02;
            uVar8 = extraout_RCX_04;
          }
          puVar3[uVar5 + 4] = 4;
          *(undefined4 *)((int)register0x00000020 + -0xa4) = 0;
          *(sdword *)((int)register0x00000020 + -0xa4) = sVar4;
          uVar6 = uVar12 + 4;
          if (uVar8 < uVar6) {
            *(uint *)((int)register0x00000020 + -0x90) = uVar12;
            *(uint *)((int)register0x00000020 + -0x50) = uVar6;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fb85;
            puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,uVar12,uVar8,uVar6,sVar10);
            uVar6 = *(uint *)((int)register0x00000020 + -0x50);
            sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
            uVar12 = *(uint *)((int)register0x00000020 + -0x90);
            uVar8 = extraout_RCX_05;
          }
          *(undefined4 *)(puVar3 + uVar12) = *(undefined4 *)((int)register0x00000020 + -0xa4);
        }
        uVar5 = uVar6 + 1;
        if (uVar8 < uVar5) {
          *(uint *)((int)register0x00000020 + -0x90) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fbd3;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar6,uVar8,uVar5,sVar10);
          uVar5 = extraout_RBX_03 + 1;
          uVar6 = *(uint *)((int)register0x00000020 + -0x90);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          puVar3 = extraout_RAX_03;
          uVar8 = extraout_RCX_06;
        }
        puVar3[uVar6] = 0x13;
        uVar6 = uVar5 + 2;
        if (uVar8 < uVar6) {
          *(uint *)((int)register0x00000020 + -0x90) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fc18;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar5,uVar8,uVar6,sVar10);
          uVar6 = extraout_RBX_04 + 2;
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          uVar5 = *(uint *)((int)register0x00000020 + -0x90);
          puVar3 = extraout_RAX_04;
          uVar8 = extraout_RCX_07;
        }
        *(undefined2 *)(puVar3 + uVar5) = *(undefined2 *)((int)register0x00000020 + 0x28);
        uVar5 = uVar6 + 1;
        if (uVar8 < uVar5) {
          *(uint *)((int)register0x00000020 + -0x90) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fc67;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar6,uVar8,uVar5,sVar10);
          uVar5 = extraout_RBX_05 + 1;
          uVar6 = *(uint *)((int)register0x00000020 + -0x90);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          puVar3 = extraout_RAX_05;
          uVar8 = extraout_RCX_08;
        }
        puVar3[uVar6] = 0x14;
        uVar6 = uVar5 + 2;
        if (uVar8 < uVar6) {
          *(uint *)((int)register0x00000020 + -0x90) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fcac;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar5,uVar8,uVar6,sVar10);
          uVar6 = extraout_RBX_06 + 2;
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          uVar5 = *(uint *)((int)register0x00000020 + -0x90);
          puVar3 = extraout_RAX_06;
          uVar8 = extraout_RCX_09;
        }
        *(undefined2 *)(puVar3 + uVar5) = *(undefined2 *)((int)register0x00000020 + 0x2a);
        uVar5 = uVar6 + 2;
        if (uVar8 < uVar5) {
          *(uint *)((int)register0x00000020 + -0x90) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fcfb;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar6,uVar8,uVar5,sVar10);
          uVar5 = extraout_RBX_07 + 2;
          uVar6 = *(uint *)((int)register0x00000020 + -0x90);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          puVar3 = extraout_RAX_07;
          uVar8 = extraout_RCX_10;
        }
        puVar3[uVar6] = 0x15;
        puVar3[uVar6 + 1] = 1;
        uVar6 = uVar5 + 1;
        if (uVar8 < uVar6) {
          *(uint *)((int)register0x00000020 + -0x90) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fd45;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar5,uVar8,uVar6,sVar10);
          uVar6 = extraout_RBX_08 + 1;
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          uVar5 = *(uint *)((int)register0x00000020 + -0x90);
          puVar3 = extraout_RAX_08;
          uVar8 = extraout_RCX_11;
        }
        *(uint *)((int)register0x00000020 + -0x90) = uVar6;
        puVar3[uVar5] = 0x16;
        *(undefined4 *)((int)register0x00000020 + -0xa8) = 0;
        *(undefined4 *)((int)register0x00000020 + -0xa8) =
             *(undefined4 *)((int)register0x00000020 + 0x58);
        uVar5 = uVar6 + 4;
        if (uVar8 < uVar5) {
          *(uint *)((int)register0x00000020 + -0x48) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fda9;
          puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,uVar6,uVar8,uVar5,sVar10);
          uVar6 = *(uint *)((int)register0x00000020 + -0x90);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          uVar5 = *(uint *)((int)register0x00000020 + -0x48);
          uVar8 = extraout_RCX_12;
        }
        *(undefined4 *)(puVar3 + uVar6) = *(undefined4 *)((int)register0x00000020 + -0xa8);
        uVar12 = uVar6 + 5;
        if (uVar8 < uVar12) {
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fdef;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar5,uVar8,uVar12,sVar10);
          uVar12 = extraout_RBX_09 + 1;
          uVar6 = *(uint *)((int)register0x00000020 + -0x90);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          puVar3 = extraout_RAX_09;
          uVar8 = extraout_RCX_13;
        }
        *(uint *)((int)register0x00000020 + -0x90) = uVar12;
        puVar3[uVar6 + 4] = 0x17;
        *(undefined4 *)((int)register0x00000020 + -0xac) = 0;
        *(undefined4 *)((int)register0x00000020 + -0xac) =
             *(undefined4 *)((int)register0x00000020 + 8);
        uVar6 = uVar12 + 4;
        if (uVar8 < uVar6) {
          *(uint *)((int)register0x00000020 + -0x48) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fe51;
          puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,uVar12,uVar8,uVar6,sVar10);
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          uVar12 = *(uint *)((int)register0x00000020 + -0x90);
          uVar6 = *(uint *)((int)register0x00000020 + -0x48);
          uVar8 = extraout_RCX_14;
        }
        *(undefined4 *)(puVar3 + uVar12) = *(undefined4 *)((int)register0x00000020 + -0xac);
        uVar5 = uVar12 + 6;
        if (uVar8 < uVar5) {
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fe9a;
          func_0x0044b020(&UNK_00c42ea0,puVar3,uVar6,uVar8,uVar5,sVar10);
          uVar5 = extraout_RBX_10 + 2;
          sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
          uVar12 = *(uint *)((int)register0x00000020 + -0x90);
          puVar3 = extraout_RAX_10;
          uVar8 = extraout_RCX_15;
        }
        *(uint *)((int)register0x00000020 + -0x90) = uVar5;
        puVar3[uVar12 + 4] = 0x18;
        iVar7 = *(int *)((int)register0x00000020 + -0x80);
        puVar3[uVar12 + 5] = (char)iVar7;
        uVar6 = iVar7 + uVar5;
        *(uint *)((int)register0x00000020 + -0x48) = uVar6;
        if (uVar8 < uVar6) {
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80fef3;
          puVar3 = (undefined1 *)func_0x0044b020(&UNK_00c42ea0,puVar3,uVar5,uVar8,uVar6,sVar10);
          uVar5 = *(uint *)((int)register0x00000020 + -0x90);
          iVar7 = *(int *)((int)register0x00000020 + -0x80);
          uVar8 = extraout_RCX_16;
        }
        *(undefined1 **)((int)register0x00000020 + -0x18) = puVar3;
        *(uint *)((int)register0x00000020 + -0x88) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80ff25;
        func_0x00465cc0(puVar3 + uVar5,*(undefined8 *)((int)register0x00000020 + -0x10),iVar7);
        uVar8 = *(int *)((int)register0x00000020 + -0x80) +
                *(int *)((int)register0x00000020 + -0x90) + 2;
        uVar6 = *(uint *)((int)register0x00000020 + -0x88);
        if (uVar6 < uVar8) {
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80ff6e;
          func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x18),
                          *(undefined8 *)((int)register0x00000020 + -0x48));
          uVar8 = extraout_RBX_11 + 2;
          iVar7 = extraout_RAX_11;
          uVar6 = extraout_RCX_17;
        }
        else {
          iVar7 = *(int *)((int)register0x00000020 + -0x18);
        }
        *(uint *)((int)register0x00000020 + -0x90) = uVar8;
        iVar9 = *(int *)((int)register0x00000020 + -0x48);
        *(undefined1 *)(iVar7 + iVar9) = 0x19;
        iVar11 = *(int *)((int)register0x00000020 + -0x98);
        *(char *)(iVar7 + 1 + iVar9) = (char)iVar11;
        uVar5 = uVar8 + iVar11;
        *(uint *)((int)register0x00000020 + -0x48) = uVar5;
        if (uVar6 < uVar5) {
          *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80ffb6;
          iVar7 = func_0x0044b020(&UNK_00c42ea0,iVar7,uVar8,uVar6,uVar5);
          uVar8 = *(uint *)((int)register0x00000020 + -0x90);
          iVar11 = *(int *)((int)register0x00000020 + -0x98);
          uVar6 = extraout_RCX_18;
        }
        *(uint *)((int)register0x00000020 + -0x88) = uVar6;
        *(int *)((int)register0x00000020 + -0x18) = iVar7;
        *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x80ffe5;
        func_0x00465cc0(uVar8 + iVar7,*(undefined8 *)((int)register0x00000020 + -0x20),iVar11);
        sVar4 = *(sdword *)((int)register0x00000020 + 0x10);
        if (sVar4 == 0) {
          sVar4 = *(sdword *)((int)register0x00000020 + 0x14);
          uVar6 = *(uint *)((int)register0x00000020 + -0x88);
          uVar8 = *(uint *)((int)register0x00000020 + -0x48);
          iVar7 = *(int *)((int)register0x00000020 + -0x18);
          sVar10 = sVar4;
        }
        else {
          uVar5 = *(int *)((int)register0x00000020 + -0x98) +
                  *(int *)((int)register0x00000020 + -0x90) + 1;
          uVar6 = *(uint *)((int)register0x00000020 + -0x88);
          if (uVar6 < uVar5) {
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x810036;
            func_0x0044b020(&UNK_00c42ea0,*(undefined8 *)((int)register0x00000020 + -0x18),
                            *(undefined8 *)((int)register0x00000020 + -0x48));
            uVar5 = extraout_RBX_12 + 1;
            sVar4 = *(sdword *)((int)register0x00000020 + 0x10);
            iVar7 = extraout_RAX_12;
            uVar6 = extraout_RCX_19;
          }
          else {
            iVar7 = *(int *)((int)register0x00000020 + -0x18);
          }
          *(undefined1 *)(iVar7 + *(int *)((int)register0x00000020 + -0x48)) = 0x1d;
          *(undefined4 *)((int)register0x00000020 + -0xb0) = 0;
          *(sdword *)((int)register0x00000020 + -0xb0) = sVar4;
          uVar8 = uVar5 + 4;
          if (uVar6 < uVar8) {
            *(uint *)((int)register0x00000020 + -0x90) = uVar5;
            *(uint *)((int)register0x00000020 + -0x58) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x810096;
            iVar7 = func_0x0044b020(&UNK_00c42ea0,iVar7,uVar5,uVar6,uVar8);
            sVar4 = *(sdword *)((int)register0x00000020 + 0x14);
            uVar8 = *(uint *)((int)register0x00000020 + -0x58);
            uVar5 = *(uint *)((int)register0x00000020 + -0x90);
            sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
            uVar6 = extraout_RCX_20;
          }
          else {
            sVar4 = *(sdword *)((int)register0x00000020 + 0x14);
            sVar10 = sVar4;
          }
          *(undefined4 *)(iVar7 + uVar5) = *(undefined4 *)((int)register0x00000020 + -0xb0);
        }
        if (sVar4 != 0) {
          uVar5 = uVar8 + 1;
          if (uVar6 < uVar5) {
            *(uint *)((int)register0x00000020 + -0x60) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x81010b;
            func_0x0044b020(&UNK_00c42ea0,iVar7,uVar8);
            uVar5 = extraout_RBX_13 + 1;
            uVar8 = *(uint *)((int)register0x00000020 + -0x60);
            sVar10 = *(sdword *)((int)register0x00000020 + 0x14);
            iVar7 = extraout_RAX_13;
            uVar6 = extraout_RCX_21;
          }
          *(undefined1 *)(iVar7 + uVar8) = 0x1e;
          *(undefined4 *)((int)register0x00000020 + -0x9c) = 0;
          *(sdword *)((int)register0x00000020 + -0x9c) = sVar10;
          uVar8 = uVar5 + 4;
          if (uVar6 < uVar8) {
            *(uint *)((int)register0x00000020 + -0x90) = uVar5;
            *(uint *)((int)register0x00000020 + -0x68) = uVar8;
            *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x81015f;
            iVar7 = func_0x0044b020(&UNK_00c42ea0,iVar7,uVar5,uVar6,uVar8);
            uVar5 = *(uint *)((int)register0x00000020 + -0x90);
          }
          *(undefined4 *)(iVar7 + uVar5) = *(undefined4 *)((int)register0x00000020 + -0x9c);
        }
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0xf8) = 0x810196;
      param_1 = func_0x004653c0(uVar8,auVar13._8_8_,uVar8);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xf0);
      param_3 = extraout_RCX_22;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
      param_6 = extraout_R8;
      param_7 = extraout_R9;
      param_2 = extraout_BX;
      param_8 = extraout_R10D;
      param_9 = extraout_R11D;
    }
    *(undefined2 *)((int)register0x00000020 + 0x28) = param_1;
    *(undefined2 *)((int)register0x00000020 + 0x2a) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x30) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x38) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x40) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x48) = param_6;
    *(undefined8 *)((int)register0x00000020 + 0x50) = param_7;
    *(undefined4 *)((int)register0x00000020 + 0x58) = param_8;
    *(undefined4 *)((int)register0x00000020 + 0x5c) = param_9;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x8101c9;
    func_0x00462c60();
    param_1 = *(undefined2 *)((int)register0x00000020 + 0x28);
    param_2 = *(undefined2 *)((int)register0x00000020 + 0x2a);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x30);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x38);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x40);
    param_6 = *(undefined8 *)((int)register0x00000020 + 0x48);
    param_7 = *(undefined8 *)((int)register0x00000020 + 0x50);
    param_8 = *(undefined4 *)((int)register0x00000020 + 0x58);
    param_9 = *(undefined4 *)((int)register0x00000020 + 0x5c);
  } while( true );
}

