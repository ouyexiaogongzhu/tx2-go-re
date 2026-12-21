
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_95fa80(undefined8 *param_1,int param_2)

{
  undefined8 extraout_RAX;
  undefined8 extraout_RCX;
  undefined8 extraout_RBX;
  undefined1 extraout_SIL;
  int extraout_RSI;
  undefined8 extraout_RDI;
  int extraout_R8;
  int unaff_R14;
  undefined1 auVar1 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined8 uStack_20;
  undefined8 uStack_18;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  puStack0000000000000008 = param_1;
  while (iStack0000000000000010 = param_2, &uStack_38 <= *(undefined4 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
    param_2 = iStack0000000000000010;
  }
  if ((tx2_internal_config_CharListDedup != '\0') &&
     ((*(char *)(param_2 + 0x101) != '\0' || (*(char *)(param_2 + 0xdc) != '\0')))) {
    uStack_70 = func_0x0040ab80(*(undefined8 *)(param_2 + 0xc0),*(undefined8 *)(param_2 + 200));
    puStack_78 = &UNK_00c42c20;
    uStack_60 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0x38),
                                *(undefined8 *)(iStack0000000000000010 + 0x40));
    puStack_68 = &UNK_00c42c20;
    auVar1 = func_0x004cc9c0(&UNK_00d64956,0x10f,&puStack_78,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar1._0_8_,auVar1._8_8_);
    return;
  }
  if (*(int *)(param_2 + 0x40) == 0) {
    if (*(sdword *)(param_2 + 8) == 0) {
      func_0x00530e00(*puStack0000000000000008,&UNK_00d5037f,0x91);
      param_2 = iStack0000000000000010;
    }
    else {
      auVar1 = func_0x00477b60(*(sdword *)(param_2 + 8),10);
      auVar1 = func_0x0044eaa0(0,&UNK_00cd13fe,4,auVar1._0_8_,auVar1._8_8_);
      func_0x00784aa0(puStack0000000000000008[1],auVar1._0_8_,auVar1._8_8_,0,0);
      uStack_10 = CONCAT31(uStack_10._1_3_,extraout_SIL);
      uStack_18._0_4_ = (undefined4)extraout_RDI;
      uStack_18._4_4_ = (undefined4)((uint)extraout_RDI >> 0x20);
      uStack_40 = (undefined4)uStack_18;
      uStack_3c = uStack_18._4_4_;
      uStack_38 = uStack_10;
      uStack_34 = uStack_c;
      param_2 = iStack0000000000000010;
      uStack_58 = extraout_RAX;
      uStack_50 = extraout_RBX;
      uStack_48 = extraout_RCX;
      uStack_30 = extraout_RAX;
      uStack_28 = extraout_RBX;
      uStack_20 = extraout_RCX;
      uStack_18 = extraout_RDI;
      if (extraout_R8 == 0) {
        *(undefined8 *)(iStack0000000000000010 + 0x40) = extraout_RBX;
        if (_runtime_writeBarrier == 0) {
          *(undefined8 *)(iStack0000000000000010 + 0x38) = extraout_RAX;
        }
        else {
          func_0x00464fa0();
          param_2 = extraout_RSI;
        }
      }
    }
  }
  uStack_80 = func_0x0040ab80(*(undefined8 *)(param_2 + 0x38),*(undefined8 *)(param_2 + 0x40));
  puStack_88 = &UNK_00c42c20;
  auVar1 = func_0x004cc9c0(&UNK_00d0daf6,0x2f,&puStack_88,1,1);
  func_0x00530e00(*puStack0000000000000008,auVar1._0_8_,auVar1._8_8_);
  func_0x00962a00(puStack0000000000000008,iStack0000000000000010);
  return;
}

