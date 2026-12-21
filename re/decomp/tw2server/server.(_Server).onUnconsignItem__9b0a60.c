
void func_9b0a60(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  undefined8 uVar1;
  char *pcVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  undefined8 extraout_RAX;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RAX_01;
  undefined2 uVar8;
  undefined8 extraout_RCX;
  int extraout_RCX_00;
  int extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  uint uVar9;
  char extraout_BL;
  undefined8 extraout_RBX;
  int iVar11;
  uint uVar10;
  int extraout_RBX_00;
  int extraout_RBX_01;
  int extraout_RBX_02;
  int extraout_RBX_03;
  uint extraout_RBX_04;
  uint uVar12;
  int extraout_RBX_05;
  int extraout_RBX_06;
  uint extraout_RBX_07;
  int extraout_RBX_08;
  undefined1 *puVar13;
  undefined8 unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined1 extraout_R8B;
  int extraout_R8;
  int extraout_R8_00;
  undefined8 extraout_R9;
  undefined1 *extraout_R9_00;
  undefined1 *extraout_R9_01;
  uint extraout_R9_02;
  undefined8 extraout_R10;
  undefined1 *puVar14;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar15 [16];
  
  do {
    puVar14 = (undefined1 *)((int)register0x00000020 + -0x6f8);
    puVar13 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < puVar14) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      uVar7 = *(undefined8 *)(param_2 + 0xc0);
      uVar6 = *(undefined8 *)(param_2 + 200);
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0ad8;
      iVar5 = func_0x00af7480(param_1,uVar7,uVar6);
      if ((extraout_BL == '\0') || (iVar5 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x670) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x668) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1319;
        uVar7 = func_0x0040ab80(uVar7,uVar6);
        *(undefined **)((int)register0x00000020 + -0x670) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x668) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1351;
        auVar15 = func_0x004cc9c0(&UNK_00d17c36,0x3a,
                                  (undefined1 *)((int)register0x00000020 + -0x670),1,1);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1370;
        func_0x00530e00(uVar7,auVar15._0_8_,auVar15._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x680) = iVar5;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0b16;
      func_0x008093c0(*(undefined8 *)((int)register0x00000020 + 0x18),
                      *(undefined8 *)((int)register0x00000020 + 0x20),
                      *(undefined8 *)((int)register0x00000020 + 0x28));
      *(undefined8 *)((int)register0x00000020 + -0x5a8) = extraout_RAX;
      *(undefined8 *)((int)register0x00000020 + -0x5a0) = extraout_RBX;
      *(undefined8 *)((int)register0x00000020 + -0x598) = extraout_RCX;
      *(undefined8 *)((int)register0x00000020 + -0x590) = extraout_RDI;
      *(undefined8 *)((int)register0x00000020 + -0x588) = extraout_RSI;
      *(undefined1 *)((int)register0x00000020 + -0x580) = extraout_R8B;
      *(undefined8 *)((int)register0x00000020 + -0x578) = extraout_R9;
      *(undefined8 *)((int)register0x00000020 + -0x570) = extraout_R10;
      *(undefined8 *)((int)register0x00000020 + -0x628) =
           *(undefined8 *)((int)register0x00000020 + -0x5a8);
      *(undefined8 *)((int)register0x00000020 + -0x620) =
           *(undefined8 *)((int)register0x00000020 + -0x5a0);
      *(undefined8 *)((int)register0x00000020 + -0x618) =
           *(undefined8 *)((int)register0x00000020 + -0x598);
      *(undefined8 *)((int)register0x00000020 + -0x610) =
           *(undefined8 *)((int)register0x00000020 + -0x590);
      *(undefined8 *)((int)register0x00000020 + -0x608) =
           *(undefined8 *)((int)register0x00000020 + -0x588);
      *(undefined8 *)((int)register0x00000020 + -0x600) =
           *(undefined8 *)((int)register0x00000020 + -0x580);
      *(undefined4 *)((int)register0x00000020 + -0x5f8) =
           *(undefined4 *)((int)register0x00000020 + -0x578);
      *(undefined4 *)((int)register0x00000020 + -0x5f4) =
           *(undefined4 *)((int)register0x00000020 + -0x574);
      *(undefined4 *)((int)register0x00000020 + -0x5f0) =
           *(undefined4 *)((int)register0x00000020 + -0x570);
      *(undefined4 *)((int)register0x00000020 + -0x5ec) =
           *(undefined4 *)((int)register0x00000020 + -0x56c);
      *(undefined1 **)((int)register0x00000020 + -0x788) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0bb1;
      func_0x00465626();
      uVar7 = *(undefined8 *)((int)register0x00000020 + -0x788);
      uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x680) + 0x50);
      uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x680) + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0bca;
      uVar6 = func_0x0040ab80(uVar6,uVar1);
      *(undefined **)((int)register0x00000020 + -0x510) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x508) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0bf6;
      uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x5f8),
                              *(undefined8 *)((int)register0x00000020 + -0x5f0));
      *(undefined **)((int)register0x00000020 + -0x500) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x4f8) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0c25;
      uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x628),
                              *(undefined8 *)((int)register0x00000020 + -0x620));
      *(undefined **)((int)register0x00000020 + -0x4f0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x4e8) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0c49;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x618));
      *(undefined **)((int)register0x00000020 + -0x4e0) = &UNK_00c42e60;
      *(undefined8 *)((int)register0x00000020 + -0x4d8) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0c6d;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x610));
      *(undefined **)((int)register0x00000020 + -0x4d0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x4c8) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0c91;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x608));
      *(undefined **)((int)register0x00000020 + -0x4c0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x4b8) = uVar6;
      *(undefined **)((int)register0x00000020 + -0x4b0) = &UNK_00c40d60;
      *(undefined **)((int)register0x00000020 + -0x4a8) =
           &runtime_staticuint64s + (uint)*(byte *)((int)register0x00000020 + -0x600) * 8;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0cf3;
      auVar15 = func_0x004cc9c0(&UNK_00d3521c,0x5c,(undefined1 *)((int)register0x00000020 + -0x510),
                                7,7);
      uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0d0c;
      func_0x00530e00(uVar6,auVar15._0_8_,auVar15._8_8_);
      if (tx2_internal_config_ConsignEnabled == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x670) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x668) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x680) + 0x50);
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x680) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b128c;
        uVar7 = func_0x0040ab80(uVar7,uVar6);
        *(undefined **)((int)register0x00000020 + -0x670) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x668) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b12c5;
        auVar15 = func_0x004cc9c0(&UNK_00d1e053,0x42,
                                  (undefined1 *)((int)register0x00000020 + -0x670),1,1);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b12e5;
        func_0x00530e00(uVar7,auVar15._0_8_,auVar15._8_8_);
        return;
      }
      if (*(char *)((int)register0x00000020 + -0x600) == '\0') {
        iVar5 = *(int *)((int)register0x00000020 + 8);
LAB_009b123d:
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b125e;
        func_0x009adc80(iVar5,*(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x680),&UNK_00d11a2a,0x33);
        return;
      }
      iVar5 = *(int *)((int)register0x00000020 + 8);
      if (*(int *)(iVar5 + 8) == 0) goto LAB_009b123d;
      *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x788) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0d6f;
      uVar6 = func_0x00465614();
      uVar7 = *(undefined8 *)((int)register0x00000020 + -0x788);
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0d98;
      func_0x009ad860(uVar6,*(undefined8 *)((int)register0x00000020 + -0x680),
                      *(undefined8 *)((int)register0x00000020 + -0x628),
                      *(undefined8 *)((int)register0x00000020 + -0x620),
                      *(undefined8 *)((int)register0x00000020 + -0x618));
      *(undefined8 *)((int)register0x00000020 + -0xb0) =
           *(undefined8 *)((int)register0x00000020 + -0x778);
      *(undefined8 *)((int)register0x00000020 + -0x788) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0dcf;
      func_0x00465954();
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0xb0);
      *(undefined8 *)((int)register0x00000020 + -0x788) =
           *(undefined8 *)((int)register0x00000020 + -0x788);
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0e0f;
      cVar4 = func_0x00465954();
      if (cVar4 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x670) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x668) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b11c5;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x628),
                                *(undefined8 *)((int)register0x00000020 + -0x620));
        *(undefined **)((int)register0x00000020 + -0x670) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x668) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b11fd;
        auVar15 = func_0x004cc9c0(&UNK_00cf196f,0x19,
                                  (undefined1 *)((int)register0x00000020 + -0x670),1,1);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1225;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x680),auVar15._0_8_,
                        auVar15._8_8_);
        return;
      }
      iVar5 = *(int *)((int)register0x00000020 + -0x680);
      *(undefined8 *)((int)register0x00000020 + -0x158) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x788) =
           *(undefined8 *)((int)register0x00000020 + -0x788);
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0e6f;
      func_0x00465954();
      uVar7 = *(undefined8 *)((int)register0x00000020 + -0x788);
      uVar6 = *(undefined8 *)(iVar5 + 0x50);
      if (*(int *)((int)register0x00000020 + -0x120) < 1) {
        if (*(int *)(iVar5 + 0x58) == 0) {
          cVar4 = '\0';
        }
        else if (*(int *)((int)register0x00000020 + -0x128) == *(int *)(iVar5 + 0x58)) {
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0ec5;
          cVar4 = func_0x004029c0(*(undefined8 *)((int)register0x00000020 + -0x130),uVar6);
          iVar5 = *(int *)((int)register0x00000020 + -0x680);
        }
        else {
          cVar4 = '\0';
        }
      }
      else if (extraout_R8 < 1) {
        cVar4 = '\0';
      }
      else {
        cVar4 = extraout_R8 == *(int *)((int)register0x00000020 + -0x120);
      }
      if (cVar4 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x5e8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x5e0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x5d8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x5d0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x5c8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x5c0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x5b8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x5b0) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(iVar5 + 0x50);
        uVar6 = *(undefined8 *)(iVar5 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1096;
        uVar7 = func_0x0040ab80(uVar7,uVar6);
        *(undefined **)((int)register0x00000020 + -0x5e8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x5e0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b10c5;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x628),
                                *(undefined8 *)((int)register0x00000020 + -0x620));
        *(undefined **)((int)register0x00000020 + -0x5d8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x5d0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b10f1;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1d8),
                                *(undefined8 *)((int)register0x00000020 + -0x1d0));
        *(undefined **)((int)register0x00000020 + -0x5c8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x5c0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1115;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x1c8));
        *(undefined **)((int)register0x00000020 + -0x5b8) = &UNK_00c42420;
        *(undefined8 *)((int)register0x00000020 + -0x5b0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b114d;
        auVar15 = func_0x004cc9c0(&UNK_00d2e234,0x54,
                                  (undefined1 *)((int)register0x00000020 + -0x5e8),4,4);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b116c;
        func_0x00530e00(uVar7,auVar15._0_8_,auVar15._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1195;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x680),&UNK_00cefcfc,0x18);
        return;
      }
      if ((*(int *)((int)register0x00000020 + -0x178) != 0) &&
         (*(int *)((int)register0x00000020 + -0x178) != 2)) {
        *(undefined8 *)((int)register0x00000020 + -0x648) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x640) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x638) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x630) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0f1f;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x628),
                                *(undefined8 *)((int)register0x00000020 + -0x620));
        *(undefined **)((int)register0x00000020 + -0x648) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x640) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0f45;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
        *(undefined **)((int)register0x00000020 + -0x638) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x630) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0f7d;
        auVar15 = func_0x004cc9c0(&UNK_00cfc0b5,0x20,
                                  (undefined1 *)((int)register0x00000020 + -0x648),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0fa5;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x680),auVar15._0_8_,
                        auVar15._8_8_);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x2a8) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x788) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b0fef;
      func_0x00465954();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x788);
      uVar10 = *(uint *)((int)register0x00000020 + -0x260);
      pcVar2 = *(char **)((int)register0x00000020 + -0x268);
      if (((int)uVar10 < 4) || (*pcVar2 == '\0')) {
        uVar8 = 0;
LAB_009b1042:
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b104a;
        func_0x007e8160(uVar8);
        iVar5 = *(int *)((int)register0x00000020 + -0x680);
        iVar3 = *(int *)(iVar5 + 0x2e8);
        uVar10 = 0;
        while ((int)uVar10 < iVar3) {
          uVar9 = *(uint *)(iVar5 + 0x2e8);
          if (uVar9 <= uVar10) goto LAB_009b1b75;
          *(undefined8 *)((int)register0x00000020 + -0x568) =
               *(undefined8 *)(*(int *)(iVar5 + 0x2e0) + uVar10 * 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x788) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b13ef;
          func_0x0046599a();
          unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x788);
          iVar5 = extraout_RCX_00;
          iVar11 = extraout_RBX_00;
          if ((*(int *)((int)register0x00000020 + -0x610) ==
               *(int *)((int)register0x00000020 + -0x568)) &&
             (*(int *)((int)register0x00000020 + -0x608) ==
              *(int *)((int)register0x00000020 + -0x560))) {
            *(undefined8 *)((int)register0x00000020 + -0x350) =
                 *(undefined8 *)((int)register0x00000020 + -0x200);
            *(undefined8 *)((int)register0x00000020 + -0x788) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1471;
            func_0x00465954();
            unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x788);
            puVar13 = *(undefined1 **)((int)register0x00000020 + -0x308);
            pcVar2 = *(char **)((int)register0x00000020 + -0x310);
            if (((int)puVar13 < 4) || (*pcVar2 == '\0')) {
              uVar10 = 0;
            }
            else {
              uVar10 = (uint)(byte)pcVar2[1];
              puVar14 = (undefined1 *)(uVar10 + 4);
              if ((int)puVar13 < (int)puVar14) {
                uVar10 = 0;
              }
              else {
                puVar14 = (undefined1 *)(uVar10 + 2);
                iVar5 = extraout_RBX_01;
                if (puVar13 <= puVar14) goto LAB_009b1b6a;
                puVar14 = (undefined1 *)(uVar10 + 3);
                if (puVar13 <= puVar14) goto LAB_009b1b5f;
                uVar10 = (uint)*(ushort *)(pcVar2 + uVar10 + 2);
              }
            }
            if (*(uint *)((int)register0x00000020 + -0x558) != uVar10) {
LAB_009b14ee:
              *(undefined8 *)((int)register0x00000020 + -0x648) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x640) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x638) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x630) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b150d;
              uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x610));
              *(undefined **)((int)register0x00000020 + -0x648) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x640) = uVar7;
              *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1531;
              uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x608));
              *(undefined **)((int)register0x00000020 + -0x638) = &UNK_00c42360;
              *(undefined8 *)((int)register0x00000020 + -0x630) = uVar7;
              *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1569;
              auVar15 = func_0x004cc9c0(&UNK_00d03f59,0x26,
                                        (undefined1 *)((int)register0x00000020 + -0x648),2,2);
              *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b158c;
              func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),
                              *(undefined8 *)((int)register0x00000020 + -0x680),auVar15._0_8_,
                              auVar15._8_8_);
              return;
            }
            iVar5 = extraout_RCX_01;
            iVar11 = extraout_RBX_01;
            if (extraout_R8_00 <= *(int *)((int)register0x00000020 + -0x550)) goto LAB_009b14ee;
          }
          uVar10 = iVar11 + 1;
        }
        uVar7 = *(undefined8 *)(*(int *)(*(int *)((int)register0x00000020 + 8) + 8) + 0x10);
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b15c5;
        auVar15 = func_0x0076ed00(uVar7,*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                  *(undefined8 *)((int)register0x00000020 + -0x1f0));
        if (auVar15._0_8_ != 0) {
          *(int *)((int)register0x00000020 + -0x6a8) = auVar15._0_8_;
          *(int *)((int)register0x00000020 + -0x688) = auVar15._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0x648) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x640) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x638) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x630) = in_XMM15_Qb;
          uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x680) + 0x50);
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x680) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1a78;
          uVar7 = func_0x0040ab80(uVar7,uVar6);
          *(undefined **)((int)register0x00000020 + -0x648) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x640) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1aa5;
          uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                  *(undefined8 *)((int)register0x00000020 + -0x1f0));
          *(undefined **)((int)register0x00000020 + -0x638) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x630) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1add;
          auVar15 = func_0x004cc9c0(&UNK_00d12884,0x34,
                                    (undefined1 *)((int)register0x00000020 + -0x648),2,2);
          uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b0c;
          func_0x00530f60(uVar7,auVar15._0_8_,auVar15._8_8_,
                          *(undefined8 *)((int)register0x00000020 + -0x6a8),
                          *(undefined8 *)((int)register0x00000020 + -0x688));
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b35;
          func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x680),&UNK_00d01a63,0x24);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x3f8) =
             *(undefined8 *)((int)register0x00000020 + -0x200);
        *(undefined8 *)((int)register0x00000020 + -0x788) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b160f;
        func_0x00465954();
        unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x788);
        uVar10 = *(uint *)((int)register0x00000020 + -0x3b0);
        pcVar2 = *(char **)((int)register0x00000020 + -0x3b8);
        if (((int)uVar10 < 4) || (*pcVar2 == '\0')) {
          uVar10 = 0;
LAB_009b1662:
          *(uint *)((int)register0x00000020 + -0x698) = uVar10;
          *(undefined8 *)((int)register0x00000020 + -0x778) =
               *(undefined8 *)((int)register0x00000020 + -0x200);
          *(undefined8 *)((int)register0x00000020 + -0x788) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1692;
          func_0x00465954();
          uVar7 = *(undefined8 *)((int)register0x00000020 + -0x788);
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b169b;
          uVar6 = func_0x009b46c0();
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b16d3;
          func_0x009b1be0(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x680),
                          *(undefined8 *)((int)register0x00000020 + -0x610),
                          *(undefined8 *)((int)register0x00000020 + -0x608),
                          *(undefined8 *)((int)register0x00000020 + -0x698),uVar6);
          *(undefined8 *)((int)register0x00000020 + -0x778) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x770) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x768) = 0;
          *(undefined **)((int)register0x00000020 + -0x760) = &UNK_00ce35c0;
          *(undefined8 *)((int)register0x00000020 + -0x758) = 0x12;
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b172c;
          func_0x009ace80(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x680),
                          *(undefined8 *)((int)register0x00000020 + -0x1f8),
                          *(undefined8 *)((int)register0x00000020 + -0x1f0),0,0,0);
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1749;
          func_0x009b0520(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x680));
          *(undefined8 *)((int)register0x00000020 + -0x4a0) =
               *(undefined8 *)((int)register0x00000020 + -0x200);
          *(undefined8 *)((int)register0x00000020 + -0x788) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1778;
          func_0x00465954();
          unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x788);
          uVar10 = *(uint *)((int)register0x00000020 + -0x458);
          pcVar2 = *(char **)((int)register0x00000020 + -0x460);
          if (((int)uVar10 < 4) || (*pcVar2 == '\0')) {
            uVar10 = 0;
LAB_009b17ce:
            *(uint *)((int)register0x00000020 + -0x6a0) = uVar10;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b17db;
            func_0x004b31a0();
            *(undefined8 *)((int)register0x00000020 + -0x660) = extraout_RAX_00;
            *(int *)((int)register0x00000020 + -0x658) = extraout_RBX_02;
            *(undefined8 *)((int)register0x00000020 + -0x650) = extraout_RCX_02;
            uVar10 = *(uint *)((int)register0x00000020 + -0x660);
            iVar5 = extraout_RBX_02;
            if ((int)uVar10 < 0) {
              uVar10 = (uVar10 & 0x7fffffffffffffff) >> 0x1e;
              iVar5 = uVar10 + 0xdd7b17f80;
            }
            *(undefined8 *)((int)register0x00000020 + -0x778) =
                 *(undefined8 *)((int)register0x00000020 + -0x200);
            *(undefined8 *)((int)register0x00000020 + -0x788) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b184f;
            func_0x00465954(uVar10,iVar5,*(undefined8 *)((int)register0x00000020 + -0x200),
                            (undefined1 *)((int)register0x00000020 + -0x770),
                            (undefined1 *)((int)register0x00000020 + -0x1f8));
            uVar7 = *(undefined8 *)((int)register0x00000020 + -0x788);
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1866;
            auVar15 = func_0x009b1f00(extraout_RBX_03 + -0xe7791f700);
            *(int *)((int)register0x00000020 + -0x678) = auVar15._0_8_;
            *(int *)((int)register0x00000020 + -0x690) = auVar15._8_8_;
            *(undefined8 *)((int)register0x00000020 + -0x788) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1891;
            func_0x00465626();
            uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x680) + 0x50);
            uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x680) + 0x58);
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b18b0;
            uVar7 = func_0x0040ab80(uVar7,uVar6);
            *(undefined **)((int)register0x00000020 + -0x510) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x508) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b18dc;
            uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                    *(undefined8 *)((int)register0x00000020 + -0x1f0));
            *(undefined **)((int)register0x00000020 + -0x500) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x4f8) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1905;
            uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x6a0));
            *(undefined **)((int)register0x00000020 + -0x4f0) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x4e8) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1929;
            uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x610));
            *(undefined **)((int)register0x00000020 + -0x4e0) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x4d8) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b194d;
            uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x608));
            *(undefined **)((int)register0x00000020 + -0x4d0) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x4c8) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1971;
            uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
            *(undefined **)((int)register0x00000020 + -0x4c0) = &UNK_00c42360;
            *(undefined8 *)((int)register0x00000020 + -0x4b8) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b199d;
            uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x678),
                                    *(undefined8 *)((int)register0x00000020 + -0x690));
            *(undefined **)((int)register0x00000020 + -0x4b0) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x4a8) = uVar7;
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b19d5;
            auVar15 = func_0x004cc9c0(&UNK_00d38e4b,0x61,
                                      (undefined1 *)((int)register0x00000020 + -0x510),7,7);
            uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b19f4;
            func_0x00530e00(uVar7,auVar15._0_8_,auVar15._8_8_);
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1a30;
            func_0x00987160(*(undefined8 *)((int)register0x00000020 + 8),
                            *(undefined8 *)((int)register0x00000020 + 0x10),
                            *(undefined8 *)((int)register0x00000020 + -0x680),0,0,&UNK_00cd2f81,6,
                            &UNK_00cfd6b5,0x21);
            return;
          }
          uVar9 = (uint)(byte)pcVar2[1];
          if ((int)uVar10 < (int)(uVar9 + 4)) {
            uVar10 = 0;
            goto LAB_009b17ce;
          }
          uVar12 = uVar9 + 2;
          if (uVar12 < uVar10) {
            if (uVar9 + 3 < uVar10) {
              uVar10 = (uint)*(ushort *)(pcVar2 + uVar9 + 2);
              goto LAB_009b17ce;
            }
            *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b4d;
            func_0x00465340(uVar9 + 3);
            uVar12 = extraout_RBX_04;
          }
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b55;
          func_0x00465340(uVar12);
LAB_009b1b55:
          *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b5a;
          func_0x00465340();
        }
        else {
          uVar9 = (uint)(byte)pcVar2[1];
          if ((int)uVar10 < (int)(uVar9 + 4)) {
            uVar10 = 0;
            goto LAB_009b1662;
          }
          if (uVar9 + 2 < uVar10) {
            if (uVar9 + 3 < uVar10) {
              uVar10 = (uint)*(ushort *)(pcVar2 + uVar9 + 2);
              goto LAB_009b1662;
            }
            goto LAB_009b1b55;
          }
        }
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b5f;
        func_0x00465340();
        iVar5 = extraout_RBX_05;
        puVar13 = extraout_R9_00;
LAB_009b1b5f:
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b6a;
        func_0x00465340(puVar14,iVar5,puVar13);
        iVar5 = extraout_RBX_06;
        puVar13 = extraout_R9_01;
LAB_009b1b6a:
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b75;
        func_0x00465340(puVar14,iVar5,puVar13);
        uVar10 = extraout_RBX_07;
        uVar9 = extraout_R9_02;
LAB_009b1b75:
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b85;
        func_0x00465340(uVar10,uVar10,uVar9);
LAB_009b1b85:
        *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b8a;
        func_0x00465340();
      }
      else {
        uVar9 = (uint)(byte)pcVar2[1];
        if ((int)uVar10 < (int)(uVar9 + 4)) {
          uVar8 = 0;
          goto LAB_009b1042;
        }
        if (uVar9 + 2 < uVar10) {
          if (uVar9 + 3 < uVar10) {
            uVar8 = *(undefined2 *)(pcVar2 + uVar9 + 2);
            goto LAB_009b1042;
          }
          goto LAB_009b1b85;
        }
      }
      puVar13 = (undefined1 *)((int)register0x00000020 + -0x778);
      *(undefined8 *)((int)register0x00000020 + -0x780) = 0x9b1b8f;
      func_0x00465340();
      param_1 = extraout_RAX_01;
      param_3 = extraout_RCX_03;
      param_2 = extraout_RBX_08;
      param_5 = extraout_RSI_00;
      param_4 = extraout_RDI_00;
    }
    *(undefined8 *)(puVar13 + 8) = param_1;
    *(int *)(puVar13 + 0x10) = param_2;
    *(undefined8 *)(puVar13 + 0x18) = param_3;
    *(undefined8 *)(puVar13 + 0x20) = param_4;
    *(undefined8 *)(puVar13 + 0x28) = param_5;
    *(undefined8 *)(puVar13 + -8) = 0x9b1bae;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar13 + 8);
    param_2 = *(int *)(puVar13 + 0x10);
    param_3 = *(undefined8 *)(puVar13 + 0x18);
    param_4 = *(undefined8 *)(puVar13 + 0x20);
    param_5 = *(undefined8 *)(puVar13 + 0x28);
    register0x00000020 = (BADSPACEBASE *)puVar13;
  } while( true );
}

