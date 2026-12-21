
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a304a0(undefined8 *param_1,int param_2,undefined8 param_3,int param_4,undefined8 param_5)

{
  char cVar1;
  int iVar2;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  undefined8 extraout_RCX;
  undefined8 extraout_RCX_00;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000018;
  int iStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined *puStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  iStack0000000000000020 = param_4;
  while (&uStack_50 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  iVar2 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if (iStack0000000000000020 != 0) {
    uStack_50 = func_0x0040ab00(iStack0000000000000020);
    puStack_58 = &UNK_00c42360;
    uStack_40 = func_0x0040ac20(uStack0000000000000018,iStack0000000000000020,uStack0000000000000028
                               );
    puStack_48 = &UNK_00c40180;
    auVar3 = func_0x004cc9c0(&UNK_00d2f2bd,0x55,&puStack_58,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  }
  if ((extraout_BL == '\0') || (iVar2 == 0)) {
    uStack_60 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_68 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d4a259,0x7f,&puStack_68,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  cVar1 = func_0x00a1d040(puStack0000000000000008,iStack0000000000000010,iVar2,&UNK_00cddcc2,0xf);
  if (cVar1 != '\0') {
    return;
  }
  auVar3 = func_0x0044eaa0(0,&UNK_00cdc1c8,0xe,&UNK_00cddcc2,0xf);
  func_0x00a75080(puStack0000000000000008,iStack0000000000000010,iVar2,auVar3._0_8_,auVar3._8_8_);
  if (tx2_internal_config_MammonEnabled != '\0') {
    if (*(int *)(iStack0000000000000010 + 0x28) == 0) {
      uStack_60 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
      puStack_68 = &UNK_00c42c20;
      auVar3 = func_0x004cc9c0(&UNK_00d3b1c6,100,&puStack_68,1,1);
      func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
      return;
    }
    func_0x0080f640(*(undefined8 *)(iVar2 + 0x18),0,0);
    func_0x00978500(puStack0000000000000008,extraout_RAX,extraout_RBX,extraout_RCX,
                    iStack0000000000000010);
    puStack_38 = &UNK_00c42ea0;
    puStack_30 = &runtime_staticuint64s + (uint)tx2_internal_config_AvatarMammonSummonMsgID * 8;
    uStack_20 = func_0x0040ab00(_tx2_internal_config_AvatarMammonSummonSubIdx);
    puStack_28 = &UNK_00c42360;
    uStack_10 = func_0x0040ab00(*(undefined8 *)(iVar2 + 0x18));
    puStack_18 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00d5ff5c,0xd8,&puStack_38,3,3);
    func_0x0096a500(puStack0000000000000008,extraout_RAX_00,extraout_RBX_00,extraout_RCX_00,
                    *(undefined8 *)(iStack0000000000000010 + 0x28),auVar3._0_8_,auVar3._8_8_,0);
    func_0x00a309e0(puStack0000000000000008,iStack0000000000000010,iVar2,
                    _tx2_internal_config_MammonCoolSec);
    return;
  }
  cVar1 = func_0x009532c0(puStack0000000000000008,&UNK_00cd58b2,9,&UNK_00cd40fe,7);
  if (cVar1 != '\0') {
    uStack_60 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
    puStack_68 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d47a8a,0x7a,&puStack_68,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  }
  return;
}

