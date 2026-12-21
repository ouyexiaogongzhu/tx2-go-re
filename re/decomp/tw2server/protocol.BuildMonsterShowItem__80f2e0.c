
void func_80f2e0(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5,undefined8 param_6)

{
  undefined8 extraout_RAX;
  undefined8 extraout_RCX;
  undefined8 extraout_RBX;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined8 uStack0000000000000010;
  
  uStack0000000000000010 = param_2;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_80f260(uStack0000000000000010,param_3,param_4);
  func_803a60(tx2_internal_config_LootShowItemMsgID,param_1,extraout_RAX,extraout_RBX,extraout_RCX,
              param_5,param_6);
  return;
}

