
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_9ae740(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  int iVar4;
  undefined8 uVar5;
  undefined8 extraout_RAX;
  int extraout_RAX_00;
  undefined8 uVar6;
  undefined8 extraout_RAX_01;
  undefined8 extraout_RAX_02;
  undefined8 extraout_RAX_03;
  int extraout_RAX_04;
  undefined8 extraout_RAX_05;
  uint uVar7;
  undefined8 extraout_RAX_06;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  uint uVar8;
  undefined8 extraout_RCX_01;
  undefined8 extraout_RCX_02;
  undefined8 extraout_RCX_03;
  undefined8 extraout_RCX_04;
  undefined8 extraout_RCX_05;
  undefined8 extraout_RCX_06;
  undefined8 extraout_RCX_07;
  int iVar9;
  undefined *puVar10;
  char extraout_BL;
  int extraout_RBX;
  int extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined8 extraout_RBX_02;
  undefined8 extraout_RBX_03;
  undefined8 extraout_RBX_04;
  undefined8 extraout_RBX_05;
  undefined8 extraout_RBX_06;
  undefined8 extraout_RBX_07;
  uint extraout_RBX_08;
  int extraout_RBX_09;
  undefined8 unaff_RBP;
  undefined8 extraout_RSI;
  undefined8 extraout_RSI_00;
  int extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 extraout_R8;
  undefined8 extraout_R10;
  int unaff_R14;
  double dVar11;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar12 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x690)) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
      *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      uVar5 = *(undefined8 *)(param_2 + 0xc0);
      uVar6 = *(undefined8 *)(param_2 + 200);
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae7b8;
      iVar4 = func_0x00af7480(param_1,uVar5,uVar6);
      if ((extraout_BL == '\0') || (iVar4 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0x548) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x540) = in_XMM15_Qb;
        uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aeeb0;
        uVar5 = func_0x0040ab80(uVar5,uVar6);
        *(undefined **)((int)register0x00000020 + -0x548) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x540) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aeee8;
        auVar12 = func_0x004cc9c0(&UNK_00d17bfc,0x3a,
                                  (undefined1 *)((int)register0x00000020 + -0x548),1,1);
        uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aef07;
        func_0x00530e00(uVar5,auVar12._0_8_,auVar12._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x570) = iVar4;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae7f6;
      func_0x008089c0(*(undefined8 *)((int)register0x00000020 + 0x18),
                      *(undefined8 *)((int)register0x00000020 + 0x20),
                      *(undefined8 *)((int)register0x00000020 + 0x28));
      *(undefined8 *)((int)register0x00000020 + -0x390) =
           *(undefined8 *)((int)register0x00000020 + -0x710);
      *(undefined1 **)((int)register0x00000020 + -0x720) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae82f;
      func_0x0046599a();
      *(undefined8 *)((int)register0x00000020 + -0x720) =
           *(undefined8 *)((int)register0x00000020 + -0x720);
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae84f;
      func_0x00465614();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x720);
      uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x50);
      uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x58);
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae868;
      uVar5 = func_0x0040ab80(uVar5,uVar6);
      *(undefined **)((int)register0x00000020 + -0x240) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x238) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae894;
      uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x350),
                              *(undefined8 *)((int)register0x00000020 + -0x348));
      *(undefined **)((int)register0x00000020 + -0x230) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x228) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae8b8;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x390));
      *(undefined **)((int)register0x00000020 + -0x220) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x218) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae8dc;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x388));
      *(undefined **)((int)register0x00000020 + -0x210) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x208) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae905;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x380));
      *(undefined **)((int)register0x00000020 + -0x200) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae929;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x378));
      *(undefined **)((int)register0x00000020 + -0x1f0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x1e8) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae955;
      uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x370),
                              *(undefined8 *)((int)register0x00000020 + -0x368));
      *(undefined **)((int)register0x00000020 + -0x1e0) = &UNK_00c42c20;
      *(undefined8 *)((int)register0x00000020 + -0x1d8) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae979;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x360));
      *(undefined **)((int)register0x00000020 + -0x1d0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x1c8) = uVar5;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae99d;
      uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x340));
      *(undefined **)((int)register0x00000020 + -0x1c0) = &UNK_00c42360;
      *(undefined8 *)((int)register0x00000020 + -0x1b8) = uVar5;
      *(undefined **)((int)register0x00000020 + -0x1b0) = &UNK_00c40d60;
      *(undefined **)((int)register0x00000020 + -0x1a8) =
           &runtime_staticuint64s + (uint)*(byte *)((int)register0x00000020 + -0x358) * 8;
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9ae9ff;
      auVar12 = func_0x004cc9c0(&UNK_00d4bb9e,0x83,(undefined1 *)((int)register0x00000020 + -0x240),
                                10,10);
      uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aea18;
      func_0x00530e00(uVar5,auVar12._0_8_,auVar12._8_8_);
      if (tx2_internal_config_ConsignEnabled == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x548) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x540) = in_XMM15_Qb;
        uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x50);
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aee25;
        uVar5 = func_0x0040ab80(uVar5,uVar6);
        *(undefined **)((int)register0x00000020 + -0x548) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x540) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aee5d;
        auVar12 = func_0x004cc9c0(&UNK_00d34706,0x5b,
                                  (undefined1 *)((int)register0x00000020 + -0x548),1,1);
        uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aee7c;
        func_0x00530e00(uVar5,auVar12._0_8_,auVar12._8_8_);
        return;
      }
      if (*(char *)((int)register0x00000020 + -0x358) == '\0') {
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aedf6;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x570),&UNK_00d0cb06,0x2e);
        return;
      }
      if (*(int *)(*(int *)((int)register0x00000020 + 8) + 8) == 0) {
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aedbd;
        func_0x009adc80(*(int *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x570),&UNK_00d05087,0x27);
        return;
      }
      if (*(int *)(*(int *)((int)register0x00000020 + -0x570) + 0x2d0) < 0x12) {
        *(undefined8 *)((int)register0x00000020 + -0x520) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x518) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x510) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x508) = in_XMM15_Qb;
        *(undefined **)((int)register0x00000020 + -0x520) = &UNK_00c42360;
        *(undefined **)((int)register0x00000020 + -0x518) = &UNK_0100ffa0;
        uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x2d0);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aed31;
        uVar5 = func_0x0040ab00(uVar5);
        *(undefined **)((int)register0x00000020 + -0x510) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x508) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aed69;
        auVar12 = func_0x004cc9c0(&UNK_00d0a9b7,0x2c,
                                  (undefined1 *)((int)register0x00000020 + -0x520),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aed8c;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x570),auVar12._0_8_,
                        auVar12._8_8_);
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aea65;
      func_0x004b31a0();
      *(undefined8 *)((int)register0x00000020 + -0x538) = extraout_RAX;
      *(int *)((int)register0x00000020 + -0x530) = extraout_RBX;
      *(undefined8 *)((int)register0x00000020 + -0x528) = extraout_RCX;
      iVar4 = extraout_RBX;
      if ((int)*(uint *)((int)register0x00000020 + -0x538) < 0) {
        iVar4 = ((*(uint *)((int)register0x00000020 + -0x538) & 0x7fffffffffffffff) >> 0x1e) +
                0xdd7b17f80;
      }
      iVar1 = *(int *)((int)register0x00000020 + -0x570);
      iVar9 = *(int *)(iVar1 + 0x2d0);
      if (iVar9 < 0x12) {
        iVar9 = 0;
      }
      else {
        iVar9 = (SUB168(SEXT816(-0x3333333333333333) * SEXT816(iVar9 + -0x12),8) + iVar9 + -0x12 >>
                3) + 1;
      }
      *(int *)((int)register0x00000020 + -0x608) = iVar9;
      if (*(int *)(iVar1 + 0x10) == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = *(undefined8 *)(*(int *)(iVar1 + 0x10) + 0xd0);
      }
      *(int *)((int)register0x00000020 + -0x600) = iVar4;
      iVar9 = *(int *)(*(int *)((int)register0x00000020 + 8) + 8);
      uVar6 = *(undefined8 *)(iVar1 + 0x50);
      uVar2 = *(undefined8 *)(iVar1 + 0x58);
      *(int *)((int)register0x00000020 + -0x5f8) = iVar4 + -0xe7791f700;
      uVar3 = *(undefined8 *)(iVar9 + 0x10);
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aeb3f;
      func_0x0076fb00(uVar3,uVar5,uVar6,uVar2);
      iVar4 = extraout_RAX_00;
      if (extraout_RBX_00 != 0) {
        *(undefined8 *)((int)register0x00000020 + -0x550) = extraout_RCX_00;
        *(int *)((int)register0x00000020 + -0x598) = extraout_RBX_00;
        *(undefined8 *)((int)register0x00000020 + -0x548) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x540) = in_XMM15_Qb;
        uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x50);
        uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aeb77;
        uVar5 = func_0x0040ab80(uVar5,uVar6);
        *(undefined **)((int)register0x00000020 + -0x548) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x540) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aebaf;
        auVar12 = func_0x004cc9c0(&UNK_00d010d3,0x24,
                                  (undefined1 *)((int)register0x00000020 + -0x548),1,1);
        uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aebde;
        func_0x00530f60(uVar5,auVar12._0_8_,auVar12._8_8_,
                        *(undefined8 *)((int)register0x00000020 + -0x598),
                        *(undefined8 *)((int)register0x00000020 + -0x550));
        iVar4 = 0;
      }
      if (*(int *)((int)register0x00000020 + -0x608) <= iVar4) {
        *(undefined8 *)((int)register0x00000020 + -0x4d0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4c8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4c0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4b8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4b0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4a8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4a0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x498) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aec33;
        uVar5 = func_0x0040ab00();
        *(undefined **)((int)register0x00000020 + -0x4d0) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x4c8) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aec57;
        uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x608));
        *(undefined **)((int)register0x00000020 + -0x4c0) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x4b8) = uVar5;
        *(undefined **)((int)register0x00000020 + -0x4b0) = &UNK_00c42360;
        *(undefined **)((int)register0x00000020 + -0x4a8) = &UNK_0100ffa0;
        *(undefined **)((int)register0x00000020 + -0x4a0) = &UNK_00c42360;
        *(undefined **)((int)register0x00000020 + -0x498) = &UNK_0100fed8;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aecbd;
        auVar12 = func_0x004cc9c0(&UNK_00d15572,0x37,
                                  (undefined1 *)((int)register0x00000020 + -0x4d0),4,4);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aece5;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x570),auVar12._0_8_,
                        auVar12._8_8_);
        return;
      }
      iVar4 = *(int *)(*(int *)((int)register0x00000020 + -0x570) + 0x2e0);
      uVar7 = *(uint *)(*(int *)((int)register0x00000020 + -0x570) + 0x2e8);
      for (uVar8 = 0; (int)uVar8 < (int)uVar7; uVar8 = uVar8 + 1) {
        if ((*(int *)((int)register0x00000020 + -0x390) == *(int *)(iVar4 + uVar8 * 0x58)) &&
           (*(int *)((int)register0x00000020 + -0x388) == *(int *)(iVar4 + 8 + uVar8 * 0x58)))
        goto LAB_009aef62;
      }
      uVar8 = 0xffffffffffffffff;
LAB_009aef62:
      if ((int)uVar8 < 0) {
        *(undefined8 *)((int)register0x00000020 + -0x520) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x518) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x510) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x508) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9b0014;
        uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x390));
        *(undefined **)((int)register0x00000020 + -0x520) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x518) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9b0038;
        uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x388));
        *(undefined **)((int)register0x00000020 + -0x510) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x508) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9b0070;
        auVar12 = func_0x004cc9c0(&UNK_00d03f7f,0x26,
                                  (undefined1 *)((int)register0x00000020 + -0x520),2,2);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9b0093;
        func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x570),auVar12._0_8_,
                        auVar12._8_8_);
        return;
      }
      if (uVar8 < uVar7) {
        *(undefined8 *)((int)register0x00000020 + -1000) = *(undefined8 *)(iVar4 + uVar8 * 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x720) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aefaf;
        uVar6 = func_0x0046599a();
        uVar5 = *(undefined8 *)((int)register0x00000020 + -0x720);
        iVar4 = *(int *)((int)register0x00000020 + -0x380);
        if (iVar4 < 1) {
          iVar4 = 1;
        }
        if (*(int *)((int)register0x00000020 + -0x3d0) < iVar4) {
          *(undefined8 *)((int)register0x00000020 + -0x520) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x518) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x510) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x508) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aff5e;
          uVar5 = func_0x0040ab00(iVar4);
          *(undefined **)((int)register0x00000020 + -0x520) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x518) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aff85;
          uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3d0));
          *(undefined **)((int)register0x00000020 + -0x510) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x508) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9affbd;
          auVar12 = func_0x004cc9c0(&UNK_00d02dc0,0x25,
                                    (undefined1 *)((int)register0x00000020 + -0x520),2,2);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9affe5;
          func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x570),auVar12._0_8_,
                          auVar12._8_8_);
          return;
        }
        if (10 < iVar4) {
          *(undefined8 *)((int)register0x00000020 + -0x548) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x540) = in_XMM15_Qb;
          *(undefined **)((int)register0x00000020 + -0x548) = &UNK_00c42360;
          *(undefined **)((int)register0x00000020 + -0x540) = &UNK_0100fed8;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aff11;
          auVar12 = func_0x004cc9c0(&UNK_00cf17f8,0x19,
                                    (undefined1 *)((int)register0x00000020 + -0x548),1);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aff34;
          func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x570),auVar12._0_8_,
                          auVar12._8_8_);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x5f0) = uVar6;
        *(int *)((int)register0x00000020 + -0x5d8) = iVar4;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9aeffc;
        iVar4 = func_0x007e8160(*(undefined8 *)((int)register0x00000020 + -0x3d8));
        if ((iVar4 != 0) && (*(int *)(iVar4 + 0x18) == 9)) {
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af025;
          func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x3d8));
          *(undefined8 *)((int)register0x00000020 + -0x548) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x540) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af033;
          uVar5 = func_0x0040ab80();
          *(undefined **)((int)register0x00000020 + -0x548) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x540) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af06b;
          auVar12 = func_0x004cc9c0(&UNK_00d03c61,0x26,
                                    (undefined1 *)((int)register0x00000020 + -0x548),1,1);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af08e;
          func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x570),auVar12._0_8_,
                          auVar12._8_8_);
          return;
        }
        if (*(int *)((int)register0x00000020 + -0x378) < 1) {
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afebe;
          func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x570),&UNK_00ce7981,0x14);
          return;
        }
        uVar7 = *(int *)((int)register0x00000020 + -0x5f0) + 1;
        uVar8 = uVar7;
        if ((int)uVar7 < 1) {
          uVar8 = 1;
        }
        if (0x1e < (int)uVar8) {
          uVar8 = 0x1e;
        }
        iVar4 = *(int *)((int)register0x00000020 + -0x360);
        if (iVar4 == 0x15180) {
          iVar4 = 0;
        }
        else if (iVar4 == 0x2a300) {
          iVar4 = 1;
        }
        else if (iVar4 == 0x3f480) {
          iVar4 = 2;
        }
        else {
          iVar4 = -1;
        }
        if (iVar4 == 1) {
          dVar11 = _tx2_internal_config_ConsignTaxMedium;
        }
        else if (iVar4 == 2) {
          dVar11 = _tx2_internal_config_ConsignTaxLong;
        }
        else {
          dVar11 = _tx2_internal_config_ConsignTaxShort;
        }
        iVar4 = (int)(dVar11 * (double)(1 << ((byte)uVar8 & 0x3f) & -(uint)(uVar8 < 0x40)) * 10.0);
        if (*(int *)(*(int *)((int)register0x00000020 + -0x570) + 0x148) < iVar4) {
          *(undefined8 *)((int)register0x00000020 + -0x520) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x518) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x510) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x508) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afdfc;
          uVar5 = func_0x0040ab00();
          *(undefined **)((int)register0x00000020 + -0x520) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x518) = uVar5;
          uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x148);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afe27;
          uVar5 = func_0x0040ab00(uVar5);
          *(undefined **)((int)register0x00000020 + -0x510) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x508) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afe5f;
          auVar12 = func_0x004cc9c0(&UNK_00d03cd3,0x26,
                                    (undefined1 *)((int)register0x00000020 + -0x520),2,2);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afe85;
          func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x570),auVar12._0_8_,
                          auVar12._8_8_);
          return;
        }
        *(uint *)((int)register0x00000020 + -0x5a8) = uVar7;
        *(int *)((int)register0x00000020 + -0x610) = iVar4;
        *(undefined8 *)((int)register0x00000020 + -0x440) =
             *(undefined8 *)((int)register0x00000020 + -1000);
        *(undefined8 *)((int)register0x00000020 + -0x720) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af1ef;
        func_0x0046599a();
        *(undefined8 *)((int)register0x00000020 + -0x428) =
             *(undefined8 *)((int)register0x00000020 + -0x5d8);
        *(undefined8 *)((int)register0x00000020 + -0x710) =
             *(undefined8 *)((int)register0x00000020 + -0x440);
        *(undefined8 *)((int)register0x00000020 + -0x720) =
             *(undefined8 *)((int)register0x00000020 + -0x720);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af22f;
        func_0x0046599a();
        uVar5 = *(undefined8 *)((int)register0x00000020 + -0x720);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af238;
        func_0x00a22660();
        *(undefined8 *)((int)register0x00000020 + -0x2d8) =
             *(undefined8 *)((int)register0x00000020 + -0x6b8);
        *(undefined8 *)((int)register0x00000020 + -0x720) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af26f;
        func_0x00465962();
        *(undefined8 *)((int)register0x00000020 + -0x710) =
             *(undefined8 *)((int)register0x00000020 + -0x2d8);
        *(undefined8 *)((int)register0x00000020 + -0x720) =
             *(undefined8 *)((int)register0x00000020 + -0x720);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af29b;
        func_0x00465962();
        uVar5 = *(undefined8 *)((int)register0x00000020 + -0x720);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af2a5;
        func_0x00807480();
        iVar4 = *(int *)((int)register0x00000020 + -0x570);
        *(undefined8 *)((int)register0x00000020 + -0x5c0) = extraout_RBX_01;
        *(undefined8 *)((int)register0x00000020 + -0x568) = extraout_RAX_01;
        *(undefined8 *)((int)register0x00000020 + -0x5b8) = extraout_RCX_01;
        *(undefined8 *)((int)register0x00000020 + -0x1a0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x198) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x720) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af30f;
        func_0x00465614();
        uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0x188) =
             *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        *(undefined8 *)((int)register0x00000020 + -0x180) = uVar5;
        uVar5 = *(undefined8 *)(iVar4 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x178) = *(undefined8 *)(iVar4 + 0x50);
        *(undefined8 *)((int)register0x00000020 + -0x170) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x168) = extraout_R8;
        *(undefined8 *)((int)register0x00000020 + -0x160) = extraout_RAX_02;
        *(undefined8 *)((int)register0x00000020 + -0x158) = extraout_RBX_02;
        *(undefined8 *)((int)register0x00000020 + -0x150) = extraout_RCX_02;
        *(undefined8 *)((int)register0x00000020 + -0x148) =
             *(undefined8 *)((int)register0x00000020 + -0x378);
        *(undefined8 *)((int)register0x00000020 + -0x140) =
             *(undefined8 *)((int)register0x00000020 + -0x370);
        *(undefined8 *)((int)register0x00000020 + -0x138) =
             *(undefined8 *)((int)register0x00000020 + -0x368);
        *(undefined8 *)((int)register0x00000020 + -0x130) =
             *(undefined8 *)((int)register0x00000020 + -0x360);
        *(undefined8 *)((int)register0x00000020 + -0x128) =
             *(undefined8 *)((int)register0x00000020 + -0x5f8);
        *(int *)((int)register0x00000020 + -0x120) =
             *(int *)((int)register0x00000020 + -0x360) + *(int *)((int)register0x00000020 + -0x600)
             + -0xe7791f700;
        *(undefined8 *)((int)register0x00000020 + -0x710) =
             *(undefined8 *)((int)register0x00000020 + -0x1a0);
        *(undefined8 *)((int)register0x00000020 + -0x720) =
             *(undefined8 *)((int)register0x00000020 + -0x720);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af42f;
        func_0x00465954();
        uVar5 = *(undefined8 *)((int)register0x00000020 + -0x720);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af43b;
        func_0x0076e360(extraout_R10);
        if (extraout_RDI != 0) {
          *(int *)((int)register0x00000020 + -0x5c8) = extraout_RDI;
          *(undefined8 *)((int)register0x00000020 + -0x578) = extraout_RSI;
          *(undefined8 *)((int)register0x00000020 + -0x548) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x540) = in_XMM15_Qb;
          uVar5 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x50);
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afd45;
          uVar5 = func_0x0040ab80(uVar5,uVar6);
          *(undefined **)((int)register0x00000020 + -0x548) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x540) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afd7d;
          auVar12 = func_0x004cc9c0(&UNK_00d29629,0x4f,
                                    (undefined1 *)((int)register0x00000020 + -0x548),1,1);
          uVar5 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afdac;
          func_0x00530f60(uVar5,auVar12._0_8_,auVar12._8_8_,
                          *(undefined8 *)((int)register0x00000020 + -0x5c8),
                          *(undefined8 *)((int)register0x00000020 + -0x578));
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afdd5;
          func_0x009adc80(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x570),&UNK_00d01a3f,0x24);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x558) = extraout_RBX_03;
        *(undefined8 *)((int)register0x00000020 + -0x5a0) = extraout_RCX_03;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af48e;
        func_0x009b0100(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x570),
                        *(undefined8 *)((int)register0x00000020 + -0x390),
                        *(undefined8 *)((int)register0x00000020 + -0x388),
                        *(undefined8 *)((int)register0x00000020 + -0x5d8));
        iVar4 = *(int *)((int)register0x00000020 + -0x570);
        iVar1 = *(int *)(iVar4 + 0x148);
        iVar9 = *(int *)((int)register0x00000020 + -0x610);
        *(int *)(iVar4 + 0x148) = iVar1 - iVar9;
        uVar6 = *(undefined8 *)(iVar4 + 0x18);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af4bd;
        func_0x00811320(uVar6,iVar1 - iVar9,0,0);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af4db;
        func_0x00978500(*(undefined8 *)((int)register0x00000020 + 8),extraout_RAX_03,extraout_RBX_04
                        ,extraout_RCX_04,*(undefined8 *)((int)register0x00000020 + 0x10));
        if (extraout_RAX_04 != 0) {
          iVar4 = *(int *)((int)register0x00000020 + -0x360);
          if (iVar4 == 0x15180) {
            iVar4 = 0;
          }
          else if (iVar4 == 0x2a300) {
            iVar4 = 1;
          }
          else if (iVar4 == 0x3f480) {
            iVar4 = 2;
          }
          else {
            iVar4 = -1;
          }
          *(undefined8 *)((int)register0x00000020 + -0x5e8) = extraout_RBX_05;
          *(undefined8 *)((int)register0x00000020 + -0x5e0) = extraout_RCX_05;
          *(int *)((int)register0x00000020 + -0x588) = extraout_RAX_04;
          if (iVar4 == 1) {
            dVar11 = _tx2_internal_config_ConsignTaxMedium;
          }
          else if (iVar4 == 2) {
            dVar11 = _tx2_internal_config_ConsignTaxLong;
          }
          else {
            dVar11 = _tx2_internal_config_ConsignTaxShort;
          }
          *(double *)((int)register0x00000020 + -0x618) = dVar11;
          *(undefined8 *)((int)register0x00000020 + -0x720) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af58f;
          func_0x00465630();
          uVar5 = *(undefined8 *)((int)register0x00000020 + -0x720);
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x50);
          uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af5a8;
          uVar6 = func_0x0040ab80(uVar6,uVar2);
          *(undefined **)((int)register0x00000020 + -0x490) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x488) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af5cc;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x610));
          *(undefined **)((int)register0x00000020 + -0x480) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x478) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af5f0;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x5a8));
          *(undefined **)((int)register0x00000020 + -0x470) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x468) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af61a;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x618));
          *(undefined **)((int)register0x00000020 + -0x460) = &UNK_00c415a0;
          *(undefined8 *)((int)register0x00000020 + -0x458) = uVar6;
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x148);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af645;
          uVar6 = func_0x0040ab00(uVar6);
          *(undefined **)((int)register0x00000020 + -0x450) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x448) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af67d;
          auVar12 = func_0x004cc9c0(&UNK_00d2a835,0x50,
                                    (undefined1 *)((int)register0x00000020 + -0x490),5,5);
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0x28);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af6b7;
          func_0x0096a500(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + -0x588),
                          *(undefined8 *)((int)register0x00000020 + -0x5e8),
                          *(undefined8 *)((int)register0x00000020 + -0x5e0),uVar6,auVar12._0_8_,
                          auVar12._8_8_,0);
        }
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af6d4;
        func_0x009b0520(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x570));
        *(undefined8 *)((int)register0x00000020 + -0x710) =
             *(undefined8 *)((int)register0x00000020 + -0x1a0);
        *(undefined8 *)((int)register0x00000020 + -0x720) = uVar5;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af70f;
        func_0x00465954();
        unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x720);
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af718;
        func_0x009ad7c0();
        *(undefined8 *)((int)register0x00000020 + -0x710) = extraout_RAX_05;
        *(undefined8 *)((int)register0x00000020 + -0x708) = extraout_RBX_06;
        *(undefined8 *)((int)register0x00000020 + -0x700) = extraout_RCX_06;
        *(undefined **)((int)register0x00000020 + -0x6f8) = &UNK_00cd9313;
        *(undefined8 *)((int)register0x00000020 + -0x6f0) = 0xc;
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af785;
        func_0x009ace80(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10),
                        *(undefined8 *)((int)register0x00000020 + -0x570),
                        *(undefined8 *)((int)register0x00000020 + -0x558),
                        *(undefined8 *)((int)register0x00000020 + -0x5a0),
                        *(undefined8 *)((int)register0x00000020 + -0x568),
                        *(undefined8 *)((int)register0x00000020 + -0x5c0),
                        *(undefined8 *)((int)register0x00000020 + -0x5b8));
        iVar4 = *(int *)((int)register0x00000020 + -0x360);
        if (iVar4 == 0x15180) {
          uVar7 = 0;
        }
        else if (iVar4 == 0x2a300) {
          uVar7 = 1;
        }
        else if (iVar4 == 0x3f480) {
          uVar7 = 2;
        }
        else {
          uVar7 = 0xffffffffffffffff;
        }
        *(undefined8 *)((int)register0x00000020 + -0x500) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4f8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4f0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x4e0) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = in_XMM15_Qb;
        *(undefined **)((int)register0x00000020 + -0x500) = &UNK_00cd33a1;
        *(undefined8 *)((int)register0x00000020 + -0x4f8) = 6;
        *(undefined **)((int)register0x00000020 + -0x4f0) = &UNK_00cd2def;
        *(undefined8 *)((int)register0x00000020 + -0x4e8) = 6;
        *(undefined **)((int)register0x00000020 + -0x4e0) = &UNK_00cd3593;
        *(undefined8 *)((int)register0x00000020 + -0x4d8) = 6;
        if (uVar7 < 3) {
          *(undefined8 *)((int)register0x00000020 + -0x580) =
               *(undefined8 *)((int)register0x00000020 + uVar7 * 0x10 + -0x500);
          *(undefined8 *)((int)register0x00000020 + -0x5d0) =
               *(undefined8 *)((int)register0x00000020 + uVar7 * 0x10 + -0x4f8);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af870;
          auVar12 = func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x3d8));
          *(int *)((int)register0x00000020 + -0x560) = auVar12._0_8_;
          *(int *)((int)register0x00000020 + -0x5b0) = auVar12._8_8_;
          iVar4 = *(int *)((int)register0x00000020 + -0x368);
          puVar10 = *(undefined **)((int)register0x00000020 + -0x370);
          if (iVar4 == 0) {
            iVar4 = 3;
            puVar10 = &UNK_00cd0e0b;
          }
          *(undefined **)((int)register0x00000020 + -0x590) = puVar10;
          *(int *)((int)register0x00000020 + -0x620) = iVar4;
          *(undefined8 *)((int)register0x00000020 + -0x720) = unaff_RBP;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af8cf;
          func_0x004655f8();
          uVar5 = *(undefined8 *)((int)register0x00000020 + -0x720);
          uVar6 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x50);
          uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x570) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af8e8;
          uVar6 = func_0x0040ab80(uVar6,uVar2);
          *(undefined **)((int)register0x00000020 + -0xf8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xf0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af90c;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x3d8));
          *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af938;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x560),
                                  *(undefined8 *)((int)register0x00000020 + -0x5b0));
          *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af95c;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x5d8));
          *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af985;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x378));
          *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af9a9;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x360));
          *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9af9d5;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x580),
                                  *(undefined8 *)((int)register0x00000020 + -0x5d0));
          *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x90) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afa05;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x590),
                                  *(undefined8 *)((int)register0x00000020 + -0x620));
          *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x80) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afa31;
          uVar6 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x558),
                                  *(undefined8 *)((int)register0x00000020 + -0x5a0));
          *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x70) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afa55;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x610));
          *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x60) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afa79;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x5f0));
          *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x50) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afa9d;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x5a8));
          *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x40) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afac5;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x5a8));
          *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x30) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afae9;
          uVar6 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x608));
          *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x20) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afb1c;
          uVar6 = func_0x0040ab00((*(int *)((int)register0x00000020 + -0x608) -
                                  *(int *)((int)register0x00000020 + -0x5f0)) + -1);
          *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x10) = uVar6;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afb54;
          auVar12 = func_0x004cc9c0(&UNK_00d5d514,0xc4,
                                    (undefined1 *)((int)register0x00000020 + -0xf8),0xf,0xf);
          uVar6 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afb73;
          func_0x00530e00(uVar6,auVar12._0_8_,auVar12._8_8_);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afb85;
          func_0x007e6680(*(undefined8 *)((int)register0x00000020 + -0x3d8));
          *(undefined8 *)((int)register0x00000020 + -0x720) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afbaf;
          func_0x0046562b();
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afbb8;
          uVar5 = func_0x0040ab80();
          *(undefined **)((int)register0x00000020 + -0x338) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x330) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afbdc;
          uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x5d8));
          *(undefined **)((int)register0x00000020 + -0x328) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -800) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afc05;
          uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x378));
          *(undefined **)((int)register0x00000020 + -0x318) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x310) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afc31;
          uVar5 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x580),
                                  *(undefined8 *)((int)register0x00000020 + -0x5d0));
          *(undefined **)((int)register0x00000020 + -0x308) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0x300) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afc70;
          uVar5 = func_0x0040ab00(*(int *)((int)register0x00000020 + -0x360) / 0xe10);
          *(undefined **)((int)register0x00000020 + -0x2f8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x2f0) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afc94;
          uVar5 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x610));
          *(undefined **)((int)register0x00000020 + -0x2e8) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x2e0) = uVar5;
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afccc;
          auVar12 = func_0x004cc9c0(&UNK_00d3217d,0x58,
                                    (undefined1 *)((int)register0x00000020 + -0x338),6,6);
          *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9afd05;
          func_0x00987160(*(undefined8 *)((int)register0x00000020 + 8),
                          *(undefined8 *)((int)register0x00000020 + 0x10),
                          *(undefined8 *)((int)register0x00000020 + -0x570),0,0,&UNK_00cd2f81,6,
                          auVar12._0_8_,auVar12._8_8_);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9b00ad;
        func_0x00465340(uVar7,extraout_RBX_07,3);
        uVar8 = extraout_RBX_08;
      }
      *(undefined8 *)((int)register0x00000020 + -0x718) = 0x9b00b5;
      func_0x00465340(uVar8);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x710);
      param_1 = extraout_RAX_06;
      param_3 = extraout_RCX_07;
      param_2 = extraout_RBX_09;
      param_5 = extraout_RSI_00;
      param_4 = extraout_RDI_00;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x9b00d4;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
    param_4 = *(undefined8 *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
  } while( true );
}

