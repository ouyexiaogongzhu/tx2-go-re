
void func_80f3a0(undefined4 param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined1 uStack_9;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (0xff < param_2) {
    param_2 = 0xff;
  }
  uStack_9 = (undefined1)param_2;
  func_803a60(tx2_internal_config_LootRemoveItemMsgID,param_1,&uStack_9,1,1,param_3,param_4);
  return;
}

