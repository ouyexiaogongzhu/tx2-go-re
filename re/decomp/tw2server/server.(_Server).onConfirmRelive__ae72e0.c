
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_ae72e0(undefined8 param_1,int param_2,undefined1 *param_3,int param_4,undefined8 param_5)

{
  byte bVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  uint uVar4;
  char cVar5;
  int iVar6;
  undefined8 extraout_RAX;
  uint uVar7;
  int extraout_RCX;
  undefined1 *extraout_RCX_00;
  undefined8 uVar8;
  char extraout_BL;
  char extraout_BL_00;
  int extraout_RBX;
  undefined1 *unaff_RBP;
  undefined8 extraout_RSI;
  int extraout_RDI;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0xf0)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined1 **)((int)register0x00000020 + 0x18) = param_3;
      if (param_2 == 0) {
        return;
      }
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      if (param_4 == 0) {
        *(undefined8 *)((int)register0x00000020 + 0x20) = 0;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
        uVar8 = *(undefined8 *)(param_2 + 0xc0);
        uVar2 = *(undefined8 *)(param_2 + 200);
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7aee;
        uVar8 = func_0x0040ab80(uVar8,uVar2);
        *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7b16;
        uVar8 = func_0x0040ab00(*(int *)((int)register0x00000020 + 0x20) + 5);
        *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7b4e;
        auVar9 = func_0x004cc9c0(&UNK_00d44cfd,0x74,(undefined1 *)((int)register0x00000020 + -0xd8),
                                 2,2);
        uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7b6d;
        func_0x00530e00(uVar8,auVar9._0_8_,auVar9._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      uVar8 = *(undefined8 *)(param_2 + 0xc0);
      uVar2 = *(undefined8 *)(param_2 + 200);
      *(undefined1 *)((int)register0x00000020 + -0x13d) = *param_3;
      *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7357;
      iVar6 = func_0x00af7480(param_1,uVar8,uVar2);
      *(bool *)((int)register0x00000020 + -0x13e) =
           *(char *)((int)register0x00000020 + -0x13d) != '\0';
      if ((extraout_BL == '\0') || (iVar6 == 0)) {
        *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
        uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 0xc0);
        uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + 0x10) + 200);
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7a30;
        uVar8 = func_0x0040ab80(uVar8,uVar2);
        *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar8;
        *(undefined **)((int)register0x00000020 + -200) = &UNK_00c40d60;
        *(undefined **)((int)register0x00000020 + -0xc0) =
             &runtime_staticuint64s + (uint)*(byte *)((int)register0x00000020 + -0x13e) * 8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7a92;
        auVar9 = func_0x004cc9c0(&UNK_00d27400,0x4d,(undefined1 *)((int)register0x00000020 + -0xd8),
                                 2,2);
        uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7ab1;
        func_0x00530e00(uVar8,auVar9._0_8_,auVar9._8_8_);
        return;
      }
      *(int *)((int)register0x00000020 + -0x100) = iVar6;
      *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
      *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c40d60;
      *(undefined **)((int)register0x00000020 + -0xd0) =
           &runtime_staticuint64s + (uint)(*(char *)((int)register0x00000020 + -0x13d) != '\0') * 8;
      *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
      *(undefined **)((int)register0x00000020 + -0xc0) = &UNK_0100fe40;
      *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae73f4;
      auVar9 = func_0x004cc9c0(&UNK_00d13d9a,0x36,(undefined1 *)((int)register0x00000020 + -0xd8),2,
                               2);
      iVar6 = *(int *)((int)register0x00000020 + -0x100);
      if (*(sdword *)(iVar6 + 0x1f8) == 0) {
        cVar5 = *(char *)((int)register0x00000020 + -0x13d);
        uVar8 = 0x14;
        goto LAB_00ae7781;
      }
      *(sdword *)((int)register0x00000020 + -0x13c) = *(sdword *)(iVar6 + 0x1f8);
      *(int *)((int)register0x00000020 + -0x120) = auVar9._8_8_;
      *(int *)((int)register0x00000020 + -0xf8) = auVar9._0_8_;
      uVar8 = *(undefined8 *)(iVar6 + 0x208);
      uVar2 = *(undefined8 *)(iVar6 + 0x210);
      uVar3 = *(undefined8 *)(iVar6 + 0x200);
      *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7445;
      iVar6 = func_0x004b2c40(uVar3,uVar8,uVar2);
      if (60000000000 < iVar6) {
        cVar5 = *(char *)((int)register0x00000020 + -0x13d);
        uVar8 = 0x14;
        auVar9._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x120);
        auVar9._0_8_ = *(undefined8 *)((int)register0x00000020 + -0xf8);
        goto LAB_00ae7779;
      }
      *(int *)((int)register0x00000020 + -0x128) = iVar6;
      *(undefined8 *)((int)register0x00000020 + -0xe8) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0xe0) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7486;
      uVar8 = func_0x0040aa80(*(undefined4 *)((int)register0x00000020 + -0x13c));
      *(undefined **)((int)register0x00000020 + -0xe8) = &UNK_00c423e0;
      *(undefined8 *)((int)register0x00000020 + -0xe0) = uVar8;
      *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae74be;
      auVar9 = func_0x004cc9c0(&UNK_00cd2861,6,(undefined1 *)((int)register0x00000020 + -0xe8),1,1);
      *(int *)((int)register0x00000020 + -0x110) = auVar9._0_8_;
      *(int *)((int)register0x00000020 + -0x138) = auVar9._8_8_;
      *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae74d9;
      iVar6 = func_0x00a370e0(*(undefined8 *)((int)register0x00000020 + 8),
                              *(undefined4 *)((int)register0x00000020 + -0x13c));
      if ((extraout_BL_00 == '\0') || (iVar6 == 0)) {
        auVar10._8_8_ = *(undefined8 *)((int)register0x00000020 + -0x138);
        auVar10._0_8_ = *(undefined8 *)((int)register0x00000020 + -0x110);
      }
      else {
        *(int *)((int)register0x00000020 + -0x108) = iVar6;
        *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
        uVar8 = *(undefined8 *)(iVar6 + 0x50);
        uVar2 = *(undefined8 *)(iVar6 + 0x58);
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7518;
        uVar8 = func_0x0040ab80(uVar8,uVar2);
        *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar8;
        uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x108) + 0x18);
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae753d;
        uVar8 = func_0x0040ab00(uVar8);
        *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7575;
        auVar10 = func_0x004cc9c0(&UNK_00cd62a2,10,(undefined1 *)((int)register0x00000020 + -0xd8),2
                                  ,2);
      }
      uVar4 = *(uint *)(*(int *)((int)register0x00000020 + -0x100) + 0x218);
      if ((int)uVar4 < 0) {
        uVar7 = 0;
      }
      else {
        uVar7 = uVar4;
      }
      if (3 < (int)uVar7) {
        uVar7 = 3;
      }
      if (uVar7 < 4) {
        *(int *)((int)register0x00000020 + -0x138) = auVar10._8_8_;
        *(int *)((int)register0x00000020 + -0x110) = auVar10._0_8_;
        *(undefined8 *)((int)register0x00000020 + -0x130) =
             *(undefined8 *)(&tx2_internal_config_SkillQiXingHuanHunHpPct + uVar7 * 8);
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae75d0;
        auVar9 = func_0x00a24020(uVar4);
        *(int *)((int)register0x00000020 + -0xf0) = auVar9._0_8_;
        *(int *)((int)register0x00000020 + -0x118) = auVar9._8_8_;
        *(undefined1 **)((int)register0x00000020 + -0x180) = unaff_RBP;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae75f8;
        func_0x00465626();
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae760b;
        uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf8),
                                *(undefined8 *)((int)register0x00000020 + -0x120));
        *(undefined **)((int)register0x00000020 + -0x78) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x70) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7631;
        uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0x110),
                                *(undefined8 *)((int)register0x00000020 + -0x138));
        *(undefined **)((int)register0x00000020 + -0x68) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x60) = uVar8;
        *(undefined **)((int)register0x00000020 + -0x58) = &UNK_00c42ea0;
        *(undefined **)((int)register0x00000020 + -0x50) =
             &runtime_staticuint64s + (uint)tx2_internal_config_AvatarReliveQuestMsgID * 8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae767d;
        uVar8 = func_0x0040ab00(_tx2_internal_config_AvatarReliveQuestSubIdx);
        *(undefined **)((int)register0x00000020 + -0x48) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x40) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae76eb;
        uVar8 = func_0x0040ab00((double)(*(int *)((int)register0x00000020 + -0x128) / 1000000000) +
                                (double)(*(int *)((int)register0x00000020 + -0x128) % 1000000000) /
                                1000000000.0);
        *(undefined **)((int)register0x00000020 + -0x38) = &UNK_00c415a0;
        *(undefined8 *)((int)register0x00000020 + -0x30) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7714;
        uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf0),
                                *(undefined8 *)((int)register0x00000020 + -0x118));
        *(undefined **)((int)register0x00000020 + -0x28) = &UNK_00c42c20;
        *(undefined8 *)((int)register0x00000020 + -0x20) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7735;
        uVar8 = func_0x0040ab00(*(undefined8 *)((int)register0x00000020 + -0x130));
        *(undefined **)((int)register0x00000020 + -0x18) = &UNK_00c42360;
        *(undefined8 *)((int)register0x00000020 + -0x10) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae776d;
        auVar9 = func_0x004cc9c0(&UNK_00d4a0dc,0x7f,(undefined1 *)((int)register0x00000020 + -0x78),
                                 7,7);
        cVar5 = *(char *)((int)register0x00000020 + -0x13d);
        uVar8 = *(undefined8 *)((int)register0x00000020 + -0x130);
LAB_00ae7779:
        iVar6 = *(int *)((int)register0x00000020 + -0x100);
LAB_00ae7781:
        *(int *)((int)register0x00000020 + -0x120) = auVar9._8_8_;
        *(int *)((int)register0x00000020 + -0xf8) = auVar9._0_8_;
        if (cVar5 == '\0') {
          *(undefined8 *)((int)register0x00000020 + -0xb8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xb0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0xa8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x98) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x90) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
          uVar8 = *(undefined8 *)(iVar6 + 0x50);
          uVar2 = *(undefined8 *)(iVar6 + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7925;
          uVar8 = func_0x0040ab80(uVar8,uVar2);
          *(undefined **)((int)register0x00000020 + -0xb8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xb0) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae794b;
          uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf8),
                                  *(undefined8 *)((int)register0x00000020 + -0x120));
          *(undefined **)((int)register0x00000020 + -0xa8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xa0) = uVar8;
          bVar1 = *(byte *)(*(int *)((int)register0x00000020 + -0x100) + 0x1d8);
          *(undefined **)((int)register0x00000020 + -0x98) = &UNK_00c40d60;
          *(undefined **)((int)register0x00000020 + -0x90) =
               &runtime_staticuint64s + (uint)bVar1 * 8;
          uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x100) + 0x158);
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae799c;
          uVar8 = func_0x0040ab00(uVar8);
          *(undefined **)((int)register0x00000020 + -0x88) = &UNK_00c42360;
          *(undefined8 *)((int)register0x00000020 + -0x80) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae79d4;
          auVar9 = func_0x004cc9c0(&UNK_00d2744d,0x4d,
                                   (undefined1 *)((int)register0x00000020 + -0xb8),4,4);
          uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae79f3;
          func_0x00530e00(uVar8,auVar9._0_8_,auVar9._8_8_);
          return;
        }
        *(undefined8 *)((int)register0x00000020 + -0x130) = uVar8;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae77b7;
        cVar5 = func_0x00a1d040(*(undefined8 *)((int)register0x00000020 + 8),
                                *(undefined8 *)((int)register0x00000020 + 0x10),iVar6,&UNK_00cd9523,
                                0xc);
        if (cVar5 != '\0') {
          return;
        }
        iVar6 = *(int *)((int)register0x00000020 + -0x100);
        *(undefined4 *)(iVar6 + 0x1f8) = 0;
        *(undefined8 *)(iVar6 + 0x200) = in_XMM15_Qa;
        *(undefined8 *)(iVar6 + 0x208) = in_XMM15_Qb;
        if (_runtime_writeBarrier == 0) {
          *(undefined8 *)(iVar6 + 0x210) = 0;
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae77fa;
          func_0x00464fc0();
          iVar6 = extraout_RCX;
        }
        *(undefined8 *)(iVar6 + 0x218) = 0;
        *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7829;
        cVar5 = func_0x00ae6900(*(undefined8 *)((int)register0x00000020 + 8),
                                *(undefined8 *)((int)register0x00000020 + 0x10),iVar6,
                                *(undefined8 *)((int)register0x00000020 + -0xf8),
                                *(undefined8 *)((int)register0x00000020 + -0x120),
                                *(undefined8 *)((int)register0x00000020 + -0x130));
        if (cVar5 == '\0') {
          *(undefined8 *)((int)register0x00000020 + -0xd8) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -200) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = in_XMM15_Qb;
          uVar8 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x100) + 0x50);
          uVar2 = *(undefined8 *)(*(int *)((int)register0x00000020 + -0x100) + 0x58);
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7855;
          uVar8 = func_0x0040ab80(uVar8,uVar2);
          *(undefined **)((int)register0x00000020 + -0xd8) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xd0) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae787b;
          uVar8 = func_0x0040ab80(*(undefined8 *)((int)register0x00000020 + -0xf8),
                                  *(undefined8 *)((int)register0x00000020 + -0x120));
          *(undefined **)((int)register0x00000020 + -200) = &UNK_00c42c20;
          *(undefined8 *)((int)register0x00000020 + -0xc0) = uVar8;
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae78b3;
          auVar9 = func_0x004cc9c0(&UNK_00d3b0fe,100,(undefined1 *)((int)register0x00000020 + -0xd8)
                                   ,2,2);
          uVar8 = **(undefined8 **)((int)register0x00000020 + 8);
          *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae78d2;
          func_0x00530e00(uVar8,auVar9._0_8_,auVar9._8_8_);
        }
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x178) = 0xae7b9a;
      func_0x00465340(uVar7,auVar10._8_8_,4);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x170);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX_00;
      param_2 = extraout_RBX;
      param_5 = extraout_RSI;
      param_4 = extraout_RDI;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined1 **)((int)register0x00000020 + 0x18) = param_3;
    *(int *)((int)register0x00000020 + 0x20) = param_4;
    *(undefined8 *)((int)register0x00000020 + 0x28) = param_5;
    *(undefined8 *)((int)register0x00000020 + -8) = 0xae7bb9;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined1 **)((int)register0x00000020 + 0x18);
    param_4 = *(int *)((int)register0x00000020 + 0x20);
    param_5 = *(undefined8 *)((int)register0x00000020 + 0x28);
  } while( true );
}

