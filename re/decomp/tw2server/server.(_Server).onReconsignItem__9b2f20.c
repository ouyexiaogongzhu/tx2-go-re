
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9b2f20(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  char *pcVar4;
  char cVar5;
  int iVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 extraout_RAX;
  int extraout_RAX_00;
  undefined8 extraout_RAX_01;
  int extraout_RAX_02;
  undefined8 extraout_RAX_03;
  undefined8 extraout_RAX_04;
  undefined2 uVar9;
  int extraout_RCX;
  int iVar10;
  undefined8 extraout_RCX_00;
  undefined8 extraout_RCX_01;
  uint uVar11;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  undefined8 extraout_RCX_05;
  int iVar12;
  char extraout_BL;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  uint uVar13;
  int extraout_RBX_05;
  undefined1 *puVar14;
  undefined8 unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined *puVar15;
  int unaff_R14;
  double dVar16;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar17 [16];
  
  do {
    puVar14 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x5f0)) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      uVar8 = *(undefined8 *)(param_2 + 0xc0);
      uVar7 = *(undefined8 *)(param_2 + 200);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b2f98;
      iVar6 = func_0x00af7480(param_1,uVar8,uVar7);
      if ((extraout_BL == '\0') || (iVar6 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x518) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x510) = in_XMM15_Qb;
        uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4479;
        uVar8 = func_0x0040ab80(uVar8,uVar7);
        *(undefined **)((int)register0x00000020 + -0x518) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x510) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b44b1;
        auVar17 = func_0x004cc9c0(&UNK_00d17c70,0x3a,
                                  (undefined1 *)((int)register0x00000020 + -0x518),1,1);
        uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b44d0;
        func_0x00530e00(uVar8,auVar17._0_8_,auVar17._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x528) = iVar6;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b2fd6;
      func_0x00809ee0(*(undefined8 *)((int)register0x00000020 + 0x18),
                      *(undefined8 *)((int)register0x00000020 + 0x20),
                      *(undefined8 *)((int)register0x00000020 + 0x28));
      *(undefined8 *)((int)register0x00000020 + -0x410) =
           *(undefined8 *)((int)register0x00000020 + -0x670);
      *(undefined1 **)((int)register0x00000020 + -0x680) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b300f;
      func_0x0046599a();
      *(undefined8 *)((int)register0x00000020 + -0x680) =
           *(undefined8 *)((int)register0x00000020 + -0x680);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b302f;
      func_0x00465619();
      uVar8 = *(undefined8 *)((int)register0x00000020 + -0x680);
      uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x50);
      uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3048;
      uVar7 = func_0x0040ab80(uVar7,uVar1);
      *(undefined **)((int)register0x00000020 + -0x338) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x330) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3074;
      uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x3d0),
                              *(undefined8 *)((int)register0x00000020 + -0x3c8));
      *(undefined **)((int)register0x00000020 + -0x328) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -800) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b30a5;
      uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x410),
                              *(undefined8 *)((int)register0x00000020 + -0x408));
      *(undefined **)((int)register0x00000020 + -0x318) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x310) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b30c9;
      uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x400));
      *(undefined **)((int)register0x00000020 + -0x308) = &UNK_00c42e60;
      *(undefined8 *)((int)register0x00000020 + -0x300) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b30ed;
      uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3f8));
      *(undefined **)((int)register0x00000020 + -0x2f8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3119;
      uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x3f0),
                              *(undefined8 *)((int)register0x00000020 + -1000));
      *(undefined **)((int)register0x00000020 + -0x2e8) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x2e0) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b313d;
      uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3e0));
      *(undefined **)((int)register0x00000020 + -0x2d8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2d0) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3165;
      uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3c0));
      *(undefined **)((int)register0x00000020 + -0x2c8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = uVar7;
      *(undefined **)((int)register0x00000020 + -0x2b8) = &UNK_00c40d60;
      *(undefined **)((int)register0x00000020 + -0x2b0) =
           &runtime_staticuint64s + (uint)*(byte *)((int)register0x00000020 + -0x3d8) * 8;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b31c7;
      auVar17 = func_0x004cc9c0(&UNK_00d48965,0x7c,(undefined1 *)((int)register0x00000020 + -0x338),
                                9,9);
      uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b31e5;
      func_0x00530e00(uVar7,auVar17._0_8_,auVar17._8_8_);
      if (tx2_internal_config_ConsignEnabled == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x518) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x510) = in_XMM15_Qb;
        uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x50);
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b43ec;
        uVar8 = func_0x0040ab80(uVar8,uVar7);
        *(undefined **)((int)register0x00000020 + -0x518) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x510) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4425;
        auVar17 = func_0x004cc9c0(&UNK_00d1e053,0x42,
                                  (undefined1 *)((int)register0x00000020 + -0x518),1,1);
        uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4445;
        func_0x00530e00(uVar8,auVar17._0_8_,auVar17._8_8_);
        return;
      }
      if (*(char *)((int)register0x00000020 + -0x3d8) == '\0') {
        iVar6 = *(int *)((int)register0x00000020 + 8);
LAB_009b439d:
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b43be;
        func_0x009adc80(iVar6,*(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x528),&UNK_00d16f27,0x39);
        return;
      }
      iVar6 = *(int *)((int)register0x00000020 + 8);
      if (*(int *)(iVar6 + 8) == 0) goto LAB_009b439d;
      *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x680) = uVar8;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b324f;
      uVar7 = func_0x00465614();
      uVar8 = *(undefined8 *)((int)register0x00000020 + -0x680);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3278;
      func_0x009ad860(uVar7,*(undefined8 *)((int)register0x00000020 + -0x528),
                      *(undefined8 *)((int)register0x00000020 + -0x410),
                      *(undefined8 *)((int)register0x00000020 + -0x408),
                      *(undefined8 *)((int)register0x00000020 + -0x400));
      *(undefined8 *)((int)register0x00000020 + -0xb0) =
           *(undefined8 *)((int)register0x00000020 + -0x670);
      *(undefined8 *)((int)register0x00000020 + -0x680) = uVar8;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b32af;
      func_0x00465954();
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0xb0);
      *(undefined8 *)((int)register0x00000020 + -0x680) =
           *(undefined8 *)((int)register0x00000020 + -0x680);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b32ef;
      cVar5 = func_0x00465954();
      if (cVar5 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x518) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x510) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4325;
        uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x410),
                                *(undefined8 *)((int)register0x00000020 + -0x408));
        *(undefined **)((int)register0x00000020 + -0x518) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x510) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b435d;
        auVar17 = func_0x004cc9c0(&UNK_00cf196f,0x19,
                                  (undefined1 *)((int)register0x00000020 + -0x518),1,1);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4385;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x528),auVar17._0_8_,
                        auVar17._8_8_);
        return;
      }
      if (*(int *)(*(int *)((int)register0x00000020 + -0x528) + 0x10) == 0) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)(*(int *)(*(int *)((int)register0x00000020 + -0x528) + 0x10) + 0xd0);
      }
      *(undefined8 *)((int)register0x00000020 + -0x158) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x680) =
           *(undefined8 *)((int)register0x00000020 + -0x680);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b334f;
      func_0x00465954();
      uVar8 = *(undefined8 *)((int)register0x00000020 + -0x680);
      uVar7 = *(undefined8 *)(extraout_RCX + 0x50);
      iVar10 = extraout_RCX;
      if (*(int *)((int)register0x00000020 + -0x120) < 1) {
        if (*(int *)(extraout_RCX + 0x58) == 0) {
          cVar5 = '\0';
        }
        else if (*(int *)((int)register0x00000020 + -0x128) == *(int *)(extraout_RCX + 0x58)) {
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b339f;
          cVar5 = func_0x004029c0(*(undefined8 *)((int)register0x00000020 + -0x130),uVar7,
                                  *(int *)((int)register0x00000020 + -0x128));
          iVar10 = *(int *)((int)register0x00000020 + -0x528);
        }
        else {
          cVar5 = '\0';
        }
      }
      else if (iVar6 < 1) {
        cVar5 = '\0';
      }
      else {
        cVar5 = iVar6 == *(int *)((int)register0x00000020 + -0x120);
      }
      if (cVar5 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x4a0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x498) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x490) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x488) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
        uVar8 = *(undefined8 *)(iVar10 + 0x50);
        uVar7 = *(undefined8 *)(iVar10 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b41f7;
        uVar8 = func_0x0040ab80(uVar8,uVar7);
        *(undefined **)((int)register0x00000020 + -0x4a0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x498) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4225;
        uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x410),
                                *(undefined8 *)((int)register0x00000020 + -0x408));
        *(undefined **)((int)register0x00000020 + -0x490) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x488) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4251;
        uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1d8),
                                *(undefined8 *)((int)register0x00000020 + -0x1d0));
        *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x478) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4275;
        uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x1c8));
        *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42420;
        *(undefined8 *)((int)register0x00000020 + -0x468) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b42ad;
        auVar17 = func_0x004cc9c0(&UNK_00d33884,0x5a,
                                  (undefined1 *)((int)register0x00000020 + -0x4a0),4,4);
        uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b42cc;
        func_0x00530e00(uVar8,auVar17._0_8_,auVar17._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b42f5;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x528),&UNK_00cefcfc,0x18);
        return;
      }
      if ((*(int *)((int)register0x00000020 + -0x178) != 0) &&
         (*(int *)((int)register0x00000020 + -0x178) != 2)) {
        *(undefined8 *)((int)register0x00000020 + -0x4f0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4e0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b33fa;
        uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x1f0));
        *(undefined **)((int)register0x00000020 + -0x4f0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b341e;
        uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
        *(undefined **)((int)register0x00000020 + -0x4e0) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3456;
        auVar17 = func_0x004cc9c0(&UNK_00d03e29,0x26,
                                  (undefined1 *)((int)register0x00000020 + -0x4f0),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3479;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x528),auVar17._0_8_,
                        auVar17._8_8_);
        return;
      }
      if (*(int *)((int)register0x00000020 + -0x3f8) < 1) {
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b41b6;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),iVar10,&UNK_00ce7981,0x14);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b349d;
      func_0x004b31a0();
      *(undefined8 *)((int)register0x00000020 + -0x508) = extraout_RAX;
      *(int *)((int)register0x00000020 + -0x500) = extraout_RBX;
      *(undefined8 *)((int)register0x00000020 + -0x4f8) = extraout_RCX_00;
      iVar6 = extraout_RBX;
      if ((int)*(uint *)((int)register0x00000020 + -0x508) < 0) {
        iVar6 = ((*(uint *)((int)register0x00000020 + -0x508) & 0x7fffffffffffffff) >> 0x1e) +
                0xdd7b17f80;
      }
      iVar10 = *(int *)((int)register0x00000020 + -0x528);
      iVar12 = *(int *)(iVar10 + 0x2d0);
      if (iVar12 < 0x12) {
        iVar12 = 0;
      }
      else {
        iVar12 = (SUB168(SEXT816(-0x3333333333333333) * SEXT816(iVar12 + -0x12),8) + iVar12 + -0x12
                 >> 3) + 1;
      }
      *(int *)((int)register0x00000020 + -0x588) = iVar12;
      if (*(int *)(iVar10 + 0x10) == 0) {
        uVar7 = 0;
      }
      else {
        uVar7 = *(undefined8 *)(*(int *)(iVar10 + 0x10) + 0xd0);
      }
      *(int *)((int)register0x00000020 + -0x580) = iVar6;
      iVar12 = *(int *)(*(int *)((int)register0x00000020 + 8) + 8);
      uVar1 = *(undefined8 *)(iVar10 + 0x50);
      uVar2 = *(undefined8 *)(iVar10 + 0x58);
      *(int *)((int)register0x00000020 + -0x578) = iVar6 + -0xe7791f700;
      uVar3 = *(undefined8 *)(iVar12 + 0x10);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3577;
      func_0x0076fb00(uVar3,uVar7,uVar1,uVar2);
      iVar6 = extraout_RAX_00;
      if (extraout_RBX_00 != 0) {
        *(undefined8 *)((int)register0x00000020 + -0x520) = extraout_RCX_01;
        *(int *)((int)register0x00000020 + -0x550) = extraout_RBX_00;
        *(undefined8 *)((int)register0x00000020 + -0x518) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x510) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x50);
        uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b35b7;
        uVar7 = func_0x0040ab80(uVar7,uVar1);
        *(undefined **)((int)register0x00000020 + -0x518) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x510) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b35ef;
        auVar17 = func_0x004cc9c0(&UNK_00d010d3,0x24,
                                  (undefined1 *)((int)register0x00000020 + -0x518),1,1);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b361e;
        func_0x00530f60(uVar7,auVar17._0_8_,auVar17._8_8_,
                        *(undefined8 *)((int)register0x00000020 + -0x550),
                        *(undefined8 *)((int)register0x00000020 + -0x520));
        iVar6 = 0;
      }
      if (*(int *)((int)register0x00000020 + -0x588) < iVar6) {
        *(undefined8 *)((int)register0x00000020 + -0x4f0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4e0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b40fc;
        uVar8 = func_0x0040ab00();
        *(undefined **)((int)register0x00000020 + -0x4f0) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4125;
        uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x588));
        *(undefined **)((int)register0x00000020 + -0x4e0) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b415d;
        auVar17 = func_0x004cc9c0(&UNK_00cf7ab6,0x1d,
                                  (undefined1 *)((int)register0x00000020 + -0x4f0),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4185;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x528),auVar17._0_8_,
                        auVar17._8_8_);
        return;
      }
      uVar11 = iVar6 + 1;
      if ((int)uVar11 < 1) {
        uVar11 = 1;
      }
      if (0x1e < (int)uVar11) {
        uVar11 = 0x1e;
      }
      iVar10 = *(int *)((int)register0x00000020 + -0x3e0);
      if (iVar10 == 0x15180) {
        iVar12 = 0;
      }
      else if (iVar10 == 0x2a300) {
        iVar12 = 1;
      }
      else if (iVar10 == 0x3f480) {
        iVar12 = 2;
      }
      else {
        iVar12 = -1;
      }
      if (iVar12 == 1) {
        dVar16 = _tx2_internal_config_ConsignTaxMedium;
      }
      else if (iVar12 == 2) {
        dVar16 = _tx2_internal_config_ConsignTaxLong;
      }
      else {
        dVar16 = _tx2_internal_config_ConsignTaxShort;
      }
      iVar12 = (int)(dVar16 * (double)(1 << ((byte)uVar11 & 0x3f) & -(uint)(uVar11 < 0x40)) * 10.0);
      if (*(int *)(*(int *)((int)register0x00000020 + -0x528) + 0x148) < iVar12) {
        *(undefined8 *)((int)register0x00000020 + -0x4f0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4e0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b404f;
        uVar8 = func_0x0040ab00(iVar12);
        *(undefined **)((int)register0x00000020 + -0x4f0) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = uVar8;
        uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x148);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b407a;
        uVar8 = func_0x0040ab00(uVar8);
        *(undefined **)((int)register0x00000020 + -0x4e0) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b40b2;
        auVar17 = func_0x004cc9c0(&UNK_00d03cd3,0x26,
                                  (undefined1 *)((int)register0x00000020 + -0x4f0),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b40d5;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x528),auVar17._0_8_,
                        auVar17._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x570) = iVar6;
      *(int *)((int)register0x00000020 + -0x590) = iVar12;
      uVar7 = *(undefined8 *)(*(int *)(*(int *)((int)register0x00000020 + 8) + 8) + 0x10);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b37a5;
      auVar17 = func_0x0076eae0(uVar7,*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x1f0),
                                *(undefined8 *)((int)register0x00000020 + -0x3f8),
                                *(undefined8 *)((int)register0x00000020 + -0x3f0),
                                *(undefined8 *)((int)register0x00000020 + -1000),iVar10,
                                *(undefined8 *)((int)register0x00000020 + -0x578),
                                iVar10 + *(int *)((int)register0x00000020 + -0x580) + -0xe7791f700);
      if (auVar17._0_8_ != 0) {
        *(int *)((int)register0x00000020 + -0x540) = auVar17._8_8_;
        *(int *)((int)register0x00000020 + -0x598) = auVar17._0_8_;
        *(undefined8 *)((int)register0x00000020 + -0x4f0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4e0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = in_XMM15_Qb;
        uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x50);
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3f65;
        uVar8 = func_0x0040ab80(uVar8,uVar7);
        *(undefined **)((int)register0x00000020 + -0x4f0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3f91;
        uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x1f0));
        *(undefined **)((int)register0x00000020 + -0x4e0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3fc9;
        auVar17 = func_0x004cc9c0(&UNK_00d17bc2,0x3a,
                                  (undefined1 *)((int)register0x00000020 + -0x4f0),2,2);
        uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3ff8;
        func_0x00530f60(uVar8,auVar17._0_8_,auVar17._8_8_,
                        *(undefined8 *)((int)register0x00000020 + -0x598),
                        *(undefined8 *)((int)register0x00000020 + -0x540));
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4025;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x528),&UNK_00d0880c,0x2a);
        return;
      }
      iVar6 = *(int *)((int)register0x00000020 + -0x528);
      iVar10 = *(int *)(iVar6 + 0x148);
      iVar12 = *(int *)((int)register0x00000020 + -0x590);
      *(int *)(iVar6 + 0x148) = iVar10 - iVar12;
      uVar7 = *(undefined8 *)(iVar6 + 0x18);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b37dd;
      func_0x00811320(uVar7,iVar10 - iVar12,0,0);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b37fb;
      func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX_01,extraout_RBX_01,
                      extraout_RCX_02,*(undefined8 *)((int)register0x00000020 + 0x10));
      if (extraout_RAX_02 != 0) {
        *(undefined8 *)((int)register0x00000020 + -0x568) = extraout_RBX_02;
        *(undefined8 *)((int)register0x00000020 + -0x560) = extraout_RCX_03;
        *(int *)((int)register0x00000020 + -0x538) = extraout_RAX_02;
        *(undefined8 *)((int)register0x00000020 + -0x4a0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x498) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x490) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x488) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x480) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x478) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x470) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x468) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x50);
        uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b385a;
        uVar7 = func_0x0040ab80(uVar7,uVar1);
        *(undefined **)((int)register0x00000020 + -0x4a0) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x498) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b387e;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x590));
        *(undefined **)((int)register0x00000020 + -0x490) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x488) = uVar7;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x148);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b38a9;
        uVar7 = func_0x0040ab00(uVar7);
        *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x478) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b38cd;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x570));
        *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x468) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3905;
        auVar17 = func_0x004cc9c0(&UNK_00d29678,0x4f,
                                  (undefined1 *)((int)register0x00000020 + -0x4a0),4,4);
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x28);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b393f;
        func_0x0096a500(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + -0x538),
                        *(undefined8 *)((int)register0x00000020 + -0x568),
                        *(undefined8 *)((int)register0x00000020 + -0x560),uVar7,auVar17._0_8_,
                        auVar17._8_8_,0);
      }
      *(undefined8 *)((int)register0x00000020 + -0x1a8) =
           *(undefined8 *)((int)register0x00000020 + -0x3f8);
      *(undefined8 *)((int)register0x00000020 + -0x1a0) =
           *(undefined8 *)((int)register0x00000020 + -0x3f0);
      *(undefined8 *)((int)register0x00000020 + -0x198) =
           *(undefined8 *)((int)register0x00000020 + -1000);
      *(undefined8 *)((int)register0x00000020 + -400) =
           *(undefined8 *)((int)register0x00000020 + -0x3e0);
      *(undefined8 *)((int)register0x00000020 + -0x188) =
           *(undefined8 *)((int)register0x00000020 + -0x578);
      *(int *)((int)register0x00000020 + -0x180) =
           *(int *)((int)register0x00000020 + -0x3e0) + *(int *)((int)register0x00000020 + -0x580) +
           -0xe7791f700;
      *(undefined8 *)((int)register0x00000020 + -0x178) = 0;
      *(undefined8 *)((int)register0x00000020 + -0x670) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x680) = uVar8;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b39ef;
      func_0x00465954();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x680);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b39f8;
      func_0x009ad7c0();
      *(undefined8 *)((int)register0x00000020 + -0x670) = extraout_RAX_03;
      *(undefined8 *)((int)register0x00000020 + -0x668) = extraout_RBX_03;
      *(undefined8 *)((int)register0x00000020 + -0x660) = extraout_RCX_04;
      *(undefined **)((int)register0x00000020 + -0x658) = &UNK_00cd9487;
      *(undefined8 *)((int)register0x00000020 + -0x650) = 0xc;
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3a65;
      func_0x009ace80(*(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10),
                      *(undefined8 *)((int)register0x00000020 + -0x528),
                      *(undefined8 *)((int)register0x00000020 + -0x1f8),
                      *(undefined8 *)((int)register0x00000020 + -0x1f0),
                      *(undefined8 *)((int)register0x00000020 + -0x1c0),
                      *(undefined8 *)((int)register0x00000020 + -0x1b8),
                      *(undefined8 *)((int)register0x00000020 + -0x1b0));
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3a85;
      func_0x009b0520(*(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10),
                      *(undefined8 *)((int)register0x00000020 + -0x528));
      iVar6 = *(int *)((int)register0x00000020 + -0x3e0);
      if (iVar6 == 0x15180) {
        uVar11 = 0;
      }
      else if (iVar6 == 0x2a300) {
        uVar11 = 1;
      }
      else if (iVar6 == 0x3f480) {
        uVar11 = 2;
      }
      else {
        uVar11 = 0xffffffffffffffff;
      }
      auVar17._8_8_ = extraout_RBX_04;
      auVar17._0_8_ = uVar11;
      *(undefined8 *)((int)register0x00000020 + -0x4d0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x4c8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x4c0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x4b8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x4b0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x4a8) = in_XMM15_Qb;
      *(undefined **)((int)register0x00000020 + -0x4d0) = &UNK_00cd33a1;
      *(undefined8 *)((int)register0x00000020 + -0x4c8) = 6;
      *(undefined **)((int)register0x00000020 + -0x4c0) = &UNK_00cd2def;
      *(undefined8 *)((int)register0x00000020 + -0x4b8) = 6;
      *(undefined **)((int)register0x00000020 + -0x4b0) = &UNK_00cd3593;
      *(undefined8 *)((int)register0x00000020 + -0x4a8) = 6;
      if (uVar11 < 3) {
        *(undefined8 *)((int)register0x00000020 + -0x530) =
             *(undefined8 *)((int)register0x00000020 + uVar11 * 0x10 + -0x4d0);
        *(undefined8 *)((int)register0x00000020 + -0x558) =
             *(undefined8 *)((int)register0x00000020 + uVar11 * 0x10 + -0x4c8);
        iVar6 = *(int *)((int)register0x00000020 + -1000);
        puVar15 = *(undefined **)((int)register0x00000020 + -0x3f0);
        if (iVar6 == 0) {
          iVar6 = 3;
          puVar15 = &UNK_00cd0e0b;
        }
        *(undefined **)((int)register0x00000020 + -0x548) = puVar15;
        *(int *)((int)register0x00000020 + -0x5a0) = iVar6;
        *(undefined8 *)((int)register0x00000020 + -0x680) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3baf;
        func_0x00465622();
        uVar8 = *(undefined8 *)((int)register0x00000020 + -0x680);
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x50);
        uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x528) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3bc8;
        uVar7 = func_0x0040ab80(uVar7,uVar1);
        *(undefined **)((int)register0x00000020 + -0x3b8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3b0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3bf4;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x1f0));
        *(undefined **)((int)register0x00000020 + -0x3a8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3a0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3c18;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3f8));
        *(undefined **)((int)register0x00000020 + -0x398) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x390) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3c3c;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3e0));
        *(undefined **)((int)register0x00000020 + -0x388) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x380) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3c68;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x530),
                                *(undefined8 *)((int)register0x00000020 + -0x558));
        *(undefined **)((int)register0x00000020 + -0x378) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x370) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3c94;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x548),
                                *(undefined8 *)((int)register0x00000020 + -0x5a0));
        *(undefined **)((int)register0x00000020 + -0x368) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x360) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3cb8;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x180));
        *(undefined **)((int)register0x00000020 + -0x358) = &UNK_00c42420;
        *(undefined8 *)((int)register0x00000020 + -0x350) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3cdc;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x590));
        *(undefined **)((int)register0x00000020 + -0x348) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x340) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3d14;
        auVar17 = func_0x004cc9c0(&UNK_00d4b065,0x82,
                                  (undefined1 *)((int)register0x00000020 + -0x3b8),8,8);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3d33;
        func_0x00530e00(uVar7,auVar17._0_8_,auVar17._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x2a8) =
             *(undefined8 *)((int)register0x00000020 + -0x200);
        *(undefined8 *)((int)register0x00000020 + -0x680) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3d6f;
        func_0x00465954();
        unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x680);
        uVar11 = *(uint *)((int)register0x00000020 + -0x260);
        pcVar4 = *(char **)((int)register0x00000020 + -0x268);
        if (((int)uVar11 < 4) || (*pcVar4 == '\0')) {
          uVar9 = 0;
          goto LAB_009b3dc2;
        }
        uVar13 = (uint)(byte)pcVar4[1];
        if ((int)uVar11 < (int)(uVar13 + 4)) {
          uVar9 = 0;
LAB_009b3dc2:
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3dca;
          func_0x007e6680(uVar9);
          *(undefined8 *)((int)register0x00000020 + -0x680) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3def;
          func_0x00465630();
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3df8;
          uVar8 = func_0x0040ab80();
          *(undefined **)((int)register0x00000020 + -0x460) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x458) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3e1c;
          uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3f8));
          *(undefined **)((int)register0x00000020 + -0x450) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x448) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3e48;
          uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x530),
                                  *(undefined8 *)((int)register0x00000020 + -0x558));
          *(undefined **)((int)register0x00000020 + -0x440) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x438) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3e87;
          uVar8 = func_0x0040ab00(*(int *)((int)register0x00000020 + -0x3e0) / 0xe10);
          *(undefined **)((int)register0x00000020 + -0x430) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x428) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3eab;
          uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x590));
          *(undefined **)((int)register0x00000020 + -0x420) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x418) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3ee5;
          auVar17 = func_0x004cc9c0(&UNK_00d33c62,0x5a,
                                    (undefined1 *)((int)register0x00000020 + -0x460),5,5);
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b3f19;
          func_0x00987160(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x528),0,0,&UNK_00cd2f81,6,
                          auVar17._0_8_,auVar17._8_8_);
          return;
        }
        if (uVar13 + 2 < uVar11) {
          if (uVar13 + 3 < uVar11) {
            uVar9 = *(undefined2 *)(pcVar4 + uVar13 + 2);
            goto LAB_009b3dc2;
          }
          *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b44f6;
          func_0x00465340();
        }
        *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b44fb;
        auVar17 = func_0x00465340();
      }
      puVar14 = (undefined1 *)((int)register0x00000020 + -0x670);
      *(undefined8 *)((int)register0x00000020 + -0x678) = 0x9b4505;
      func_0x00465340(auVar17._0_8_,auVar17._8_8_,3);
      param_1 = extraout_RAX_04;
      param_3 = extraout_RCX_05;
      param_2 = extraout_RBX_05;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
    }
    *(undefined8 *)(puVar14 + 8) = param_1;
    *(int *)(puVar14 + 0x10) = param_2;
    *(undefined8 *)(puVar14 + 0x18) = param_3;
    *(undefined8 *)(puVar14 + 0x20) = param_4;
    *(undefined8 *)(puVar14 + 0x28) = param_5;
    *(undefined8 *)(puVar14 + -8) = 0x9b4525;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar14 + 8);
    param_2 = *(int *)(puVar14 + 0x10);
    param_3 = *(undefined8 *)(puVar14 + 0x18);
    param_4 = *(undefined8 *)(puVar14 + 0x20);
    param_5 = *(undefined8 *)(puVar14 + 0x28);
    register0x00000020 = (BADSPACEBASE *)puVar14;
  } while( true );
}

