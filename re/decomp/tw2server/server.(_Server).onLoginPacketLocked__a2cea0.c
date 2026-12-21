
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a2cea0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 *param_5)

{
  undefined4 uVar1;
  bool bVar2;
  undefined8 extraout_RAX;
  char extraout_CL;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  int extraout_RBX_01;
  sdword *psVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  int extraout_R8;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar7 [16];
  undefined8 *puStack0000000000000008;
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 *puStack0000000000000028;
  undefined1 auStack_180 [16];
  undefined1 auStack_170 [16];
  undefined8 uStack_160;
  byte *pbStack_158;
  int iStack_150;
  undefined8 uStack_148;
  int *piStack_140;
  undefined8 uStack_138;
  undefined *puStack_130;
  undefined8 uStack_128;
  undefined *puStack_120;
  undefined8 uStack_118;
  undefined *puStack_110;
  undefined8 uStack_108;
  undefined *puStack_100;
  undefined8 uStack_f8;
  undefined *puStack_f0;
  undefined8 uStack_e8;
  undefined *puStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined *puStack_50;
  undefined *puStack_48;
  undefined *puStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  uStack0000000000000010 = param_2;
  puStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (auStack_170 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  pbStack_158 = (byte *)func_0x00801da0(uStack0000000000000010,uStack0000000000000018,
                                        uStack0000000000000020);
  func_0x00507360(*puStack0000000000000028,puStack0000000000000028[1],puStack0000000000000028[2]);
  func_0x00465622();
  uStack_80 = func_0x0040ab80();
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040ab00(puStack0000000000000028[3]);
  puStack_78 = &UNK_00c42360;
  uStack_60 = func_0x0040ab00(uStack0000000000000018);
  puStack_68 = &UNK_00c42360;
  puStack_58 = &UNK_00c42ea0;
  puStack_50 = &runtime_staticuint64s + (uint)*pbStack_158 * 8;
  puStack_48 = &UNK_00c42ea0;
  puStack_40 = &runtime_staticuint64s + (uint)pbStack_158[1] * 8;
  uStack_30 = func_0x0040aa80(*(undefined4 *)(pbStack_158 + 0x10));
  puStack_38 = &UNK_00c42e20;
  uStack_20 = func_0x0040ab80(*(undefined8 *)(pbStack_158 + 0x50),
                              *(undefined8 *)(pbStack_158 + 0x58));
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040aa80(*(undefined4 *)(pbStack_158 + 0x24));
  puStack_18 = &UNK_00c42e20;
  auVar7 = func_0x004cc9c0(&UNK_00d29aca,0x4f,&puStack_88,8,8);
  func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
  func_0x00531180(*puStack0000000000000008,&UNK_00ce38a2,0x12,uStack0000000000000010,
                  uStack0000000000000018,uStack0000000000000020);
  func_0x00801800(pbStack_158);
  if (extraout_RBX != 0) {
    auVar7 = func_0x004dd340();
    uStack_138 = *puStack0000000000000008;
    auVar7 = func_0x0044eaa0(0,&UNK_00d22e2d,0x48,auVar7._0_8_,auVar7._8_8_);
    func_0x00530e00(uStack_138,auVar7._0_8_,auVar7._8_8_);
  }
  iVar4 = *(int *)(pbStack_158 + 0x78);
  puVar6 = *(undefined **)(pbStack_158 + 0x70);
  if ((iVar4 != 0) || (pbStack_158[0x14] == 0)) {
    if (iVar4 == 0) {
      iVar4 = 0xd;
      puVar6 = &UNK_00cdace3;
    }
    uStack_138 = *puStack0000000000000008;
    auVar7 = func_0x0044eaa0(auStack_180,&UNK_00cf510f,0x1b,puVar6,iVar4);
    func_0x00530e00(uStack_138,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  if (*(int *)(pbStack_158 + 0x58) == 0) {
    iVar4 = 0;
    uStack_148 = 0;
  }
  else {
    auVar7 = func_0x007846c0();
    iVar4 = auVar7._8_8_;
    uStack_148 = auVar7._0_8_;
    auVar7 = func_0x00af5640(puStack0000000000000028);
    iStack_150 = func_0x00af65a0(puStack0000000000000008,uStack_148,iVar4,auVar7._0_8_,auVar7._8_8_)
    ;
    if (iStack_150 != 0) {
      uStack_118 = func_0x0040ab80(uStack_148,iVar4);
      puStack_120 = &UNK_00c42c20;
      uStack_108 = func_0x0040ab80(*(undefined8 *)(iStack_150 + 0xc0),
                                   *(undefined8 *)(iStack_150 + 200));
      puStack_110 = &UNK_00c42c20;
      auVar7 = func_0x004cc9c0(&UNK_00d384d9,0x60,&puStack_120,2,2);
      func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
      func_0x00a2da40(puStack0000000000000008,*(undefined4 *)(pbStack_158 + 0x10),
                      puStack0000000000000028,_tx2_internal_config_LoginFailStatus,&UNK_00d053ba,
                      0x27);
      return;
    }
  }
  if (_DAT_0197f618 < 4) {
    if (_DAT_0197f618 < 2) {
      if (_DAT_0197f618 == 0) {
LAB_00a2d417:
        bVar2 = true;
        psVar3 = (sdword *)&UNK_00cd4cfe;
        iVar5 = 8;
        goto LAB_00a2d440;
      }
      if ((char)*_tx2_internal_config_ExistGuardMode == '0') goto LAB_00a2d39d;
    }
    else if (_DAT_0197f618 == 2) {
      if ((short)*_tx2_internal_config_ExistGuardMode == 0x6f6e) {
LAB_00a2d39d:
        bVar2 = false;
        psVar3 = (sdword *)&UNK_00cd0d6c;
        iVar5 = 3;
        goto LAB_00a2d440;
      }
    }
    else {
      piStack_140 = _tx2_internal_config_ExistGuardMode;
      iVar5 = func_0x00402660(_tx2_internal_config_ExistGuardMode,_DAT_0197f618,&UNK_00cd0c91,3);
      if (iVar5 < 1) {
        if ((((short)*piStack_140 == 0x6c61) && (*(char *)((int)piStack_140 + 2) == 'l')) ||
           (((short)*piStack_140 == 0x6e61 && (*(char *)((int)piStack_140 + 2) == 'y'))))
        goto LAB_00a2d3c8;
      }
      else {
        if (((short)*piStack_140 == 0x666f) && (*(char *)((int)piStack_140 + 2) == 'f'))
        goto LAB_00a2d39d;
        if (((short)*piStack_140 == 0x7770) && (*(char *)((int)piStack_140 + 2) == 'd'))
        goto LAB_00a2d3f5;
        if (((short)*piStack_140 == 0x6572) && (*(char *)((int)piStack_140 + 2) == 'g'))
        goto LAB_00a2d417;
      }
    }
  }
  else if (_DAT_0197f618 < 6) {
    if (_DAT_0197f618 == 4) {
      if ((sdword)*_tx2_internal_config_ExistGuardMode == 0x73736170) {
LAB_00a2d3f5:
        bVar2 = true;
        psVar3 = (sdword *)&UNK_00cd4bfe;
        iVar5 = 8;
        goto LAB_00a2d440;
      }
    }
    else if (((sdword)*_tx2_internal_config_ExistGuardMode == 0x736c6166) &&
            (*(char *)((int)_tx2_internal_config_ExistGuardMode + 4) == 'e')) goto LAB_00a2d39d;
  }
  else if (_DAT_0197f618 == 6) {
    if (((sdword)*_tx2_internal_config_ExistGuardMode == 0x61776c61) &&
       (*(short *)((int)_tx2_internal_config_ExistGuardMode + 4) == 0x7379)) {
LAB_00a2d3c8:
      bVar2 = true;
      psVar3 = (sdword *)&UNK_00cd272f;
      iVar5 = 6;
      goto LAB_00a2d440;
    }
  }
  else if (_DAT_0197f618 == 8) {
    if (*_tx2_internal_config_ExistGuardMode == 0x64726f7773736170) goto LAB_00a2d3f5;
    if (*_tx2_internal_config_ExistGuardMode == 0x7265747369676572) goto LAB_00a2d417;
  }
  bVar2 = true;
  psVar3 = (sdword *)&UNK_00cd4cfe;
  iVar5 = 8;
LAB_00a2d440:
  if ((((bVar2) && (iVar5 == 6)) && (*psVar3 == 0x61776c61)) && ((short)psVar3[1] == 0x7379)) {
    if (((*(int *)(pbStack_158 + 0x58) != 0) &&
        (func_0x00784960(puStack0000000000000008[1],*(undefined8 *)(pbStack_158 + 0x50),
                         *(int *)(pbStack_158 + 0x58)), extraout_R8 == 0)) && (extraout_CL != '\0'))
    {
      uStack_128 = func_0x0040ab80();
      puStack_130 = &UNK_00c42c20;
      auVar7 = func_0x004cc9c0(&UNK_00d3a8cf,99,&puStack_130,1,1);
      func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
      func_0x00a2da40(puStack0000000000000008,*(undefined4 *)(pbStack_158 + 0x10),
                      puStack0000000000000028,_tx2_internal_config_LoginFailStatus,&UNK_00cde046,0xf
                     );
      return;
    }
  }
  iVar5 = func_0x00af56e0(puStack0000000000000008,*(undefined4 *)(pbStack_158 + 0x10),
                          puStack0000000000000028,uStack_148,iVar4);
  uVar1 = *(undefined4 *)(iVar5 + 0x30);
  if (iVar4 != 0) {
    uStack_118 = func_0x0040ab80(*(undefined8 *)(pbStack_158 + 0x50),
                                 *(undefined8 *)(pbStack_158 + 0x58));
    puStack_120 = &UNK_00c42c20;
    uStack_108 = func_0x0040ab80(uStack_148,iVar4);
    puStack_110 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d403e5,0x6d,&puStack_120,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
  }
  uStack_d0 = 0xffffffffffffffff;
  uStack_c8 = 0xffffffffffffffff;
  _uStack_c0 = CONCAT44((sdword)((uint)in_XMM15_Qb >> 0x20),uVar1);
  uStack_a8 = in_XMM15_Qa;
  uStack_a0 = in_XMM15_Qb;
  if (pbStack_158[0x20] != 0) {
    uStack_a8._5_3_ = (undefined3)((uint)in_XMM15_Qa >> 0x28);
    uStack_a8._0_5_ = CONCAT14(1,*(undefined4 *)(pbStack_158 + 0x24));
    uStack_a0._5_3_ = (undefined3)((uint)in_XMM15_Qb >> 0x28);
    uStack_a0._0_5_ = CONCAT14(1,*(undefined4 *)(pbStack_158 + 0x24));
  }
  func_0x007fdc80(*(undefined4 *)(pbStack_158 + 0x10));
  uStack_160 = extraout_RAX;
  func_0x00515fc0(puStack0000000000000008[0x37],extraout_RAX,extraout_RBX_00,extraout_RCX,
                  puStack0000000000000028);
  if (extraout_RBX_01 == 0) {
    uStack_f8 = func_0x0040aa80(*(undefined4 *)(pbStack_158 + 0x10));
    puStack_100 = &UNK_00c42e20;
    uStack_e8 = func_0x0040ab00(_tx2_internal_config_BaseAppPort);
    puStack_f0 = &UNK_00c42360;
    uStack_d8 = func_0x0040aa80(uVar1);
    puStack_e0 = &UNK_00c42e20;
    auVar7 = func_0x004cc9c0(&UNK_00d1f72b,0x44,&puStack_100,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    func_0x00531180(*puStack0000000000000008,&UNK_00cd9847,0xc,uStack_160,extraout_RBX_00,
                    extraout_RCX);
    return;
  }
  func_0x00530f60(*puStack0000000000000008,&UNK_00cefbf4,0x18,extraout_RBX_01,extraout_RCX_00);
  return;
}

