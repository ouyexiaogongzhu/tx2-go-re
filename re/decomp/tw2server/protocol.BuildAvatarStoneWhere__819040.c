
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_819040(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                undefined8 param_9,undefined8 param_10,undefined4 param_11,undefined4 param_12)

{
  undefined8 extraout_RAX;
  undefined8 extraout_RCX;
  undefined8 extraout_RBX;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined8 uStack0000000000000028;
  undefined8 uStack0000000000000038;
  
  uStack0000000000000028 = param_2;
  uStack0000000000000038 = param_4;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_0x00819180(uStack0000000000000028,param_3,uStack0000000000000038,param_5,param_6);
  if (_tx2_internal_config_AvatarStoneWhereSubIdx < 0) {
    func_803a60(tx2_internal_config_AvatarStoneWhereMsgID,param_1,extraout_RAX,extraout_RBX,
                extraout_RCX,param_7,param_8);
    return;
  }
  func_803bc0(tx2_internal_config_AvatarStoneWhereMsgID,param_1,
              _tx2_internal_config_AvatarStoneWhereSubIdx,extraout_RAX,extraout_RBX,extraout_RCX,
              param_7,param_8,tx2_internal_config_AvatarStoneWhereMsgID,param_10,param_11,param_12);
  return;
}

