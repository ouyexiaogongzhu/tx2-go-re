
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9e2560(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  char cVar1;
  int iVar2;
  int extraout_RAX;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 extraout_RAX_00;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 extraout_RAX_01;
  int iVar7;
  uint uVar8;
  int extraout_RAX_02;
  int iVar9;
  undefined8 extraout_RAX_03;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  int extraout_RCX_04;
  undefined8 extraout_RCX_05;
  int iVar10;
  char extraout_BL;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  undefined8 extraout_RBX_05;
  int extraout_RBX_06;
  int extraout_RBX_07;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  undefined8 extraout_RSI_01;
  undefined8 extraout_RSI_02;
  undefined8 extraout_RSI_03;
  char extraout_DIL;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  uint extraout_RDI_01;
  undefined8 extraout_RDI_02;
  undefined8 extraout_R8;
  undefined8 extraout_R8_00;
  undefined8 extraout_R8_01;
  undefined8 extraout_R8_02;
  undefined8 uVar11;
  undefined8 extraout_R9;
  undefined8 extraout_R9_00;
  undefined8 extraout_R9_01;
  undefined8 uVar12;
  int extraout_R10;
  int extraout_R10_00;
  int extraout_R10_01;
  int extraout_R10_02;
  uint extraout_R10_03;
  uint uVar13;
  int extraout_R11;
  int iVar14;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar15 [16];
  
code_r0x009e2560:
  if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x228)) {
    *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
    unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    uVar3 = *(undefined8 *)(param_2 + 0xc0);
    uVar5 = *(undefined8 *)(param_2 + 200);
    *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e25ca;
    iVar2 = func_0x00af7480(param_1,uVar3,uVar5);
    if ((extraout_BL == '\0') || (iVar2 == 0)) {
      *(undefined8 *)((int)register0x00000020 + -0x1b0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x1a8) = in_XMM15_Qb;
      uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
      uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2908;
      uVar3 = func_0x0040ab80(uVar3,uVar5);
      *(undefined **)((int)register0x00000020 + -0x1b0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x1a8) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2945;
      auVar15 = func_0x004cc9c0(&UNK_00d17d58,0x3a,(undefined1 *)((int)register0x00000020 + -0x1b0),
                                1,1);
      uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2965;
      func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
      return;
    }
    *(int *)((int)register0x00000020 + -0x1e0) = iVar2;
    uVar3 = *(undefined8 *)(iVar2 + 0x2e0);
    uVar5 = *(undefined8 *)(iVar2 + 0x2e8);
    uVar4 = *(undefined8 *)(iVar2 + 0x2f0);
    uVar6 = *(undefined8 *)(iVar2 + 0x300);
    uVar11 = *(undefined8 *)(iVar2 + 0x308);
    uVar12 = *(undefined8 *)(iVar2 + 0x310);
    *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e262a;
    func_0x009e03a0(*(undefined8 *)((int)register0x00000020 + 0x18),
                    *(undefined8 *)((int)register0x00000020 + 0x20),
                    *(undefined8 *)((int)register0x00000020 + 0x28),uVar3,uVar5,uVar4,uVar6,uVar11,
                    uVar12);
    *(undefined8 *)((int)register0x00000020 + -0x1f8) = extraout_RSI;
    *(undefined8 *)((int)register0x00000020 + -0x250) = extraout_R8;
    if (extraout_DIL == '\0') {
      *(undefined8 *)((int)register0x00000020 + -0x1a0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x198) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -400) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x188) = in_XMM15_Qb;
      uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x50);
      uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2854;
      uVar3 = func_0x0040ab80(uVar3,uVar5);
      *(undefined **)((int)register0x00000020 + -0x1a0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x198) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e287d;
      uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                              *(undefined8 *)((int)register0x00000020 + -0x250));
      *(undefined **)((int)register0x00000020 + -400) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x188) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e28b5;
      auVar15 = func_0x004cc9c0(&UNK_00d16330,0x38,(undefined1 *)((int)register0x00000020 + -0x1a0),
                                2,2);
      uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e28d4;
      func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
      return;
    }
    *(int *)((int)register0x00000020 + -0x238) = extraout_RAX;
    *(int *)((int)register0x00000020 + -0x248) = extraout_RBX;
    *(undefined8 *)((int)register0x00000020 + -0x240) = extraout_RCX;
    iVar2 = *(int *)((int)register0x00000020 + -0x1e0);
    if ((*(int *)(iVar2 + 0x180) != 0) &&
       ((_DAT_0197f748 != 1 || (*_tx2_internal_config_SoulItemGateValue != '0')))) {
      if ((_DAT_0197f758 == 1) && (*_tx2_internal_config_SoulItemHintValue == '1')) {
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e26d9;
        func_0x00987160(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),iVar2,0,0,&UNK_00cd2f81,6,
                        &UNK_00cf48f0,0x1b);
        iVar2 = *(int *)((int)register0x00000020 + -0x1e0);
      }
      *(undefined1 **)((int)register0x00000020 + -0x2b8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e270f;
      func_0x00465630();
      uVar3 = *(undefined8 *)(iVar2 + 0x50);
      uVar5 = *(undefined8 *)(iVar2 + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2725;
      uVar3 = func_0x0040ab80(uVar3,uVar5);
      *(undefined **)((int)register0x00000020 + -0x110) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x108) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2746;
      uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x238));
      *(undefined **)((int)register0x00000020 + -0x100) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0xf8) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2767;
      uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x248));
      *(undefined **)((int)register0x00000020 + -0xf0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0xe8) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2788;
      uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x240));
      *(undefined **)((int)register0x00000020 + -0xe0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e27b1;
      uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                              *(undefined8 *)((int)register0x00000020 + -0x250));
      *(undefined **)((int)register0x00000020 + -0xd0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -200) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e27e9;
      auVar15 = func_0x004cc9c0(&UNK_00d426b8,0x70,(undefined1 *)((int)register0x00000020 + -0x110),
                                5,5);
      uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2808;
      func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
      return;
    }
    iVar7 = *(int *)(iVar2 + 0x2e0);
    uVar13 = *(uint *)(iVar2 + 0x2e8);
    for (uVar8 = 0; (int)uVar8 < (int)uVar13; uVar8 = uVar8 + 1) {
      if ((*(int *)(uVar8 * 0x58 + iVar7) == extraout_RAX) &&
         (*(int *)(iVar7 + 8 + uVar8 * 0x58) == extraout_RBX)) goto LAB_009e29a0;
    }
    uVar8 = 0xffffffffffffffff;
LAB_009e29a0:
    uVar3 = extraout_R8;
    if ((int)uVar8 < 0) goto LAB_009e2ff5;
    iVar2 = extraout_RBX;
    if (uVar8 < uVar13) {
      *(uint *)((int)register0x00000020 + -600) = uVar8;
      *(uint *)((int)register0x00000020 + -0x200) = uVar8 * 0x58;
      *(undefined8 *)((int)register0x00000020 + -0x220) =
           *(undefined8 *)(iVar7 + 0x10 + uVar8 * 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e29d5;
      cVar1 = func_0x009de200();
      if (cVar1 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2e85;
        auVar15 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x220));
        *(int *)((int)register0x00000020 + -0x1b8) = auVar15._0_8_;
        *(int *)((int)register0x00000020 + -0x200) = auVar15._8_8_;
        *(undefined1 **)((int)register0x00000020 + -0x2b8) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2eb0;
        func_0x0046562b();
        uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x50);
        uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2ecf;
        uVar3 = func_0x0040ab80(uVar3,uVar5);
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2ef0;
        uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x238));
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x50) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2f11;
        uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x248));
        *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x40) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2f35;
        uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x220));
        *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x30) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2f65;
        uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1b8),
                                *(undefined8 *)((int)register0x00000020 + -0x200));
        *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x20) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2f8e;
        uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x250));
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x10) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2fc6;
        auVar15 = func_0x004cc9c0(&UNK_00d27668,0x4d,(undefined1 *)((int)register0x00000020 + -0x68)
                                  ,6,6);
        uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2fe5;
        func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
        return;
      }
      iVar2 = *(int *)((int)register0x00000020 + -0x1e0);
      if (*(uint *)((int)register0x00000020 + -600) < *(uint *)(iVar2 + 0x2e8)) {
        *(undefined8 *)((int)register0x00000020 + -0xc0) =
             *(undefined8 *)(*(int *)((int)register0x00000020 + -0x200) + *(int *)(iVar2 + 0x2e0));
        *(undefined1 **)((int)register0x00000020 + -0x2b8) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2a4f;
        func_0x0046599a();
        uVar3 = *(undefined8 *)((int)register0x00000020 + -0x2b8);
        if (*(char *)((int)register0x00000020 + -0x70) != '\0') {
          if (tx2_internal_config_EquipBreakHint != '\0') {
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2c66;
            func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x220));
            *(undefined8 *)((int)register0x00000020 + -0x1b0) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x1a8) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2c74;
            uVar5 = func_0x0040ab80();
            *(undefined **)((int)register0x00000020 + -0x1b0) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x1a8) = uVar5;
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2cac;
            auVar15 = func_0x004cc9c0(&UNK_00cf7d8f,0x1e,
                                      (undefined1 *)((int)register0x00000020 + -0x1b0),1,1);
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2ce5;
            func_0x00987160(*(undefined8 *)((int)register0x00000020 + 8),
                            *(undefined8 *)((int)register0x00000020 + 0x10),
                            *(undefined8 *)((int)register0x00000020 + -0x1e0),0,0,&UNK_00cd2f81,6,
                            auVar15._0_8_,auVar15._8_8_);
          }
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2cf2;
          auVar15 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x220));
          *(int *)((int)register0x00000020 + -0x1b8) = auVar15._0_8_;
          *(int *)((int)register0x00000020 + -0x200) = auVar15._8_8_;
          *(undefined8 *)((int)register0x00000020 + -0x2b8) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2d2f;
          func_0x0046562b();
          uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x50);
          uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2d4e;
          uVar3 = func_0x0040ab80(uVar3,uVar5);
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2d6f;
          uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x238));
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2d90;
          uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x248));
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2db4;
          uVar3 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x220));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2de5;
          uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1b8),
                                  *(undefined8 *)((int)register0x00000020 + -0x200));
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2e0e;
          uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                  *(undefined8 *)((int)register0x00000020 + -0x250));
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2e46;
          auVar15 = func_0x004cc9c0(&UNK_00d43932,0x72,
                                    (undefined1 *)((int)register0x00000020 + -0x68),6,6);
          uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2e65;
          func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
          return;
        }
        if (tx2_internal_config_EquipGate != '\0') {
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2a7c;
          uVar4 = func_0x007e8160(*(undefined8 *)((int)register0x00000020 + -0x220));
          uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x2c8);
          uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x2d0);
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2a9a;
          func_0x009e2020(uVar4,uVar3,uVar5);
          if (extraout_RBX_00 != 0) {
            *(undefined8 *)((int)register0x00000020 + -0x1d8) = extraout_RSI_00;
            *(undefined8 *)((int)register0x00000020 + -0x218) = extraout_R8_00;
            *(undefined8 *)((int)register0x00000020 + -0x1e8) = extraout_RAX_00;
            *(int *)((int)register0x00000020 + -0x228) = extraout_RBX_00;
            if (tx2_internal_config_EquipGateHint != '\0') {
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2b26;
              func_0x00987160(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),
                              *(undefined8 *)((int)register0x00000020 + -0x1e0),0,0,&UNK_00cd2f81,6,
                              extraout_RCX_00,extraout_RDI);
            }
            *(undefined8 *)((int)register0x00000020 + -0x150) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x148) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x140) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x138) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x130) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x128) = in_XMM15_Qb;
            *(undefined8 *)((int)register0x00000020 + -0x120) = in_XMM15_Qa;
            *(undefined8 *)((int)register0x00000020 + -0x118) = in_XMM15_Qb;
            uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x50);
            uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x58);
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2b5f;
            uVar3 = func_0x0040ab80(uVar3,uVar5);
            *(undefined **)((int)register0x00000020 + -0x150) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x148) = uVar3;
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2b8b;
            uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1e8),
                                    *(undefined8 *)((int)register0x00000020 + -0x228));
            *(undefined **)((int)register0x00000020 + -0x140) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x138) = uVar3;
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2bb7;
            uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1d8),
                                    *(undefined8 *)((int)register0x00000020 + -0x218));
            *(undefined **)((int)register0x00000020 + -0x130) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x128) = uVar3;
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2be5;
            uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                    *(undefined8 *)((int)register0x00000020 + -0x250));
            *(undefined **)((int)register0x00000020 + -0x120) = &UNK_00c42c20;
            *(undefined8 *)((int)register0x00000020 + -0x118) = uVar3;
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2c1d;
            auVar15 = func_0x004cc9c0(&UNK_00d24355,0x4a,
                                      (undefined1 *)((int)register0x00000020 + -0x150),4,4);
            uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e2c3c;
            func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
            return;
          }
          iVar2 = *(int *)((int)register0x00000020 + -0x1e0);
        }
        uVar3 = *(undefined8 *)((int)register0x00000020 + -0x250);
LAB_009e2ff5:
        iVar7 = *(int *)(iVar2 + 0x308);
        *(int *)((int)register0x00000020 + -0x200) = iVar7;
        uVar5 = *(undefined8 *)(iVar2 + 0x300);
        if (iVar7 == 0) {
          uVar4 = 0;
          uVar3 = 0;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x1c0) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3033;
          uVar4 = func_0x0044b020(&UNK_00caf4a0,0,0,0,iVar7,uVar3);
          uVar5 = *(undefined8 *)((int)register0x00000020 + -0x1c0);
          uVar3 = *(undefined8 *)((int)register0x00000020 + -0x200);
        }
        *(undefined8 *)((int)register0x00000020 + -0x1c0) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3065;
        func_0x00413960(&UNK_00caf4a0,uVar4,uVar3,uVar5,uVar3);
        iVar2 = *(int *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x2e8);
        *(int *)((int)register0x00000020 + -0x210) = iVar2;
        uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x2e0);
        if (iVar2 == 0) {
          uVar6 = 0;
          uVar4 = 0;
          uVar5 = 0;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x1c8) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e30a9;
          uVar6 = func_0x0044b020(&UNK_00caf5e0,0,0,0);
          uVar5 = *(undefined8 *)((int)register0x00000020 + -0x210);
          uVar3 = *(undefined8 *)((int)register0x00000020 + -0x1c8);
          uVar4 = extraout_RCX_01;
        }
        *(undefined8 *)((int)register0x00000020 + -0x208) = uVar4;
        *(undefined8 *)((int)register0x00000020 + -0x1d0) = uVar6;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e30db;
        func_0x00413960(&UNK_00caf5e0,uVar6,uVar5,uVar3);
        iVar2 = *(int *)((int)register0x00000020 + -0x1e0);
        uVar3 = *(undefined8 *)(iVar2 + 0x2e0);
        uVar5 = *(undefined8 *)(iVar2 + 0x2e8);
        uVar4 = *(undefined8 *)(iVar2 + 0x2f0);
        uVar6 = *(undefined8 *)(iVar2 + 0x300);
        uVar11 = *(undefined8 *)(iVar2 + 0x308);
        uVar12 = *(undefined8 *)(iVar2 + 0x310);
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3125;
        func_0x009deda0(uVar3,uVar5,uVar4,uVar6,uVar11,uVar12,
                        *(undefined8 *)((int)register0x00000020 + -0x238),
                        *(undefined8 *)((int)register0x00000020 + -0x248),
                        *(undefined8 *)((int)register0x00000020 + -0x240));
        iVar2 = *(int *)((int)register0x00000020 + -0x1e0);
        *(undefined8 *)(iVar2 + 0x2e8) = extraout_RBX_01;
        *(undefined8 *)(iVar2 + 0x2f0) = extraout_RCX_02;
        if (_runtime_writeBarrier == 0) {
          *(undefined8 *)(iVar2 + 0x2e0) = extraout_RAX_01;
          uVar3 = extraout_RCX_02;
          uVar5 = extraout_RBX_01;
          uVar4 = extraout_RSI_01;
          uVar6 = extraout_RDI_00;
          uVar11 = extraout_R8_01;
          uVar12 = extraout_R9;
          iVar7 = extraout_R10;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e315f;
          func_0x00464ea0(extraout_RAX_01,extraout_RBX_01,extraout_RDI_00,iVar2 + 0x2e0);
          uVar3 = extraout_RCX_03;
          uVar5 = extraout_RBX_02;
          uVar4 = extraout_RSI_02;
          uVar6 = extraout_RCX_03;
          uVar11 = extraout_R8_02;
          uVar12 = extraout_R9_00;
          iVar7 = extraout_R10_00;
        }
        *(undefined8 *)(iVar2 + 0x308) = uVar4;
        *(undefined8 *)(iVar2 + 0x310) = uVar11;
        if (_runtime_writeBarrier == 0) {
          *(undefined8 *)(iVar2 + 0x300) = uVar6;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3194;
          func_0x00464ea0(uVar6,uVar5,uVar3,iVar2 + 0x300);
          uVar12 = extraout_R9_01;
          iVar7 = extraout_R10_01;
        }
        *(int *)((int)register0x00000020 + -0x230) = iVar7;
        *(undefined8 *)((int)register0x00000020 + -0x1f0) = uVar12;
        if (iVar7 < 0xc) {
          cVar1 = '\0';
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e31bf;
          cVar1 = func_0x004029c0(uVar12,&UNK_00cd9373,0xc);
          iVar2 = *(int *)((int)register0x00000020 + -0x1e0);
        }
        if (cVar1 != '\0') {
          *(undefined8 *)((int)register0x00000020 + -0x180) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x178) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x170) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x168) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x160) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qb;
          uVar3 = *(undefined8 *)(iVar2 + 0x50);
          uVar5 = *(undefined8 *)(iVar2 + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e334d;
          uVar3 = func_0x0040ab80(uVar3,uVar5);
          *(undefined **)((int)register0x00000020 + -0x180) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x178) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3376;
          uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f0),
                                  *(undefined8 *)((int)register0x00000020 + -0x230));
          *(undefined **)((int)register0x00000020 + -0x170) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x168) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e339f;
          uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                  *(undefined8 *)((int)register0x00000020 + -0x250));
          *(undefined **)((int)register0x00000020 + -0x160) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x158) = uVar3;
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e33d7;
          auVar15 = func_0x004cc9c0(&UNK_00d04a6f,0x27,
                                    (undefined1 *)((int)register0x00000020 + -0x180),3,3);
          uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e33f6;
          func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x180) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x178) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x170) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x168) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x160) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x158) = in_XMM15_Qb;
        uVar3 = *(undefined8 *)(iVar2 + 0x50);
        uVar5 = *(undefined8 *)(iVar2 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3205;
        uVar3 = func_0x0040ab80(uVar3,uVar5);
        *(undefined **)((int)register0x00000020 + -0x180) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x178) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e322e;
        uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f0),
                                *(undefined8 *)((int)register0x00000020 + -0x230));
        *(undefined **)((int)register0x00000020 + -0x170) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x168) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3257;
        uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x250));
        *(undefined **)((int)register0x00000020 + -0x160) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x158) = uVar3;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e328f;
        auVar15 = func_0x004cc9c0(&UNK_00cfa947,0x1f,
                                  (undefined1 *)((int)register0x00000020 + -0x180),3,3);
        uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e32ae;
        func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
        *(undefined **)((int)register0x00000020 + -0x2a8) = &UNK_00cdaf14;
        *(undefined8 *)((int)register0x00000020 + -0x2a0) = 0xe;
        *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3305;
        func_0x009e3760(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x1e0),
                        *(undefined8 *)((int)register0x00000020 + -0x1d0),
                        *(undefined8 *)((int)register0x00000020 + -0x210),
                        *(undefined8 *)((int)register0x00000020 + -0x208),
                        *(undefined8 *)((int)register0x00000020 + -0x238),
                        *(undefined8 *)((int)register0x00000020 + -0x248));
        iVar2 = *(int *)((int)register0x00000020 + -0x240);
        for (iVar7 = 0; iVar7 < *(int *)((int)register0x00000020 + -0x200); iVar7 = iVar7 + 1) {
          if (*(int *)(iVar7 * 0x58 + *(int *)((int)register0x00000020 + -0x1c0)) == iVar2)
          goto LAB_009e3424;
        }
        iVar7 = -1;
LAB_009e3424:
        uVar3 = extraout_RBX_03;
        if (iVar7 < 0) goto LAB_009e3446;
        iVar10 = *(int *)((int)register0x00000020 + -0x1e0);
        iVar7 = *(int *)(iVar10 + 0x300);
        iVar14 = *(int *)(iVar10 + 0x308);
        iVar9 = 0;
        do {
          if (iVar9 < iVar14) {
            if (*(int *)(iVar9 * 0x58 + iVar7) == iVar2) goto LAB_009e36c3;
          }
          else {
            iVar9 = -1;
LAB_009e36c3:
            if (iVar9 < 0) {
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e36f4;
              func_0x009e1da0(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),iVar10,iVar2,
                              &UNK_00cd71fd,0xb);
              iVar2 = *(int *)((int)register0x00000020 + -0x240);
              uVar3 = extraout_RBX_05;
            }
LAB_009e3446:
            iVar10 = *(int *)((int)register0x00000020 + -0x1e0);
            uVar13 = *(uint *)(iVar10 + 0x308);
            for (uVar8 = 0; (int)uVar8 < (int)uVar13; uVar8 = uVar8 + 1) {
              if (*(int *)(uVar8 * 0x58 + *(int *)(iVar10 + 0x300)) == iVar2) goto LAB_009e3480;
            }
            uVar8 = 0xffffffffffffffff;
LAB_009e3480:
            if ((int)uVar8 < 0) goto LAB_009e34f6;
            if (uVar8 < uVar13) {
              uVar3 = *(undefined8 *)(*(int *)(iVar10 + 0x300) + 8 + uVar8 * 0x58);
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e34bf;
              func_0x009e1840(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),iVar10,iVar2,uVar3,
                              &UNK_00cdaf22,0xe);
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e34ee;
              func_0x009d3880(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),
                              *(undefined8 *)((int)register0x00000020 + -0x1e0),
                              *(undefined8 *)((int)register0x00000020 + -0x240),&UNK_00ce7819,0x14);
              iVar10 = *(int *)((int)register0x00000020 + -0x1e0);
LAB_009e34f6:
              iVar2 = *(int *)(*(int *)((int)register0x00000020 + 0x10) + 0xd0);
              if (0 < iVar2) {
                uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + 8) + 8);
                uVar5 = *(undefined8 *)(iVar10 + 0x300);
                uVar4 = *(undefined8 *)(iVar10 + 0x308);
                uVar6 = *(undefined8 *)(iVar10 + 0x310);
                *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3530;
                auVar15 = func_0x007881c0(uVar3,iVar2,uVar5,uVar4,uVar6);
                if (auVar15._0_8_ != 0) {
                  uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
                  *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e355a;
                  func_0x00530f60(uVar3,&UNK_00cef60c,0x18,auVar15._0_8_,auVar15._8_8_);
                }
                iVar10 = *(int *)((int)register0x00000020 + -0x1e0);
              }
              uVar3 = *(undefined8 *)(iVar10 + 0x300);
              uVar5 = *(undefined8 *)(iVar10 + 0x308);
              uVar4 = *(undefined8 *)(iVar10 + 0x310);
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e357c;
              auVar15 = func_0x009e4040(uVar3,uVar5,uVar4);
              *(int *)((int)register0x00000020 + -0x1b8) = auVar15._0_8_;
              *(int *)((int)register0x00000020 + -0x200) = auVar15._8_8_;
              *(undefined8 *)((int)register0x00000020 + -0x1a0) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x198) = in_XMM15_Qb;
              *(undefined8 *)((int)register0x00000020 + -400) = in_XMM15_Qa;
              *(undefined8 *)((int)register0x00000020 + -0x188) = in_XMM15_Qb;
              uVar3 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x58);
              uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x1e0) + 0x50);
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e35b9;
              uVar3 = func_0x0040ab80(uVar5,uVar3);
              *(undefined **)((int)register0x00000020 + -0x1a0) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x198) = uVar3;
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e35e5;
              uVar3 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1b8),
                                      *(undefined8 *)((int)register0x00000020 + -0x200));
              *(undefined **)((int)register0x00000020 + -400) = &UNK_00c42c20;
              *(undefined8 *)((int)register0x00000020 + -0x188) = uVar3;
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e361d;
              auVar15 = func_0x004cc9c0(&UNK_00d00104,0x23,
                                        (undefined1 *)((int)register0x00000020 + -0x1a0),2,2);
              uVar3 = **(undefined8 **)((int)register0x00000020 + 8);
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3636;
              func_0x00530e00(uVar3,auVar15._0_8_,auVar15._8_8_);
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e365f;
              func_0x00947480(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),
                              *(undefined8 *)((int)register0x00000020 + -0x1e0),&UNK_00cd800a,0xb);
              *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e368b;
              func_0x009dcee0(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined8 *)((int)register0x00000020 + 0x10),
                              *(undefined8 *)((int)register0x00000020 + -0x1e0),&UNK_00ce7805,0x14,0
                             );
              return;
            }
            *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e36a5;
            func_0x00465340(uVar8,uVar3,uVar13);
            iVar9 = extraout_RAX_02;
            iVar2 = extraout_RCX_04;
            uVar3 = extraout_RBX_04;
            iVar7 = extraout_R10_02;
            iVar14 = extraout_R11;
          }
          iVar9 = iVar9 + 1;
        } while( true );
      }
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e370b;
      func_0x00465340();
      iVar2 = extraout_RBX_06;
      uVar8 = extraout_RDI_01;
      uVar13 = extraout_R10_03;
    }
    *(undefined8 *)((int)register0x00000020 + -0x2b0) = 0x9e3716;
    func_0x00465340(uVar8,iVar2,uVar13);
    register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x2a8);
    param_1 = extraout_RAX_03;
    param_3 = extraout_RCX_05;
    param_2 = extraout_RBX_07;
    param_5 = extraout_RSI_03;
    param_4 = extraout_RDI_02;
  }
  *(undefined8 *)((int)register0x00000020 + 8) = param_1;
  *(int *)((int)register0x00000020 + 0x10) = param_2;
  *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
  *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
  *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
  *(undefined8 *)((int)register0x00000020 + -8) = 0x9e3735;
  func_0x00462c60();
  param_1 = *(undefined8 *)((int)register0x00000020 + 8);
  param_2 = *(int *)((int)register0x00000020 + 0x10);
  param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
  param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
  param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
  goto code_r0x009e2560;
}

