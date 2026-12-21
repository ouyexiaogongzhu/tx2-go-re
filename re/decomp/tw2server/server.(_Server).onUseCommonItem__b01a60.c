
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_b01a60(undefined8 *param_1,int param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  char cVar1;
  int iVar2;
  char extraout_CL;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  char extraout_BL;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  int iVar3;
  int iVar4;
  int unaff_R14;
  undefined1 auVar5 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined1 auStack_540 [8];
  undefined8 uStack_538;
  int iStack_530;
  int iStack_528;
  undefined8 uStack_520;
  undefined8 uStack_518;
  undefined8 *puStack_510;
  int *piStack_508;
  int iStack_500;
  undefined8 uStack_4f8;
  undefined *puStack_4f0;
  undefined8 uStack_4e8;
  undefined *puStack_4e0;
  undefined8 uStack_4d8;
  undefined *puStack_4d0;
  undefined8 uStack_4c8;
  undefined *puStack_4c0;
  undefined8 uStack_4b8;
  undefined *puStack_4b0;
  undefined8 uStack_4a8;
  undefined *puStack_4a0;
  undefined8 uStack_498;
  undefined *puStack_490;
  undefined8 uStack_488;
  undefined *puStack_480;
  undefined8 uStack_478;
  undefined *puStack_470;
  undefined8 uStack_468;
  undefined *puStack_460;
  undefined8 uStack_458;
  undefined *puStack_450;
  undefined8 uStack_448;
  undefined *puStack_440;
  undefined8 uStack_438;
  undefined8 uStack_430;
  undefined8 uStack_3d8;
  undefined8 uStack_380;
  undefined8 uStack_328;
  undefined8 uStack_2d0;
  undefined8 uStack_278;
  undefined8 uStack_220;
  undefined *puStack_1c8;
  undefined8 uStack_1c0;
  undefined *puStack_1b8;
  undefined8 uStack_1b0;
  undefined *puStack_1a8;
  undefined8 uStack_1a0;
  undefined *puStack_198;
  undefined8 uStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
  undefined *puStack_178;
  undefined8 uStack_170;
  undefined *puStack_168;
  undefined8 uStack_160;
  undefined *puStack_158;
  undefined8 uStack_150;
  undefined *puStack_148;
  undefined8 uStack_140;
  undefined *puStack_138;
  undefined8 uStack_130;
  undefined *puStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined8 uStack_110;
  undefined *puStack_108;
  undefined8 uStack_100;
  undefined *puStack_f8;
  undefined8 uStack_f0;
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined *puStack_d8;
  undefined8 uStack_d0;
  undefined *puStack_c8;
  undefined8 uStack_c0;
  undefined *puStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (auStack_540 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iStack_500 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_500 == 0)) {
    uStack_4e8 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_4f0 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d1c7ea,0x40,&puStack_4f0,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  auVar5 = func_0x00b01720(uStack0000000000000018,uStack0000000000000020,uStack0000000000000028);
  iStack_530 = auVar5._8_8_;
  iStack_528 = auVar5._0_8_;
  uStack_538 = extraout_RSI;
  uStack_518 = extraout_RDI;
  if (extraout_CL == '\0') {
    uStack_4d8 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                 *(undefined8 *)(iStack_500 + 0x58));
    puStack_4e0 = &UNK_00c42c20;
    uStack_4c8 = func_0x0040ab80(uStack_518,uStack_538);
    puStack_4d0 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d1aec0,0x3e,&puStack_4e0,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  iVar2 = *(int *)(iStack_500 + 0x2e0);
  for (iVar3 = 0; iVar3 < *(int *)(iStack_500 + 0x2e8); iVar3 = iVar3 + 1) {
    iVar4 = iVar3 * 0x58;
    puStack_510 = (undefined8 *)(iVar2 + iVar4);
    if ((*(int *)(iVar2 + iVar4) == iStack_528) && (*(int *)(iVar2 + 8 + iVar4) == iStack_530))
    goto LAB_00b01cca;
  }
  puStack_510 = (undefined8 *)0x0;
LAB_00b01cca:
  if (puStack_510 == (undefined8 *)0x0) {
    uStack_4b8 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                 *(undefined8 *)(iStack_500 + 0x58));
    puStack_4c0 = &UNK_00c42c20;
    uStack_4a8 = func_0x0040ab00(iStack_528);
    puStack_4b0 = &UNK_00c42360;
    uStack_498 = func_0x0040ab00(iStack_530);
    puStack_4a0 = &UNK_00c42360;
    uStack_488 = func_0x0040ab80(uStack_518,uStack_538);
    puStack_490 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d3a4f1,99,&puStack_4c0,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  piStack_508 = (int *)func_0x007e8160(puStack_510[2]);
  auVar5 = func_0x007e6680(puStack_510[2]);
  uStack_520 = auVar5._8_8_;
  uStack_4f8 = auVar5._0_8_;
  uStack_4b8 = func_0x0040ab00(iStack_528);
  puStack_4c0 = &UNK_00c42360;
  uStack_4a8 = func_0x0040ab00(iStack_530);
  puStack_4b0 = &UNK_00c42360;
  uStack_498 = func_0x0040ab00(puStack_510[2]);
  puStack_4a0 = &UNK_00c42360;
  uStack_488 = func_0x0040ab80(uStack_4f8,uStack_520);
  puStack_490 = &UNK_00c42c20;
  auVar5 = func_0x004cc9c0(&UNK_00cf7e7f,0x1e,&puStack_4c0,4,4);
  cVar1 = func_0x00a1ccc0(puStack0000000000000008,iStack0000000000000010,iStack_500,&UNK_00cd9427,
                          0xc,auVar5._0_8_,auVar5._8_8_);
  if (cVar1 != '\0') {
    return;
  }
  if (((*(int *)(iStack_500 + 0x180) != 0) &&
      ((_DAT_0197f748 != 1 || (*_tx2_internal_config_SoulItemGateValue != '0')))) &&
     ((piStack_508 == (int *)0x0 || (piStack_508[3] != 6)))) {
    if ((_DAT_0197f758 == 1) && (*_tx2_internal_config_SoulItemHintValue == '1')) {
      func_0x00987160(puStack0000000000000008,iStack0000000000000010,iStack_500,0,0,&UNK_00cd2f81,6,
                      &UNK_00cf48d5,0x1b);
    }
    auVar5 = func_0x007e6680(puStack_510[2]);
    uStack_520 = auVar5._8_8_;
    uStack_4f8 = auVar5._0_8_;
    func_0x00465630();
    uStack_478 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                 *(undefined8 *)(iStack_500 + 0x58));
    puStack_480 = &UNK_00c42c20;
    uStack_468 = func_0x0040ab00(iStack_528);
    puStack_470 = &UNK_00c42360;
    uStack_458 = func_0x0040ab00(iStack_530);
    puStack_460 = &UNK_00c42360;
    uStack_448 = func_0x0040ab00(puStack_510[2]);
    puStack_450 = &UNK_00c42360;
    uStack_438 = func_0x0040ab80(uStack_4f8,uStack_520);
    puStack_440 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d4a7d3,0x80,&puStack_480,5,5);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    return;
  }
  auVar5 = func_0x007e6680(puStack_510[2]);
  uStack_520 = auVar5._8_8_;
  uStack_4f8 = auVar5._0_8_;
  uStack_4d8 = func_0x0040ab00(puStack_510[2]);
  puStack_4e0 = &UNK_00c42360;
  uStack_4c8 = func_0x0040ab80(uStack_4f8,uStack_520);
  puStack_4d0 = &UNK_00c42c20;
  auVar5 = func_0x004cc9c0(&UNK_00ce5855,0x13,&puStack_4e0,2,2);
  func_0x00a75080(puStack0000000000000008,iStack0000000000000010,iStack_500,auVar5._0_8_,
                  auVar5._8_8_);
  iVar2 = iStack_500;
  if ((piStack_508 != (int *)0x0) && (0 < piStack_508[0x23])) {
    if (*(sdword *)(iStack_500 + 0x444) == 0) {
      uStack_220 = *puStack_510;
      func_0x0046599a();
      func_0x0046599a();
      func_0x00a7e880(puStack0000000000000008,iStack0000000000000010,iVar2,extraout_RCX,iStack_528,
                      iStack_530);
      return;
    }
    auVar5 = func_0x007e6680(puStack_510[2]);
    uStack_520 = auVar5._8_8_;
    uStack_4f8 = auVar5._0_8_;
    uStack_4b8 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                 *(undefined8 *)(iStack_500 + 0x58));
    puStack_4c0 = &UNK_00c42c20;
    uStack_4a8 = func_0x0040ab00(puStack_510[2]);
    puStack_4b0 = &UNK_00c42360;
    uStack_498 = func_0x0040ab80(uStack_4f8,uStack_520);
    puStack_4a0 = &UNK_00c42c20;
    uStack_488 = func_0x0040aa80(*(undefined4 *)(iStack_500 + 0x444));
    puStack_490 = &UNK_00c423e0;
    auVar5 = func_0x004cc9c0(&UNK_00d4d1f7,0x87,&puStack_4c0,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    auVar5 = func_0x007e6680(puStack_510[2]);
    uStack_520 = auVar5._8_8_;
    uStack_4f8 = auVar5._0_8_;
    uStack_4d8 = func_0x0040ab00(puStack_510[2]);
    puStack_4e0 = &UNK_00c42360;
    uStack_4c8 = func_0x0040ab80(uStack_4f8,uStack_520);
    puStack_4d0 = &UNK_00c42c20;
    auVar5 = func_0x004cc9c0(&UNK_00d10e9c,0x33,&puStack_4e0,2,2);
    func_0x00a80c40(puStack0000000000000008,iStack0000000000000010,iStack_500,auVar5._0_8_,
                    auVar5._8_8_);
    return;
  }
  if ((piStack_508 != (int *)0x0) && (0 < piStack_508[0x1e])) {
    auVar5 = func_0x007e6680(puStack_510[2]);
    uStack_520 = auVar5._8_8_;
    uStack_4f8 = auVar5._0_8_;
    func_0x00465622();
    uStack_1c0 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                 *(undefined8 *)(iStack_500 + 0x58));
    puStack_1c8 = &UNK_00c42c20;
    uStack_1b0 = func_0x0040ab00(iStack_528);
    puStack_1b8 = &UNK_00c42360;
    uStack_1a0 = func_0x0040ab00(iStack_530);
    puStack_1a8 = &UNK_00c42360;
    uStack_190 = func_0x0040ab00(puStack_510[2]);
    puStack_198 = &UNK_00c42360;
    uStack_180 = func_0x0040ab80(uStack_4f8,uStack_520);
    puStack_188 = &UNK_00c42c20;
    uStack_170 = func_0x0040ab00(piStack_508[0x1e]);
    puStack_178 = &UNK_00c42360;
    uStack_160 = func_0x0040ab00(piStack_508[0x1f]);
    puStack_168 = &UNK_00c42360;
    uStack_150 = func_0x0040ab00(piStack_508[0x20]);
    puStack_158 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00d4e92a,0x8e,&puStack_1c8,8,8);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    uStack_430 = *puStack_510;
    func_0x0046599a();
    func_0x0046599a();
    func_0x00b03760(puStack0000000000000008,iStack0000000000000010,iStack_500,piStack_508,iStack_528
                    ,iStack_530);
    return;
  }
  if (tx2_internal_config_PorterEnabled != '\0') {
    if (piStack_508 == (int *)0x0) {
      iVar2 = 0;
    }
    else {
      iVar2 = *piStack_508;
      if (iVar2 == 0xfd3) {
        iVar2 = 1;
      }
      else if (iVar2 == 0xfd4) {
        iVar2 = 2;
      }
      else if (iVar2 == 0xfd5) {
        iVar2 = 3;
      }
      else {
        iVar2 = 0;
      }
    }
    if (iVar2 != 0) {
      auVar5 = func_0x007e6680(puStack_510[2]);
      uStack_520 = auVar5._8_8_;
      uStack_4f8 = auVar5._0_8_;
      func_0x00465622();
      uStack_1c0 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                   *(undefined8 *)(iStack_500 + 0x58));
      puStack_1c8 = &UNK_00c42c20;
      uStack_1b0 = func_0x0040ab00(iStack_528);
      puStack_1b8 = &UNK_00c42360;
      uStack_1a0 = func_0x0040ab00(iStack_530);
      puStack_1a8 = &UNK_00c42360;
      uStack_190 = func_0x0040ab00(puStack_510[2]);
      puStack_198 = &UNK_00c42360;
      uStack_180 = func_0x0040ab80(uStack_4f8,uStack_520);
      puStack_188 = &UNK_00c42c20;
      uStack_170 = func_0x0040ab00(piStack_508[0x20]);
      puStack_178 = &UNK_00c42360;
      uStack_160 = func_0x0040ab00(piStack_508[0x30]);
      puStack_168 = &UNK_00c42360;
      uStack_150 = func_0x0040ab00(piStack_508[0x2b]);
      puStack_158 = &UNK_00c42360;
      auVar5 = func_0x004cc9c0(&UNK_00d539a3,0x9d,&puStack_1c8,8,8);
      func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
      uStack_278 = *puStack_510;
      func_0x0046599a();
      func_0x0046599a();
      func_0x00a72020(puStack0000000000000008,iStack0000000000000010,iStack_500,piStack_508,
                      iStack_528,iStack_530);
      return;
    }
  }
  if (((tx2_internal_config_SoulEnabled != '\0') && (piStack_508 != (int *)0x0)) &&
     (piStack_508[3] == 6)) {
    auVar5 = func_0x007e6680(puStack_510[2]);
    uStack_520 = auVar5._8_8_;
    uStack_4f8 = auVar5._0_8_;
    func_0x00465619();
    uStack_140 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                 *(undefined8 *)(iStack_500 + 0x58));
    puStack_148 = &UNK_00c42c20;
    uStack_130 = func_0x0040ab00(iStack_528);
    puStack_138 = &UNK_00c42360;
    uStack_120 = func_0x0040ab00(iStack_530);
    puStack_128 = &UNK_00c42360;
    uStack_110 = func_0x0040ab00(puStack_510[2]);
    puStack_118 = &UNK_00c42360;
    uStack_100 = func_0x0040ab80(uStack_4f8,uStack_520);
    puStack_108 = &UNK_00c42c20;
    uStack_f0 = func_0x0040ab00(piStack_508[0x24]);
    puStack_f8 = &UNK_00c42360;
    uStack_e0 = func_0x0040ab00(piStack_508[0x25]);
    puStack_e8 = &UNK_00c42360;
    uStack_d0 = func_0x0040ab00(piStack_508[0x27]);
    puStack_d8 = &UNK_00c42360;
    uStack_c0 = func_0x0040ab00(piStack_508[0x26]);
    puStack_c8 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00d519e0,0x95,&puStack_148,9,9);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    cVar1 = func_0x00b1e280(puStack0000000000000008,iStack0000000000000010,iStack_500,piStack_508,
                            iStack_528,iStack_530);
    if (cVar1 == '\0') {
      return;
    }
    return;
  }
  if (((((tx2_internal_config_RestorePotionEnabled != '\0') && (piStack_508 != (int *)0x0)) &&
       ((0 < piStack_508[0x28] || (0 < piStack_508[0x29])))) &&
      ((0 < piStack_508[0x28] || (0 < piStack_508[0x29])))) && (piStack_508[0x2d] < 1)) {
    auVar5 = func_0x007e6680(puStack_510[2]);
    uStack_520 = auVar5._8_8_;
    uStack_4f8 = auVar5._0_8_;
    func_0x00465619();
    uStack_140 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                 *(undefined8 *)(iStack_500 + 0x58));
    puStack_148 = &UNK_00c42c20;
    uStack_130 = func_0x0040ab00(iStack_528);
    puStack_138 = &UNK_00c42360;
    uStack_120 = func_0x0040ab00(iStack_530);
    puStack_128 = &UNK_00c42360;
    uStack_110 = func_0x0040ab00(puStack_510[2]);
    puStack_118 = &UNK_00c42360;
    uStack_100 = func_0x0040ab80(uStack_4f8,uStack_520);
    puStack_108 = &UNK_00c42c20;
    uStack_f0 = func_0x0040ab00(piStack_508[0x28]);
    puStack_f8 = &UNK_00c42360;
    uStack_e0 = func_0x0040ab00(piStack_508[0x29]);
    puStack_e8 = &UNK_00c42360;
    uStack_d0 = func_0x0040ab00(piStack_508[0x20]);
    puStack_d8 = &UNK_00c42360;
    uStack_c0 = func_0x0040ab00(piStack_508[0x2b]);
    puStack_c8 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00d501cc,0x91,&puStack_148,9,9);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    uStack_2d0 = *puStack_510;
    func_0x0046599a();
    func_0x0046599a();
    func_0x00ae5100(puStack0000000000000008,iStack0000000000000010,iStack_500,piStack_508,iStack_528
                    ,iStack_530);
    return;
  }
  if ((((tx2_internal_config_FoodEnabled != '\0') && (piStack_508 != (int *)0x0)) &&
      ((0 < piStack_508[0x28] || (0 < piStack_508[0x29])))) && (0 < piStack_508[0x2d])) {
    auVar5 = func_0x007e6680(puStack_510[2]);
    uStack_520 = auVar5._8_8_;
    uStack_4f8 = auVar5._0_8_;
    func_0x0046560f();
    uStack_b0 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),
                                *(undefined8 *)(iStack_500 + 0x58));
    puStack_b8 = &UNK_00c42c20;
    uStack_a0 = func_0x0040ab00(iStack_528);
    puStack_a8 = &UNK_00c42360;
    uStack_90 = func_0x0040ab00(iStack_530);
    puStack_98 = &UNK_00c42360;
    uStack_80 = func_0x0040ab00(puStack_510[2]);
    puStack_88 = &UNK_00c42360;
    uStack_70 = func_0x0040ab80(uStack_4f8,uStack_520);
    puStack_78 = &UNK_00c42c20;
    uStack_60 = func_0x0040ab00(piStack_508[0x28]);
    puStack_68 = &UNK_00c42360;
    uStack_50 = func_0x0040ab00(piStack_508[0x29]);
    puStack_58 = &UNK_00c42360;
    uStack_40 = func_0x0040ab00(piStack_508[0x2d]);
    puStack_48 = &UNK_00c42360;
    uStack_30 = func_0x0040ab00(piStack_508[0x28] * piStack_508[0x2d]);
    puStack_38 = &UNK_00c42360;
    uStack_20 = func_0x0040ab00(piStack_508[0x20]);
    puStack_28 = &UNK_00c42360;
    uStack_10 = func_0x0040ab00(piStack_508[0x2b]);
    puStack_18 = &UNK_00c42360;
    auVar5 = func_0x004cc9c0(&UNK_00d586ec,0xae,&puStack_b8,0xb,0xb);
    func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
    uStack_328 = *puStack_510;
    func_0x0046599a();
    func_0x0046599a();
    func_0x009e87e0(puStack0000000000000008,iStack0000000000000010,iStack_500,piStack_508,iStack_528
                    ,iStack_530);
    return;
  }
  if (((tx2_internal_config_PPPotionEnabled == '\0') || (piStack_508 == (int *)0x0)) ||
     (piStack_508[0x2f] < 1)) {
    uStack_3d8 = *puStack_510;
    func_0x0046599a();
    func_0x0046599a();
    func_0x00ae6180(puStack0000000000000008,iStack_500,extraout_RCX_00,iStack_528,iStack_530);
    return;
  }
  auVar5 = func_0x007e6680(puStack_510[2]);
  uStack_520 = auVar5._8_8_;
  uStack_4f8 = auVar5._0_8_;
  func_0x00465619();
  uStack_140 = func_0x0040ab80(*(undefined8 *)(iStack_500 + 0x50),*(undefined8 *)(iStack_500 + 0x58)
                              );
  puStack_148 = &UNK_00c42c20;
  uStack_130 = func_0x0040ab00(iStack_528);
  puStack_138 = &UNK_00c42360;
  uStack_120 = func_0x0040ab00(iStack_530);
  puStack_128 = &UNK_00c42360;
  uStack_110 = func_0x0040ab00(puStack_510[2]);
  puStack_118 = &UNK_00c42360;
  uStack_100 = func_0x0040ab80(uStack_4f8,uStack_520);
  puStack_108 = &UNK_00c42c20;
  uStack_f0 = func_0x0040ab00(piStack_508[0x2f]);
  puStack_f8 = &UNK_00c42360;
  uStack_e0 = func_0x0040ab00(piStack_508[0x20]);
  puStack_e8 = &UNK_00c42360;
  uStack_d0 = func_0x0040ab00(piStack_508[0x2a]);
  puStack_d8 = &UNK_00c42360;
  uStack_c0 = func_0x0040ab00(piStack_508[0x2b]);
  puStack_c8 = &UNK_00c42360;
  auVar5 = func_0x004cc9c0(&UNK_00d5251a,0x99,&puStack_148,9,9);
  func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
  uStack_380 = *puStack_510;
  func_0x0046599a();
  func_0x0046599a();
  func_0x00a73aa0(puStack0000000000000008,iStack0000000000000010,iStack_500,piStack_508,iStack_528,
                  iStack_530);
  return;
}

