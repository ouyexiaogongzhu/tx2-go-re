
void func_9b2000(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  undefined8 uVar1;
  uint uVar2;
  char *pcVar3;
  char cVar4;
  int iVar5;
  undefined8 uVar6;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 uVar7;
  undefined8 extraout_RAX_01;
  undefined2 uVar8;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  undefined *puVar9;
  undefined8 extraout_RCX_01;
  char extraout_BL;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  uint uVar10;
  int extraout_RBX_01;
  undefined1 *puVar11;
  undefined8 unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  int extraout_R8;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar12 [16];
  
  do {
    puVar11 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x4a8)) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      uVar7 = *(undefined8 *)(param_2 + 0xc0);
      uVar6 = *(undefined8 *)(param_2 + 200);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2078;
      iVar5 = func_0x00af7480(param_1,uVar7,uVar6);
      if ((extraout_BL == '\0') || (iVar5 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x400) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3f8) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2e4a;
        uVar7 = func_0x0040ab80(uVar7,uVar6);
        *(undefined **)((int)register0x00000020 + -0x400) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3f8) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2e85;
        auVar12 = func_0x004cc9c0(&UNK_00d17ce4,0x3a,
                                  (undefined1 *)((int)register0x00000020 + -0x400),1,1);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2ea5;
        func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x408) = iVar5;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b20b6;
      func_0x00809ae0(*(undefined8 *)((int)register0x00000020 + 0x18),
                      *(undefined8 *)((int)register0x00000020 + 0x20),
                      *(undefined8 *)((int)register0x00000020 + 0x28));
      *(undefined1 **)((int)register0x00000020 + -0x538) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b20d0;
      func_0x0046599a();
      *(undefined8 *)((int)register0x00000020 + -0x538) =
           *(undefined8 *)((int)register0x00000020 + -0x538);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b20ef;
      func_0x00465622();
      uVar7 = *(undefined8 *)((int)register0x00000020 + -0x538);
      uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x408) + 0x50);
      uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x408) + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2108;
      uVar6 = func_0x0040ab80(uVar6,uVar1);
      *(undefined **)((int)register0x00000020 + -0x328) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -800) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2134;
      uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x340),
                              *(undefined8 *)((int)register0x00000020 + -0x338));
      *(undefined **)((int)register0x00000020 + -0x318) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x310) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2165;
      uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x378),
                              *(undefined8 *)((int)register0x00000020 + -0x370));
      *(undefined **)((int)register0x00000020 + -0x308) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x300) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2189;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x368));
      *(undefined **)((int)register0x00000020 + -0x2f8) = &UNK_00c42e60;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b21ad;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x350));
      *(undefined **)((int)register0x00000020 + -0x2e8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2e0) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b21d9;
      uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x360),
                              *(undefined8 *)((int)register0x00000020 + -0x358));
      *(undefined **)((int)register0x00000020 + -0x2d8) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x2d0) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b21fd;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x330));
      *(undefined **)((int)register0x00000020 + -0x2c8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = uVar6;
      *(undefined **)((int)register0x00000020 + -0x2b8) = &UNK_00c40d60;
      *(undefined **)((int)register0x00000020 + -0x2b0) =
           &runtime_staticuint64s + (uint)*(byte *)((int)register0x00000020 + -0x348) * 8;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b225f;
      auVar12 = func_0x004cc9c0(&UNK_00d42feb,0x71,(undefined1 *)((int)register0x00000020 + -0x328),
                                8,8);
      uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2278;
      func_0x00530e00(uVar6,auVar12._0_8_,auVar12._8_8_);
      if (tx2_internal_config_ConsignEnabled == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x400) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3f8) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x408) + 0x50);
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x408) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2dbf;
        uVar7 = func_0x0040ab80(uVar7,uVar6);
        *(undefined **)((int)register0x00000020 + -0x400) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3f8) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2df7;
        auVar12 = func_0x004cc9c0(&UNK_00d1e053,0x42,
                                  (undefined1 *)((int)register0x00000020 + -0x400),1,1);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2e16;
        func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
        return;
      }
      if (*(char *)((int)register0x00000020 + -0x348) == '\0') {
        iVar5 = *(int *)((int)register0x00000020 + 8);
LAB_009b2d6f:
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2d90;
        func_0x009adc80(iVar5,*(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x408),&UNK_00d11bf5,0x33);
        return;
      }
      iVar5 = *(int *)((int)register0x00000020 + 8);
      if (*(int *)(iVar5 + 8) == 0) goto LAB_009b2d6f;
      *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x538) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b22cf;
      uVar6 = func_0x00465614();
      uVar7 = *(undefined8 *)((int)register0x00000020 + -0x538);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b22f8;
      func_0x009ad860(uVar6,*(undefined8 *)((int)register0x00000020 + -0x408),
                      *(undefined8 *)((int)register0x00000020 + -0x378),
                      *(undefined8 *)((int)register0x00000020 + -0x370),
                      *(undefined8 *)((int)register0x00000020 + -0x368));
      *(undefined8 *)((int)register0x00000020 + -0xb0) =
           *(undefined8 *)((int)register0x00000020 + -0x528);
      *(undefined8 *)((int)register0x00000020 + -0x538) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b232f;
      func_0x00465954();
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0xb0);
      *(undefined8 *)((int)register0x00000020 + -0x538) =
           *(undefined8 *)((int)register0x00000020 + -0x538);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b236f;
      cVar4 = func_0x00465954();
      if (cVar4 == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x400) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3f8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2cfc;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x378),
                                *(undefined8 *)((int)register0x00000020 + -0x370));
        *(undefined **)((int)register0x00000020 + -0x400) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3f8) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2d34;
        auVar12 = func_0x004cc9c0(&UNK_00cf196f,0x19,
                                  (undefined1 *)((int)register0x00000020 + -0x400),1,1);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2d57;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x408),auVar12._0_8_,
                        auVar12._8_8_);
        return;
      }
      iVar5 = *(int *)((int)register0x00000020 + -0x408);
      *(undefined8 *)((int)register0x00000020 + -0x158) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x538) =
           *(undefined8 *)((int)register0x00000020 + -0x538);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b23cf;
      func_0x00465954();
      uVar7 = *(undefined8 *)((int)register0x00000020 + -0x538);
      uVar6 = *(undefined8 *)(iVar5 + 0x50);
      if (*(int *)((int)register0x00000020 + -0x120) < 1) {
        if (*(int *)(iVar5 + 0x58) == 0) {
          cVar4 = '\0';
        }
        else if (*(int *)((int)register0x00000020 + -0x128) == *(int *)(iVar5 + 0x58)) {
          *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b241c;
          cVar4 = func_0x004029c0(*(undefined8 *)((int)register0x00000020 + -0x130),uVar6);
          iVar5 = *(int *)((int)register0x00000020 + -0x408);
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
        *(undefined8 *)((int)register0x00000020 + -0x3b8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3b0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x3a8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3a0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x398) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x390) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x388) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x380) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(iVar5 + 0x50);
        uVar6 = *(undefined8 *)(iVar5 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2bce;
        uVar7 = func_0x0040ab80(uVar7,uVar6);
        *(undefined **)((int)register0x00000020 + -0x3b8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3b0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2bfa;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x378),
                                *(undefined8 *)((int)register0x00000020 + -0x370));
        *(undefined **)((int)register0x00000020 + -0x3a8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3a0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2c26;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1d8),
                                *(undefined8 *)((int)register0x00000020 + -0x1d0));
        *(undefined **)((int)register0x00000020 + -0x398) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x390) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2c4a;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x1c8));
        *(undefined **)((int)register0x00000020 + -0x388) = &UNK_00c42420;
        *(undefined8 *)((int)register0x00000020 + -0x380) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2c85;
        auVar12 = func_0x004cc9c0(&UNK_00d2b897,0x51,
                                  (undefined1 *)((int)register0x00000020 + -0x3b8),4,4);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2ca5;
        func_0x00530e00(uVar7,auVar12._0_8_,auVar12._8_8_);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2cce;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x408),&UNK_00cefcfc,0x18);
        return;
      }
      if (*(int *)((int)register0x00000020 + -0x178) != 0) {
        *(undefined8 *)((int)register0x00000020 + -0x3d8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3d0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3c0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2b0e;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x1f0));
        *(undefined **)((int)register0x00000020 + -0x3d8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3d0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2b32;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x178));
        *(undefined **)((int)register0x00000020 + -0x3c8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x3c0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2b6a;
        auVar12 = func_0x004cc9c0(&UNK_00cfc0d5,0x20,
                                  (undefined1 *)((int)register0x00000020 + -0x3d8),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2b8d;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x408),auVar12._0_8_,
                        auVar12._8_8_);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b244b;
      func_0x004b31a0();
      *(undefined8 *)((int)register0x00000020 + -0x3f0) = extraout_RAX;
      *(int *)((int)register0x00000020 + -1000) = extraout_RBX;
      *(undefined8 *)((int)register0x00000020 + -0x3e0) = extraout_RCX;
      iVar5 = extraout_RBX;
      if ((int)*(uint *)((int)register0x00000020 + -0x3f0) < 0) {
        iVar5 = ((*(uint *)((int)register0x00000020 + -0x3f0) & 0x7fffffffffffffff) >> 0x1e) +
                0xdd7b17f80;
      }
      if (*(int *)((int)register0x00000020 + -0x180) <= iVar5 + -0xe7791f700) {
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2ad7;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x408),&UNK_00d0bc28,0x2d);
        return;
      }
      if (*(int *)((int)register0x00000020 + -0x350) < 1) {
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2a9e;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x408),&UNK_00ce7981,0x14);
        return;
      }
      *(int *)((int)register0x00000020 + -0x440) = iVar5;
      uVar6 = *(undefined8 *)(*(int *)(*(int *)((int)register0x00000020 + 8) + 8) + 0x10);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b24fc;
      auVar12 = func_0x0076e980(uVar6,*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x1f0),
                                *(int *)((int)register0x00000020 + -0x350),
                                *(undefined8 *)((int)register0x00000020 + -0x360),
                                *(undefined8 *)((int)register0x00000020 + -0x358));
      if (auVar12._0_8_ != 0) {
        *(int *)((int)register0x00000020 + -0x418) = auVar12._8_8_;
        *(int *)((int)register0x00000020 + -0x448) = auVar12._0_8_;
        *(undefined8 *)((int)register0x00000020 + -0x3d8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3d0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3c0) = in_XMM15_Qb;
        uVar7 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x408) + 0x50);
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x408) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b29a5;
        uVar7 = func_0x0040ab80(uVar7,uVar6);
        *(undefined **)((int)register0x00000020 + -0x3d8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3d0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b29d1;
        uVar7 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                                *(undefined8 *)((int)register0x00000020 + -0x1f0));
        *(undefined **)((int)register0x00000020 + -0x3c8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3c0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2a09;
        auVar12 = func_0x004cc9c0(&UNK_00d128b8,0x34,
                                  (undefined1 *)((int)register0x00000020 + -0x3d8),2,2);
        uVar7 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2a38;
        func_0x00530f60(uVar7,auVar12._0_8_,auVar12._8_8_,
                        *(undefined8 *)((int)register0x00000020 + -0x448),
                        *(undefined8 *)((int)register0x00000020 + -0x418));
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2a65;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x408),&UNK_00d01a87,0x24);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x430) =
           *(undefined8 *)((int)register0x00000020 + -0x1a8);
      *(undefined8 *)((int)register0x00000020 + -0x438) =
           *(undefined8 *)((int)register0x00000020 + -0x198);
      *(undefined8 *)((int)register0x00000020 + -0x410) =
           *(undefined8 *)((int)register0x00000020 + -0x1a0);
      *(undefined8 *)((int)register0x00000020 + -0x1a8) =
           *(undefined8 *)((int)register0x00000020 + -0x350);
      *(undefined8 *)((int)register0x00000020 + -0x1a0) =
           *(undefined8 *)((int)register0x00000020 + -0x360);
      *(undefined8 *)((int)register0x00000020 + -0x198) =
           *(undefined8 *)((int)register0x00000020 + -0x358);
      *(undefined8 *)((int)register0x00000020 + -0x528) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x538) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2591;
      func_0x00465954();
      uVar7 = *(undefined8 *)((int)register0x00000020 + -0x538);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b259a;
      func_0x009ad7c0();
      *(undefined8 *)((int)register0x00000020 + -0x528) = extraout_RAX_00;
      *(undefined8 *)((int)register0x00000020 + -0x520) = extraout_RBX_00;
      *(undefined8 *)((int)register0x00000020 + -0x518) = extraout_RCX_00;
      *(undefined **)((int)register0x00000020 + -0x510) = &UNK_00cd3191;
      *(undefined8 *)((int)register0x00000020 + -0x508) = 6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2605;
      func_0x009ace80(*(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10),
                      *(undefined8 *)((int)register0x00000020 + -0x408),
                      *(undefined8 *)((int)register0x00000020 + -0x1f8),
                      *(undefined8 *)((int)register0x00000020 + -0x1f0),
                      *(undefined8 *)((int)register0x00000020 + -0x1c0),
                      *(undefined8 *)((int)register0x00000020 + -0x1b8),
                      *(undefined8 *)((int)register0x00000020 + -0x1b0));
      iVar5 = *(int *)((int)register0x00000020 + -0x438);
      if (iVar5 == 0) {
        iVar5 = 3;
        puVar9 = &UNK_00cd0e0b;
      }
      else {
        puVar9 = *(undefined **)((int)register0x00000020 + -0x410);
      }
      *(int *)((int)register0x00000020 + -0x450) = iVar5;
      *(undefined **)((int)register0x00000020 + -0x420) = puVar9;
      iVar5 = *(int *)((int)register0x00000020 + -0x358);
      puVar9 = *(undefined **)((int)register0x00000020 + -0x360);
      if (iVar5 == 0) {
        iVar5 = 3;
        puVar9 = &UNK_00cd0e0b;
      }
      *(int *)((int)register0x00000020 + -0x458) = iVar5;
      *(undefined **)((int)register0x00000020 + -0x428) = puVar9;
      *(undefined8 *)((int)register0x00000020 + -0x538) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b268f;
      func_0x00465622();
      uVar7 = *(undefined8 *)((int)register0x00000020 + -0x538);
      uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x408) + 0x50);
      uVar1 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x408) + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b26a8;
      uVar6 = func_0x0040ab80(uVar6,uVar1);
      *(undefined **)((int)register0x00000020 + -0x328) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -800) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b26d4;
      uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x1f8),
                              *(undefined8 *)((int)register0x00000020 + -0x1f0));
      *(undefined **)((int)register0x00000020 + -0x318) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x310) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b26f8;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x430));
      *(undefined **)((int)register0x00000020 + -0x308) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x300) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b271c;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x1a8));
      *(undefined **)((int)register0x00000020 + -0x2f8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2f0) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2748;
      uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x420),
                              *(undefined8 *)((int)register0x00000020 + -0x450));
      *(undefined **)((int)register0x00000020 + -0x2e8) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x2e0) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2774;
      uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x428),
                              *(undefined8 *)((int)register0x00000020 + -0x458));
      *(undefined **)((int)register0x00000020 + -0x2d8) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x2d0) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2798;
      uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -400));
      *(undefined **)((int)register0x00000020 + -0x2c8) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x2c0) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b27d5;
      uVar6 = func_0x0040ab00((*(int *)((int)register0x00000020 + -0x180) -
                              *(int *)((int)register0x00000020 + -0x440)) + 0xe7791f700);
      *(undefined **)((int)register0x00000020 + -0x2b8) = &UNK_00c42420;
      *(undefined8 *)((int)register0x00000020 + -0x2b0) = uVar6;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b280d;
      auVar12 = func_0x004cc9c0(&UNK_00d51411,0x94,(undefined1 *)((int)register0x00000020 + -0x328),
                                8,8);
      uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b282c;
      func_0x00530e00(uVar6,auVar12._0_8_,auVar12._8_8_);
      *(undefined8 *)((int)register0x00000020 + -0x2a8) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x538) = uVar7;
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b285b;
      func_0x00465954();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x538);
      uVar2 = *(uint *)((int)register0x00000020 + -0x260);
      pcVar3 = *(char **)((int)register0x00000020 + -0x268);
      if (((int)uVar2 < 4) || (*pcVar3 == '\0')) {
        uVar8 = 0;
        goto LAB_009b28ae;
      }
      uVar10 = (uint)(byte)pcVar3[1];
      if ((int)uVar2 < (int)(uVar10 + 4)) {
        uVar8 = 0;
LAB_009b28ae:
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b28b6;
        func_0x007e6680(uVar8);
        *(undefined8 *)((int)register0x00000020 + -0x3d8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3d0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x3c8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x3c0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b28cd;
        uVar7 = func_0x0040ab80();
        *(undefined **)((int)register0x00000020 + -0x3d8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x3d0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b28f1;
        uVar7 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x350));
        *(undefined **)((int)register0x00000020 + -0x3c8) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x3c0) = uVar7;
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2929;
        auVar12 = func_0x004cc9c0(&UNK_00d08518,0x2a,
                                  (undefined1 *)((int)register0x00000020 + -0x3d8),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b295d;
        func_0x00987160(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x408),0,0,&UNK_00cd2f81,6,
                        auVar12._0_8_,auVar12._8_8_);
        return;
      }
      if (uVar10 + 2 < uVar2) {
        if (uVar10 + 3 < uVar2) {
          uVar8 = *(undefined2 *)(pcVar3 + uVar10 + 2);
          goto LAB_009b28ae;
        }
        *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2eca;
        func_0x00465340();
      }
      puVar11 = (undefined1 *)((int)register0x00000020 + -0x528);
      *(undefined8 *)((int)register0x00000020 + -0x530) = 0x9b2ecf;
      func_0x00465340();
      param_1 = extraout_RAX_01;
      param_3 = extraout_RCX_01;
      param_2 = extraout_RBX_01;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
    }
    *(undefined8 *)(puVar11 + 8) = param_1;
    *(int *)(puVar11 + 0x10) = param_2;
    *(undefined8 *)(puVar11 + 0x18) = param_3;
    *(undefined8 *)(puVar11 + 0x20) = param_4;
    *(undefined8 *)(puVar11 + 0x28) = param_5;
    *(undefined8 *)(puVar11 + -8) = 0x9b2eee;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar11 + 8);
    param_2 = *(int *)(puVar11 + 0x10);
    param_3 = *(undefined8 *)(puVar11 + 0x18);
    param_4 = *(undefined8 *)(puVar11 + 0x20);
    param_5 = *(undefined8 *)(puVar11 + 0x28);
    register0x00000020 = (BADSPACEBASE *)puVar11;
  } while( true );
}

