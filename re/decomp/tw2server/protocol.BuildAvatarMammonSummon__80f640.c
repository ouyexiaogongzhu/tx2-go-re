
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_80f640(undefined4 param_1,undefined8 param_2,undefined8 param_3)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (_tx2_internal_config_AvatarMammonSummonSubIdx < 0) {
    func_803a60(tx2_internal_config_AvatarMammonSummonMsgID,param_1,0,0,0,param_2,param_3);
    return;
  }
  func_803bc0(tx2_internal_config_AvatarMammonSummonMsgID,param_1,
              _tx2_internal_config_AvatarMammonSummonSubIdx,0,0,0,param_2,param_3);
  return;
}

