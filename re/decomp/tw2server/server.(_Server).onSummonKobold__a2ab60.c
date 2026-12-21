
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_a2ab60(undefined8 *param_1,int param_2,undefined8 param_3,int param_4,undefined8 param_5)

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
  undefined *puStack_10;
  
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
    auVar3 = func_0x004cc9c0(&UNK_00d31d05,0x58,&puStack_58,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  }
  if ((extraout_BL == '\0') || (iVar2 == 0)) {
    uStack_60 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_68 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d4af61,0x82,&puStack_68,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  if (tx2_internal_config_KoboldEnabled == '\0') {
    cVar1 = func_0x009532c0(puStack0000000000000008,&UNK_00cd5873,9,&UNK_00cd40fe,7);
    if (cVar1 != '\0') {
      uStack_60 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
      puStack_68 = &UNK_00c42c20;
      auVar3 = func_0x004cc9c0(&UNK_00d48fb1,0x7d,&puStack_68,1,1);
      func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    }
    return;
  }
  if (*(sdword *)(iVar2 + 0x94) == 0xe) {
    puStack_30 = (undefined *)
                 func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
    puStack_38 = &UNK_00c42c20;
    uStack_20 = func_0x0040aa80(*(undefined4 *)(iVar2 + 0x94));
    puStack_28 = &UNK_00c42e20;
    puStack_18 = &UNK_00c42360;
    puStack_10 = &UNK_0100fdc0;
    auVar3 = func_0x004cc9c0(&UNK_00d580d8,0xac,&puStack_38,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iVar2,&UNK_00ce9db2,0x15,
                    &UNK_00cfd274,0x21);
    return;
  }
  if (*(int *)(iStack0000000000000010 + 0x28) == 0) {
    uStack_60 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x50),*(undefined8 *)(iVar2 + 0x58));
    puStack_68 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d3cf22,0x67,&puStack_68,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  func_0x0080e380(*(undefined8 *)(iVar2 + 0x18),0,0);
  func_0x00978500(puStack0000000000000008,extraout_RAX,extraout_RBX,extraout_RCX,
                  iStack0000000000000010);
  puStack_38 = &UNK_00c42ea0;
  puStack_30 = &runtime_staticuint64s + (uint)tx2_internal_config_AvatarKoboldSummonMsgID * 8;
  uStack_20 = func_0x0040ab00(_tx2_internal_config_AvatarKoboldSummonSubIdx);
  puStack_28 = &UNK_00c42360;
  puStack_10 = (undefined *)func_0x0040ab00(*(undefined8 *)(iVar2 + 0x18));
  puStack_18 = &UNK_00c42360;
  auVar3 = func_0x004cc9c0(&UNK_00d5af4e,0xb8,&puStack_38,3,3);
  func_0x0096a500(puStack0000000000000008,extraout_RAX_00,extraout_RBX_00,extraout_RCX_00,
                  *(undefined8 *)(iStack0000000000000010 + 0x28),auVar3._0_8_,auVar3._8_8_,0);
  func_0x00a2b120(puStack0000000000000008,iStack0000000000000010,iVar2,
                  _tx2_internal_config_KoboldCoolSec);
  return;
}

