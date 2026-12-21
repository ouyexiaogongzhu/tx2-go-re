
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_819620(undefined4 param_1,undefined1 param_2,undefined8 param_3,undefined8 param_4)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined1 uStack_9;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_9 = param_2;
  if (_tx2_internal_config_AvatarOrderWarmUpSubIdx < 0) {
    func_803a60(tx2_internal_config_AvatarOrderWarmUpMsgID,param_1,&uStack_9,1,1,param_3,param_4);
    return;
  }
  func_803bc0(tx2_internal_config_AvatarOrderWarmUpMsgID,param_1,
              _tx2_internal_config_AvatarOrderWarmUpSubIdx,&uStack_9,1,1,param_3,param_4);
  return;
}

